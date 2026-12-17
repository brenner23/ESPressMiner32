#include "settings.h"
#include "config.h"
#include "credentials.h"

#include <Preferences.h>
#include <WiFi.h>
#include <esp_wifi.h>

#ifndef POOL2_URL
#define POOL2_URL      ""
#define POOL2_USER     ""
#define POOL2_PASSWORD "x"
#endif

Settings g_settings;

static const char* NVS_NAMESPACE = "espressminer";
// Frueherer Projektname: vorhandene Einstellungen werden einmalig uebernommen
static const char* NVS_LEGACY    = "claudeminer";
#define DEFAULT_MINER_NAME "ESP32 Miner"
static bool        s_configured  = false;

// Liest die Einstellungen aus einem Namespace; fehlende Werte kommen aus credentials.h
static bool load_from(const char* ns)
{
    Preferences p;
    p.begin(ns, true);
    bool configured          = p.getBool("cfg", false) || p.isKey("ssid");
    g_settings.minerName     = p.getString("mname", DEFAULT_MINER_NAME);
    g_settings.hostname      = p.getString("host", WEB_MDNS_NAME);
    g_settings.wifiSsid      = p.getString("ssid", WIFI_SSID);
    g_settings.wifiPass      = p.getString("wpass", WIFI_PASSWORD);
    g_settings.wifiSsid2     = p.getString("ssid2", "");
    g_settings.wifiPass2     = p.getString("wpass2", "");
    g_settings.pools[0].url  = p.getString("p1url", POOL_URL);
    g_settings.pools[0].user = p.getString("p1user", POOL_USER);
    g_settings.pools[0].pass = p.getString("p1pass", POOL_PASSWORD);
    g_settings.pools[1].url  = p.getString("p2url", POOL2_URL);
    g_settings.pools[1].user = p.getString("p2user", POOL2_USER);
    g_settings.pools[1].pass = p.getString("p2pass", POOL2_PASSWORD);
    g_settings.poolAltMin    = p.getUShort("paltm", 0);
    p.end();
    return configured;
}

static void clear_ns(const char* ns)
{
    Preferences p;
    if (p.begin(ns, false)) {
        p.clear();
        p.end();
    }
}

bool settings_load()
{
    s_configured = load_from(NVS_NAMESPACE);
    if (!s_configured && load_from(NVS_LEGACY)) {
        settings_save(g_settings);
        clear_ns(NVS_LEGACY);
        Serial.println("[Settings] Settings taken over from old namespace");
    } else if (!s_configured) {
        load_from(NVS_NAMESPACE);   // Vorbelegung aus credentials.h
        // d11: Umstieg von einer anderen Firmware (MiniTV, NerdMiner ...): das WLAN, das der ESP32 selbst zuletzt
        // gespeichert hat (Wi-Fi-NVS des Chips), als WLAN 1 uebernehmen - bleibt im Geraet, wird nie angezeigt.
        if (g_settings.wifiSsid.isEmpty()) {
            WiFi.mode(WIFI_STA);
            wifi_config_t wc = {};
            if (esp_wifi_get_config(WIFI_IF_STA, &wc) == ESP_OK && wc.sta.ssid[0]) {
                Settings s = g_settings;
                s.wifiSsid = String((const char*)wc.sta.ssid).substring(0, 32);
                char pw[65] = {};
                memcpy(pw, wc.sta.password, 64);
                s.wifiPass = pw;
                memset(pw, 0, sizeof(pw));
                settings_save(s);
                Serial.printf("[Settings] Wi-Fi \"%s\" taken over from the previous firmware\n", s.wifiSsid.c_str());
            }
        }
    }
    return s_configured;
}

bool settings_configured() { return s_configured; }

bool settings_save(const Settings& s)
{
    Preferences p;
    if (!p.begin(NVS_NAMESPACE, false)) return false;
    p.putString("mname", s.minerName);
    p.putString("host", s.hostname);
    p.putString("ssid", s.wifiSsid);
    p.putString("wpass", s.wifiPass);
    p.putString("ssid2", s.wifiSsid2);
    p.putString("wpass2", s.wifiPass2);
    p.putString("p1url", s.pools[0].url);
    p.putString("p1user", s.pools[0].user);
    p.putString("p1pass", s.pools[0].pass);
    p.putString("p2url", s.pools[1].url);
    p.putString("p2user", s.pools[1].user);
    p.putString("p2pass", s.pools[1].pass);
    p.putUShort("paltm", s.poolAltMin);
    p.putBool("cfg", true);
    p.end();
    g_settings = s;
    s_configured = true;
    return true;
}

void settings_clear()
{
    clear_ns(NVS_NAMESPACE);
    clear_ns(NVS_LEGACY);
    clear_ns("esplogin");                 // d17: Werksreset schaltet den Login ab (Passwort vergessen)
    s_configured = false;
}

static void assign_trimmed(String& dst, JsonVariantConst v)
{
    if (v.isNull()) return;
    dst = v.as<const char*>() ? v.as<const char*>() : "";
    dst.trim();
}

void settings_apply_json(JsonVariantConst j, Settings& s)
{
    assign_trimmed(s.minerName, j["minerName"]);
    assign_trimmed(s.hostname, j["hostname"]);
    assign_trimmed(s.wifiSsid, j["wifiSsid"]);
    assign_trimmed(s.wifiSsid2, j["wifiSsid2"]);
    const char* wpass2 = j["wifiPass2"] | "";
    if (wpass2[0]) s.wifiPass2 = wpass2;
    if (s.wifiSsid2.isEmpty()) s.wifiPass2 = "";
    if (!j["poolAltMin"].isNull()) s.poolAltMin = j["poolAltMin"].as<uint16_t>();
    const char* wpass = j["wifiPass"] | "";
    if (wpass[0]) s.wifiPass = wpass;
    for (int i = 0; i < 2; i++) {
        JsonVariantConst o = j["pools"][i];
        if (o.isNull()) continue;
        assign_trimmed(s.pools[i].url, o["url"]);
        assign_trimmed(s.pools[i].user, o["user"]);
        assign_trimmed(s.pools[i].pass, o["pass"]);
        if (s.pools[i].pass.isEmpty()) s.pools[i].pass = "x";
    }
}

static bool valid_pool_url(const String& url)
{
    return url.isEmpty() || (url.startsWith("stratum+tcp://") && url.lastIndexOf(':') > 14);
}

const char* settings_validate(const Settings& s)
{
    if (s.minerName.isEmpty())                      return "Display name missing";
    if (s.hostname.isEmpty())                       return "Hostname missing";
    if (s.wifiSsid.isEmpty())                       return "Wi-Fi SSID missing";
    if (!valid_pool_url(s.pools[0].url) || !valid_pool_url(s.pools[1].url))
        return "Pool URL must look like: stratum+tcp://host:port";
    // ab .003 Schnell-Setup: Pool darf leer bleiben (erst ins WLAN, Pool/Wallet spaeter am PC)
    if (s.pools[0].url.length() && s.pools[0].user.isEmpty()) return "Wallet address (primary) missing";
    if (s.pools[0].url.isEmpty() && s.pools[1].url.length())  return "Enter the pool as Primary first";
    if (s.pools[1].url.length() && s.pools[1].user.isEmpty())
        return "Wallet address (secondary) missing";
    return nullptr;
}

void settings_to_json(JsonObject o)
{
    o["minerName"]   = g_settings.minerName;
    o["hostname"]    = g_settings.hostname;
    o["wifiSsid"]    = g_settings.wifiSsid;
    o["wifiPassSet"] = g_settings.wifiPass.length() > 0;
    o["wifiSsid2"]   = g_settings.wifiSsid2;
    o["wifiPass2Set"] = g_settings.wifiPass2.length() > 0;
    o["fold"]        = settings_fold();
    o["configured"]  = s_configured;
    o["poolAltMin"]  = g_settings.poolAltMin;
    JsonArray pools = o["pools"].to<JsonArray>();
    for (const PoolConfig& pc : g_settings.pools) {
        JsonObject po = pools.add<JsonObject>();
        po["url"]  = pc.url;
        po["user"] = pc.user;
        po["pass"] = pc.pass;
    }
}

// Klapp-Zustand der Settings-Abschnitte: eigener Schluessel, damit Handy und PC dasselbe sehen
uint16_t settings_fold()
{
    Preferences p;
    p.begin(NVS_NAMESPACE, true);
    uint16_t b = p.getUShort("fold", 0xFFFF);
    p.end();
    return b;
}

void settings_save_fold(uint16_t bits)
{
    Preferences p;
    if (p.begin(NVS_NAMESPACE, false)) {
        p.putUShort("fold", bits);
        p.end();
    }
}

// d43: Betriebsart - true = Mining (Standard), false = Photoframe (nur Bildmonitor, kein Pool, Takt runter).
// Wird beim Start gelesen; Umschalten = speichern + Neustart (Hash-Schleife ist auf 240 MHz kalibriert).
bool settings_mining()
{
    Preferences p;
    p.begin(NVS_NAMESPACE, true);
    const bool m = p.getBool("mining", true);
    p.end();
    return m;
}

void settings_save_mining(bool on)
{
    Preferences p;
    if (p.begin(NVS_NAMESPACE, false)) {
        p.putBool("mining", on);
        p.end();
    }
}