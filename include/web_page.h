#pragma once
#include <pgmspace.h>

// Dashboard (liegt im Flash). Holt alle 3 s /api/stats.
static const char WEB_PAGE[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 Miner</title>
<script>try{if((localStorage.getItem('cmTheme')||'dark')==='light')document.documentElement.classList.add('light')}catch(e){}</script>
<style>
:root{--bg:#161821;--card:#222530;--line:#333644;--txt:#e8eaf0;--dim:#9aa0b0;
--accent:#3d8bfd;--accent2:#2f6fd6;--green:#3fb950;--red:#e5534b;--orange:#f0883e;
--modal:#232733;--field:#191c26;--ibd:#3a3f50;--shadow:rgba(0,0,0,.5)}
:root.light{--bg:#eef1f6;--card:#ffffff;--line:#e2e5ee;--txt:#1a1d26;--dim:#5c6472;
--modal:#ffffff;--field:#f3f5fa;--ibd:#cdd3e0;--shadow:rgba(30,40,80,.15)}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--txt);
font:15px/1.45 system-ui,Segoe UI,Roboto,sans-serif;padding:18px;transition:background .2s,color .2s}
.top{max-width:1200px;margin:0 auto 20px;display:flex;align-items:center;justify-content:center;position:relative}
h1{font-weight:600;text-align:center;margin:6px 0;font-size:26px;letter-spacing:.02em}
.gear{position:absolute;right:0;top:50%;transform:translateY(-50%);background:var(--card);color:var(--txt);
border:1px solid var(--line);border-radius:9px;padding:8px 13px;font-size:14px;cursor:pointer;transition:.15s}
.gear:hover{border-color:var(--accent);color:var(--accent)}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:16px;max-width:1200px;margin:0 auto}
.card{background:var(--card);border-radius:12px;padding:18px;text-align:center;border-top:4px solid var(--accent);
box-shadow:0 1px 3px var(--shadow)}
.lbl{color:var(--dim);letter-spacing:.09em;font-size:11.5px;text-transform:uppercase}
.val{font-size:30px;font-weight:700;margin:7px 0 3px;font-variant-numeric:tabular-nums}
.sub{color:var(--dim);font-size:12px}
.wide{max-width:1200px;margin:16px auto 0;background:var(--card);border-radius:12px;padding:16px;box-shadow:0 1px 3px var(--shadow)}
canvas{width:100%;height:160px;display:block}
table{width:100%;border-collapse:collapse}
td{padding:8px 4px;border-bottom:1px solid var(--line)}
tr:last-child td{border-bottom:0}
td:first-child{color:var(--dim)}
td:last-child{text-align:right;font-variant-numeric:tabular-nums;word-break:break-all}
.dot{display:inline-block;width:9px;height:9px;border-radius:50%;margin-right:7px;background:var(--red)}
.dot.on{background:var(--green)}
.swbtn{background:var(--card);color:var(--accent);border:1px solid var(--line);border-radius:7px;
padding:3px 9px;font-size:12px;font-weight:600;cursor:pointer;margin-left:8px;transition:.12s}
.swbtn:hover{border-color:var(--accent)}.swbtn:disabled{opacity:.6;cursor:default}
/* --- Einstellungsfenster --- */
.ov{position:fixed;inset:0;background:rgba(10,12,20,.55);backdrop-filter:blur(2px);display:none;
align-items:flex-start;justify-content:center;overflow:auto;padding:26px 16px;z-index:9}
.ov.open{display:flex}
.modal{background:var(--modal);border-radius:16px;width:100%;max-width:520px;padding:0;overflow:hidden;
box-shadow:0 20px 60px var(--shadow);animation:pop .18s ease-out}
@keyframes pop{from{transform:translateY(10px);opacity:0}to{transform:none;opacity:1}}
.mhead{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:18px 22px;border-bottom:1px solid var(--line)}
.mhead h2{margin:0;font-weight:600;font-size:19px}
.mbody{padding:18px 22px;max-height:70vh;overflow:auto}
.seg{display:inline-flex;background:var(--field);border:1px solid var(--ibd);border-radius:9px;padding:3px}
.seg button{border:0;background:none;color:var(--dim);border-radius:7px;padding:6px 12px;font-size:13px;cursor:pointer;font-weight:600}
.seg button.act{background:var(--accent);color:#fff}
.intro{color:var(--dim);font-size:13.5px;margin:0 0 14px;line-height:1.5}
.sec{border:1px solid var(--line);border-radius:12px;padding:6px 14px 14px;margin:0 0 16px}
.sec-h{cursor:pointer;user-select:none}.sec-h:before{content:"BE  "}.sec.zu .sec-h:before{content:"B8  "}
.sec.zu{padding-bottom:6px}.sec.zu>:not(.sec-h){display:none}
.sec-h{color:var(--accent);font-weight:700;font-size:13px;letter-spacing:.04em;text-transform:uppercase;
padding:12px 2px 4px}
.fld{margin:10px 0}
.fld label{display:block;color:var(--dim);font-size:12.5px;margin:0 0 5px;font-weight:500}
.fld input{width:100%;background:var(--field);color:var(--txt);border:1px solid var(--ibd);border-radius:8px;
padding:10px 12px;font-size:14px;transition:.12s}
.fld input:focus{outline:none;border-color:var(--accent);box-shadow:0 0 0 3px rgba(61,139,253,.18)}
.scanrow{display:flex;gap:8px}.scanrow input{flex:1}
.scanbtn{background:var(--field);color:var(--accent);border:1px solid var(--ibd);border-radius:8px;
padding:0 14px;cursor:pointer;font-size:13px;font-weight:600;white-space:nowrap;transition:.12s}
.scanbtn:hover{border-color:var(--accent)}.scanbtn:disabled{opacity:.6;cursor:default}
.ssidsel{width:100%;margin-top:8px;background:var(--field);color:var(--txt);border:1px solid var(--ibd);
border-radius:8px;padding:9px 10px;font-size:14px}
.mfoot{display:flex;gap:10px;justify-content:flex-end;align-items:center;padding:16px 22px;border-top:1px solid var(--line)}
.btn{border:0;border-radius:9px;padding:10px 18px;font-size:14px;font-weight:600;cursor:pointer;transition:.12s}
.btn.save{background:var(--accent);color:#fff}.btn.save:hover{background:var(--accent2)}
.btn.save:disabled{opacity:.6;cursor:default}
.btn.cancel{background:var(--field);color:var(--txt);border:1px solid var(--ibd)}
.msg{flex:1;font-size:13.5px;min-height:1.2em}.msg.err{color:var(--red)}.msg.ok{color:var(--green)}
/* --- Display (ab 1.3.1-d3) --- */
.tiles{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.tile{border:2px solid var(--ibd);border-radius:10px;padding:6px;cursor:pointer;background:none;color:var(--txt);font-size:12px}
.tile.act{border-color:var(--accent)}
.tile .sw{display:flex;gap:3px;height:26px;margin-bottom:5px;border-radius:6px;overflow:hidden;padding:3px}
.tile .sw i{flex:1;border-radius:4px}
.rng{display:flex;align-items:center;gap:10px}.rng input{flex:1;accent-color:var(--accent)}
.rng b{min-width:44px;text-align:right;font-variant-numeric:tabular-nums}
.row2{display:flex;gap:10px}.row2 .fld{flex:1}
.fld label.tog{display:flex;align-items:center;justify-content:space-between;color:var(--txt);font-size:14px;cursor:pointer;margin:0}
.fld .tog input{position:absolute;opacity:0;width:0;height:0}
.sw2{position:relative;width:44px;height:24px;border-radius:12px;background:var(--ibd);transition:.15s;flex:none}
.sw2::after{content:"";position:absolute;top:3px;left:3px;width:18px;height:18px;border-radius:50%;background:#fff;transition:.15s}
.tog input:checked+.sw2{background:var(--accent)}.tog input:checked+.sw2::after{left:23px}
.tog input:focus-visible+.sw2{box-shadow:0 0 0 3px rgba(61,139,253,.3)}
.dstat{color:var(--dim);font-size:12.5px;margin-top:8px}
/* d36: Bildwaehler auf dem Dashboard (wie MiniTV 5.0025) - Vorschaubilder holt der Browser direkt vom Bildserver (png=1) */
.pick{display:flex;gap:8px;align-items:center;margin-top:10px}
.pick select{flex:1;min-width:0;background:var(--field);color:var(--txt);border:1px solid var(--ibd);border-radius:8px;padding:9px 10px;font-size:14px}
.pick button{background:var(--field);color:var(--accent);border:1px solid var(--ibd);border-radius:8px;padding:8px 13px;cursor:pointer;font-size:14px;font-weight:600}
.pick button:hover{border-color:var(--accent)}
.sel{display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:12px}
@media(max-width:760px){.sel{grid-template-columns:repeat(3,minmax(0,1fr))}}
@media(max-width:440px){.sel{grid-template-columns:repeat(2,minmax(0,1fr))}}
.pg{min-width:0;background:var(--field);border:0;border-top:4px solid var(--line);border-radius:12px;padding:10px 8px;cursor:pointer;color:var(--txt);text-align:center;box-shadow:0 1px 3px var(--shadow);font:inherit;transition:.12s}
.pg:hover{border-top-color:var(--accent)}
.pg.act{border-top-color:var(--accent);outline:2px solid var(--accent)}
.pg b{display:flex;align-items:center;justify-content:center;font-size:40px;aspect-ratio:1;width:100%;max-width:200px;margin:0 auto 8px;background:#000;border-radius:8px;overflow:hidden}
.pg img,.pg canvas{width:100%;height:100%;display:block;object-fit:contain}
.pg span{display:block;font-size:13.5px;font-weight:600;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.pg small{display:block;color:var(--dim);font-size:11.5px;margin-top:2px}
.rk{position:fixed;z-index:9999;background:var(--card);border:1px solid var(--line);border-radius:10px;padding:8px;box-shadow:0 10px 30px rgba(0,0,0,.5);font-size:13px;color:var(--txt);max-width:440px}
.rk .kopf{color:var(--dim);font-size:12px;padding:0 2px 6px;border-bottom:1px solid var(--line);margin-bottom:6px}
.rk .einst{display:grid;grid-template-columns:auto 1fr auto;gap:5px 8px;align-items:center;min-width:330px}
.rk .n{color:var(--dim);font-size:11.5px}.rk .n b{color:var(--txt);font-weight:600}
.rk input[type=text],.rk input[type=number],.rk select{background:var(--field);color:var(--txt);border:1px solid var(--ibd);border-radius:6px;padding:3px 6px;font:inherit;width:100%;box-sizing:border-box}
.rk input[type=range]{width:100%;accent-color:var(--accent)}
.rk .w{color:var(--accent);min-width:4.5em;text-align:right;font-size:12px;font-variant-numeric:tabular-nums}
.rk .url{grid-column:1/-1;color:var(--dim);font-size:11px;word-break:break-all}
.rk .kn{grid-column:1/-1;display:flex;gap:6px;justify-content:flex-end;padding-top:6px}
.rk .kn button{background:var(--field);border:1px solid var(--line);color:var(--txt);border-radius:7px;padding:4px 12px;cursor:pointer;font:inherit}
.rk .kn button.ok{border-color:var(--accent);color:var(--accent)}
.drag-handle{cursor:grab;color:var(--dim);font-size:16px;padding:0 6px;user-select:none;font-style:normal}.drag-handle:hover{color:var(--accent)}
.dragging{opacity:.4}.fld.drag-over{border-top:2px solid #ffff00}.pg.drag-over{border-top-color:#ffff00}.pg{position:relative}.pg .drag-handle{position:absolute;top:6px;left:4px}
body.pf .mine{display:none!important}body:not(.pf) .pf{display:none!important}   /* d43: Photoframe-Modus versteckt den Miner */
.rk .kn button.del{margin-right:auto;border-color:var(--red);color:var(--red)}
</style></head><body>
<div class="top">
 <h1 id="mn">ESP32 Miner</h1>
 <button class="gear" id="picbtn" style="right:120px;display:none" onclick="openPics()" title="Picture pages: tap the display to page through the screens and these pictures">&#128444; Pictures</button>
 <button class="gear" onclick="openCfg()">&#9881; Settings</button>
</div>
<div class="grid mine">
 <div class="card"><div class="lbl">Hashrate</div><div class="val" id="hr">-</div><div class="sub">kH/s &middot; &Oslash; <span id="avg">-</span></div></div>
 <div class="card"><div class="lbl">Shares (R/A)</div><div class="val" id="sh">-</div><div class="sub" id="shsub">-</div><div class="sub" id="shsub2" style="margin-top:3px;opacity:.85"></div></div>
 <div class="card"><div class="lbl">Best difficulty</div><div class="val" id="best">-</div><div class="sub" id="bestsub">since start</div></div>
 <div class="card"><div class="lbl">Uptime</div><div class="val" id="up">-</div><div class="sub" id="tot">-</div></div>
</div>
<div class="grid pf">
 <div class="card"><div class="lbl">Screen</div><div class="val" id="k_mode">-</div><div class="sub" id="k_modes">-</div></div>
 <div class="card"><div class="lbl">Picture</div><div class="val" id="k_pic">-</div><div class="sub" id="k_pics">-</div></div>
 <div class="card"><div class="lbl">Brightness</div><div class="val" id="k_bri">-</div><div class="sub" id="k_bris">-</div></div>
 <div class="card"><div class="lbl">Uptime</div><div class="val" id="k_upt">-</div><div class="sub" id="k_ups">-</div></div>
</div>
<div class="wide mine"><div class="lbl">Hashrate history (10 min)</div><canvas id="cv"></canvas></div>
<div class="wide" id="fbox" style="display:none">
 <div class="lbl">Show on the display</div>
 <div class="pick"><button type="button" title="Previous" onclick="step(-1)">&#9664;</button><select id="f_dd" onchange="go(parseInt(this.value))"></select><button type="button" title="Next" onclick="step(1)">&#9654;</button><button type="button" title="Reload the picture now" onclick="dPost({reload:true})">&#8635;</button></div>
 <div class="dstat" id="f_msg"></div>
 <div class="sel" id="f_sel" style="margin-top:14px"></div>
</div>
<div class="wide"><table>
 <tr class="mine"><td>Pool (<span id="pname">-</span>)</td><td><span class="dot" id="pd"></span><span id="pool">-</span> <button id="swbtn" class="swbtn" style="display:none" onclick="switchPool()" title="Swap Primary and Secondary Pool - saved permanently, no restart">&#8645; Swap pools (saved)</button></td></tr>
 <tr class="mine"><td>Worker</td><td id="user">-</td></tr>
 <tr class="mine"><td>Pool difficulty</td><td id="pdiff">-</td></tr>
 <tr class="mine"><td>Network difficulty</td><td id="ndiff">-</td></tr>
 <tr class="mine"><td>Blocks found</td><td id="blk">-</td></tr>
 <tr class="mine"><td>Operating time (total)</td><td id="optime">-</td></tr>
 <tr class="pf"><td>Picture link</td><td id="p_url" style="word-break:break-all">-</td></tr>
 <tr><td>Wi-Fi</td><td id="wifi">-</td></tr>
 <tr><td>Chip temperature (rough)</td><td id="ctemp">-</td></tr>
 <tr><td>Free memory</td><td id="heap">-</td></tr>
 <tr class="pf"><td>Uptime</td><td id="k_up">-</td></tr>
 <tr class="pf"><td>Last restart</td><td id="i_reset">-</td></tr>
 <tr><td>Firmware</td><td id="ver">-</td></tr>
 <tr><td>Project</td><td><a href="https://github.com/brenner23/ESPressMiner32" target="_blank" rel="noopener" style="color:inherit">GitHub</a></td></tr>
</table></div>

<div class="ov" id="pov" onclick="if(event.target===this)this.classList.remove('open')"><div class="modal">
 <div class="mhead"><h2>Pictures</h2></div>
 <div class="mbody">
  <p class="dstat" style="margin:0 0 8px">Each URL is one page when you tap the display: Dashboard &rarr; Clock &rarr; Picture 1 &rarr; &hellip; Only the picture on screen is loaded.
  Format: 240&times;240 RGB565 (CYD landscape also 320&times;240), <b>http://</b> only, without <code>png=1</code>.</p>
  <div id="piclist"></div>
  <div class="fld"><label for="p_sec">Reload the picture on screen every N seconds (5 &ndash; 3600, in step with the clock: 5/10/15/20/30/60 start at second 0)</label><input id="p_sec" type="number" min="5" max="3600" value="60"></div>
  <div class="fld mine"><div style="font-size:14px;margin-bottom:6px">Show on the pictures (as on the display):</div>
  <div style="display:grid;grid-template-columns:1fr 1fr;gap:6px 12px;border:1px solid var(--ibd);border-radius:8px;padding:8px 10px">
  <label class="tog" style="flex-direction:row-reverse;justify-content:flex-end;gap:8px">Hashrate<input type="checkbox" id="p_ov"><span class="sw2"></span></label>
  <label class="tog" style="justify-content:flex-end;gap:8px">Blocks<input type="checkbox" id="p_blk"><span class="sw2"></span></label>
  <div style="grid-column:1/3;text-align:center;color:var(--dim);font-size:12px;padding:14px 0">picture</div>
  <label class="tog" style="flex-direction:row-reverse;justify-content:flex-end;gap:8px">Time<input type="checkbox" id="p_clk"><span class="sw2"></span></label>
  <label class="tog" style="justify-content:flex-end;gap:8px">Best<input type="checkbox" id="p_best"><span class="sw2"></span></label>
  </div></div>
  <div class="fld mine"><label class="tog">Picture picker on the dashboard (previews, only if pictures are set)<input type="checkbox" id="p_dash"><span class="sw2"></span></label></div>
  <div class="fld"><label class="tog">Right click on a picture tile: adjust the link (time range, format &hellip;)<input type="checkbox" id="p_rk"><span class="sw2"></span></label></div>
  <div class="dstat" id="pstat"></div>
 </div>
 <div class="mfoot">
  <button class="btn cancel" style="margin-right:auto" title="Save these picture links as a JSON file" onclick="picExport()">&#11015; JSON</button>
  <button class="btn cancel" title="Load picture links from a JSON file (adapted to this display, then press Save)" onclick="$('pfile').click()">&#11014; JSON</button><input type="file" id="pfile" accept=".json,application/json" style="display:none" onchange="picImport(this)">
  <button class="btn cancel" onclick="$('pov').classList.remove('open')">Close</button>
  <button class="btn save" onclick="savePics()">Save</button>
 </div>
</div></div>
<div class="ov" id="ov" onclick="if(event.target===this)closeCfg()"><div class="modal">
 <div class="mhead">
  <h2 id="ctitle">Settings</h2>
  <div class="seg"><button type="button" id="thDark" onclick="setTheme('dark')">Dark</button><button type="button" id="thLight" onclick="setTheme('light')">Light</button></div>
 </div>
 <div class="mbody">
  <p class="intro" id="cintro" style="display:none">Welcome! Your Wi-Fi is enough to start: the miner restarts, joins your Wi-Fi, and you enter pool and wallet later on the PC (open the dashboard there).</p>
  <div class="sec">
   <div class="sec-h">General</div>
   <div class="fld"><label for="c_name">Display name</label><input id="c_name" maxlength="32" placeholder="ESP32 Miner"></div>
   <div class="fld"><label for="c_host">Network name (hostname)</label><input id="c_host" maxlength="32"></div>
  </div>
  <div class="sec">
   <div class="sec-h">Wi-Fi 1</div>
   <div class="fld"><label for="c_ssid">Wi-Fi name (SSID)</label>
    <div class="scanrow"><input id="c_ssid" maxlength="32"><button type="button" class="scanbtn" id="scanbtn" onclick="scanWifi()">&#128246; Scan</button></div>
    <select id="ssidsel" class="ssidsel" style="display:none" onchange="if(this.value)$('c_ssid').value=this.value"></select>
   </div>
   <div class="fld"><label for="c_wpass">Wi-Fi password</label><input id="c_wpass" type="password" maxlength="64"></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="swapWifi()" title="Wi-Fi 2 becomes Wi-Fi 1 and vice versa - saved permanently, connection stays">&#8645; Swap Wi-Fi 1 &amp; 2 (saved)</button></div>
  </div>
  <div class="sec">
   <div class="sec-h">Wi-Fi 2 (optional)</div>
   <div class="fld"><label for="c_ssid2">Wi-Fi name (SSID) &nbsp;&ndash; tried whenever Wi-Fi 1 is not reachable, empty = none</label>
    <div class="scanrow"><input id="c_ssid2" maxlength="32"><button type="button" class="scanbtn" id="scanbtn2" onclick="scanWifi(2)">&#128246; Scan</button></div>
    <select id="ssidsel2" class="ssidsel" style="display:none" onchange="if(this.value)$('c_ssid2').value=this.value"></select>
   </div>
   <div class="fld"><label for="c_wpass2">Wi-Fi password</label><input id="c_wpass2" type="password" maxlength="64"></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="saveWifi2()" title="Save Wi-Fi 2 only - no restart (Enter in the fields does the same)">&#128190; Save Wi-Fi 2</button> <span class="msg" id="w2msg"></span></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="swapWifi()" title="Wi-Fi 2 becomes Wi-Fi 1 and vice versa - saved permanently, connection stays">&#8645; Swap Wi-Fi 1 &amp; 2 (saved)</button></div>
  </div>
  <div class="sec mine">
   <div class="sec-h">Primary Pool</div>
   <div class="fld"><label for="p0url">Pool address</label><input id="p0url" placeholder="stratum+tcp://host:port  (empty = Wi-Fi only, no mining yet)"></div>
   <div class="fld"><label for="p0user">Wallet address</label><input id="p0user"></div>
   <div class="fld"><label for="p0pass">Pool password</label><input id="p0pass"></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="switchPool()" title="Swap Primary and Secondary Pool - saved permanently, no restart">&#8645; Swap pools (saved)</button></div>
  </div>
  <div class="sec mine">
   <div class="sec-h">Secondary Pool (optional)</div>
   <div class="fld"><label for="p1url">Pool address</label><input id="p1url" placeholder="empty = no secondary pool"></div>
   <div class="fld"><label for="p1user">Wallet address</label><input id="p1user"></div>
   <div class="fld"><label for="p1pass">Pool password</label><input id="p1pass"></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="switchPool()" title="Swap Primary and Secondary Pool - saved permanently, no restart">&#8645; Swap pools (saved)</button></div>
  </div>
  <div class="sec" id="updsec">
   <div class="sec-h">Firmware update</div>
   <div class="fld"><label for="c_fw">Firmware file (.bin from PlatformIO: .pio/build/esp32dev/firmware.bin). Mining pauses during the upload, then the miner restarts.</label><input id="c_fw" type="file" accept=".bin"></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="uploadFw()">&#11014; Upload &amp; install</button> <span class="msg" id="fwmsg"></span></div>
  </div>
  <div class="sec" id="loginsec">
   <div class="sec-h">Login (optional)</div>
   <div class="fld"><label><input type="checkbox" id="lg_on" style="width:auto;margin:0 6px 0 0;vertical-align:middle">Ask for user + password for this page and the whole API (off by default). Forgot it? "Forgot login?" on the login page (code on the display), or hold the touch / BOOT 30 s. 90 s = factory reset.</label></div>
   <div class="fld"><label for="lg_user">User</label><input id="lg_user" maxlength="32" autocomplete="username" placeholder="admin"></div>
   <div class="fld"><label for="lg_pw">Password (empty = keep the old one)</label><input id="lg_pw" type="password" maxlength="64" autocomplete="new-password"></div>
   <div style="text-align:center;margin-top:10px"><button type="button" class="swbtn" onclick="saveLogin()">&#128274; Save login</button> <button type="button" class="swbtn" onclick="delLogin()">&#10006; Delete login</button> <span class="msg" id="lgmsg"></span></div>
  </div>
  <div class="sec mine">
   <div class="sec-h">Pool switching</div>
   <div class="fld"><label for="c_altmin">Alternate automatically every N minutes &nbsp;(0 = off, switch on failure only)</label><input id="c_altmin" type="number" min="0" max="1440" value="0"></div>
  </div>
  <div class="sec mine">
   <div class="sec-h">Statistics</div>
   <div class="fld" style="display:flex;align-items:center;gap:8px"><label class="tog" style="flex:1">Keep highest difficulty (also after power loss)<input type="checkbox" id="c_keep" onchange="pSave({keepBest:this.checked})"><span class="sw2"></span></label><button type="button" class="swbtn" style="padding:4px 10px" title="Reset highest difficulty to 0" onclick="if(confirm('Reset highest difficulty to 0?'))pSave({resetBest:true})">&#10005;</button></div>
   <div class="fld">
    <div class="dstat" style="margin-top:4px">Saved in flash only when a new record arrives. Shown on the display after a restart until a higher one comes.</div></div>
   <span class="msg" id="pmsg"></span>
  </div>
  <div class="sec" id="dsec" style="display:none">
   <div class="sec-h">Display <span id="dboard" style="color:var(--dim);font-weight:500;text-transform:none"></span></div>
   <p class="dstat" style="margin:2px 0 6px">Changes here apply immediately (no restart).</p>
   <div class="fld"><label>Screen (also: tap the display)</label><div class="seg" id="d_page"></div></div>
   <div class="fld mine"><label>Clock: top left</label><div class="seg" id="d_ckl"></div></div>
   <div class="fld"><label>Clock: top right</label><div class="seg" id="d_ckr"></div></div>
   <div class="fld mine"><label>Clock: bottom right</label><div class="seg" id="d_ckb"></div></div>
   <div class="fld" id="d_tchf" style="display:none"><label>Touch sensor (NM-TV): pin</label><div class="seg" id="d_tch"></div>
    <div style="margin-top:8px"><button type="button" class="swbtn" onclick="dSave({touchCal:true});setTimeout(()=>dLoad(true),5600)" title="Press, then keep a finger on the sensor for 5 seconds">&#9757; Calibrate touch (hold finger 5 s)</button></div>
    <div class="dstat" style="margin-top:4px" id="d_tchv"></div></div>
   <div class="fld"><label>Design</label><div class="tiles" id="dtiles"></div></div>
   <div class="fld" id="d_rotf" style="display:none"><label>Rotation</label><div class="seg" id="d_rot"></div></div>
   <div class="fld"><label for="d_day" id="d_dayl">Day brightness</label>
    <div class="rng"><input id="d_day" type="range" min="1" max="100"><b id="d_dayv"></b></div></div>
   <div class="fld" id="d_ldrf" style="display:none"><label class="tog">Auto light (light sensor)<input type="checkbox" id="d_ldr" onchange="dSave({autoLight:this.checked})"><span class="sw2"></span></label>
    <div class="dstat" style="margin-top:4px">On: brightness above = minimum (dark room), more light &rarr; brighter up to 100 %.</div></div>
   <div class="fld" id="d_nonf"><label class="tog">Night mode (by time)<input type="checkbox" id="d_non" onchange="dSave({nightOn:this.checked})"><span class="sw2"></span></label></div>
   <div id="d_night">
    <div class="fld"><label for="d_ngt">Night brightness</label>
     <div class="rng"><input id="d_ngt" type="range" min="0" max="100"><b id="d_ngtv"></b></div></div>
    <div class="row2">
     <div class="fld"><label for="d_from">Night from</label><input id="d_from" type="time" onchange="dSave({nightFrom:this.value})"></div>
     <div class="fld"><label for="d_to">Night until</label><input id="d_to" type="time" onchange="dSave({nightTo:this.value})"></div>
    </div>
   </div>
   <div class="dstat" id="dstat"></div>
  </div>
 </div>
 <div class="mfoot">
  <span class="msg" id="cmsg"></span>
  <button class="btn cancel" id="cmode" style="margin-right:auto" onclick="toggleMode()" title="Switch between mining and picture-only mode (restarts)">&#128444; Photoframe mode</button>
  <button class="btn cancel" id="ccancel" onclick="closeCfg()">Cancel</button>
  <button class="btn save" id="csave" onclick="saveCfg()">Save &amp; restart</button>
 </div>
</div></div>

<script>
const $=id=>document.getElementById(id);
let portal=false, lastHist=[];

function setTheme(t){
 document.documentElement.classList.toggle('light',t==='light');
 try{localStorage.setItem('cmTheme',t)}catch(e){}
 $('thDark').className=t==='light'?'':'act';
 $('thLight').className=t==='light'?'act':'';
 if(lastHist.length)draw(lastHist);
}
(function(){let t='dark';try{t=localStorage.getItem('cmTheme')||'dark'}catch(e){}setTheme(t)})();

async function openCfg(){const m=$('cmsg');m.textContent='';m.className='msg';
 $('ccancel').style.display=portal?'none':'';$('cintro').style.display=portal?'':'none';
 $('ctitle').textContent=portal?'Set up miner':'Settings';
 try{const c=await(await fetch('/api/config')).json();
 $('c_name').value=c.minerName||'';$('c_host').value=c.hostname||'';$('c_ssid').value=c.wifiSsid||'';$('c_wpass').value='';
 $('c_ssid2').value=c.wifiSsid2||'';$('c_wpass2').value='';$('c_wpass2').placeholder=c.wifiPass2Set?'•••••• (unchanged)':'';
 fold(portal?6:(c.fold==null?0xFFFF:c.fold));
 $('c_wpass').placeholder=c.wifiPassSet?'•••••• (unchanged)':'';
 for(let i=0;i<2;i++){const p=c.pools[i]||{};$('p'+i+'url').value=p.url||'';$('p'+i+'user').value=p.user||'';$('p'+i+'pass').value=p.pass||'x'}
 $('c_altmin').value=c.poolAltMin||0;
 dLoad();
 $('ov').classList.add('open')}catch(e){alert('Could not load settings')}}
function closeCfg(){if(!portal)$('ov').classList.remove('open')}
// --- Display (ab 1.3.1-d3): Regler wie Duino-Vorlage: beim Ziehen Vorschau (immer nur 1 Anfrage), beim Loslassen speichern
const DESIGNS=[['Classic','#080808','#101410','#f8b800','#48cc40','#38b0f8'],['Espresso','#100c08','#281c10','#e8b068','#88d488','#f0d4b0'],['Night blue','#001018','#102038','#f8d048','#40e078','#50d8f8']];
let dPrevBusy=false,dPrevNext=null,dPrevT=0;
function dPrev(v){if(dPrevBusy){dPrevNext=v;return}dPrevBusy=true;
 fetch('/api/display/preview?value='+v).catch(()=>{}).finally(()=>{dPrevBusy=false;if(dPrevNext!==null){const n=dPrevNext;dPrevNext=null;dPrev(n)}})}
async function dSave(o){const st=$('dstat');
 try{const r=await fetch('/api/display',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});
 const t=await r.text();if(!r.ok){st.textContent=t;st.style.color='var(--red)';return}st.style.color='';dLoad(true)}catch(e){st.textContent='Saving failed'}}
function dSlider(id,key){const el=$(id),v=$(id+'v');
 el.oninput=()=>{v.textContent=el.value+' %';clearTimeout(dPrevT);dPrevT=setTimeout(()=>dPrev(el.value),120)};
 el.onchange=()=>{const o={};o[key]=parseInt(el.value);dSave(o)}}
async function dLoad(statusOnly){let d;try{const r=await fetch('/api/display');if(!r.ok)return;d=await r.json()}catch(e){return}
 $('dsec').style.display='';$('picbtn').style.display='';$('dstat').textContent=d.status+' · display now '+d.nowBri+' %';
 $('d_night').style.opacity=d.nightOn?1:.45;
 {const n=['Dashboard','Clock'];(d.pics||[]).forEach((u,i)=>{if(u)n.push('Pic '+(i+1))});dSeg('d_page','page',d.page,n);if(PF&&$('d_page').firstChild)$('d_page').firstChild.style.display='none'}   // d43: Photoframe ohne Dashboard
 dSeg('d_ckl','ckLeft',d.ckLeft,['Number + kH/s','Number only']);
 dSeg('d_ckr','ckRight',d.ckRight,PF?['Empty','Dollar']:['Blocks','Dollar']);
 dSeg('d_ckb','ckBottom',d.ckBottom,['IP address','Pool']);
 if(d.touch){$('d_tchf').style.display='';const pins=[-1,27,32,33];
  $('d_tch').innerHTML=pins.map(p=>'<button type="button" class="'+(p===d.touchPin?'act':'')+'" onclick="dSave({touchPin:'+p+'})">'+(p<0?'Off':p)+'</button>').join('');
  $('d_tchv').innerHTML='Raw values pin 27 / 32 / 33: '+d.touch.join(' / ')+' &middot; threshold '+d.touchPct+' %'+(d.touchCal?' &middot; <b>'+d.touchCal+'</b>':'')}
 if(statusOnly){$('dtiles').querySelectorAll('.tile').forEach((t,i)=>t.classList.toggle('act',i===d.design));$('d_rot').querySelectorAll('button').forEach((t,i)=>t.className=i===d.rotation?'act':'');return}
 $('dboard').textContent='· '+d.board;
 $('dtiles').innerHTML=DESIGNS.map((x,i)=>'<button type="button" class="tile'+(i===d.design?' act':'')+'" onclick="dSave({design:'+i+'})"><div class="sw" style="background:'+x[1]+'"><i style="background:'+x[2]+'"></i><i style="background:'+x[3]+'"></i><i style="background:'+x[4]+'"></i><i style="background:'+x[5]+'"></i></div>'+x[0]+'</button>').join('');
 $('d_day').value=d.dayBri;$('d_dayv').textContent=d.dayBri+' %';
 $('d_ngt').value=d.nightBri;$('d_ngtv').textContent=d.nightBri+' %';
 $('d_non').checked=d.nightOn;$('d_night').style.opacity=d.nightOn?1:.45;
 $('d_nonf').style.display=$('d_night').style.display=d.hasNight?'':'none';
 $('d_ldrf').style.display=d.hasLdr?'':'none';$('d_ldr').checked=!!d.autoLight;
 $('d_dayl').textContent=d.hasNight?'Day brightness':'Brightness';
 $('d_rotf').style.display=d.hasRotation?'':'none';
 $('d_rot').innerHTML=[0,1,2,3].map(r=>'<button type="button" class="'+(r===d.rotation?'act':'')+'" onclick="dSave({rotation:'+r+'})">'+(r*90)+'&deg;</button>').join('');
 $('d_from').value=d.nightFrom;$('d_to').value=d.nightTo}
let PD={},PICPAGE=null;   // d25: Seite aus der JSON (0 Dashboard, 1 Uhr, 2.. Bild), wird mit Save gesetzt
async function openPics(){let d;try{d=await(await fetch('/api/display')).json()}catch(e){return}PD=d;
 PN=(d.pics||[]).length||10;$('piclist').innerHTML=(d.pics||[]).map((u,i)=>'<div class="fld" id="pr'+i+'" ondragstart="pDs(event,'+i+')" ondragend="pDe(this)" ondragover="pDo(event,this)" ondrop="pDr(event,'+i+')"><label><i class="drag-handle" title="Drag to sort" onpointerdown="this.closest(\'.fld\').draggable=true">&#9776;</i>Picture '+(i+1)+'</label><div class="scanrow"><input id="pu'+i+'" onchange="picPack()" maxlength="200" placeholder="http://192.168.0.99/sensors/..." value="'+(u||'').replace(/"/g,'&quot;')+'"><button type="button" class="scanbtn" title="Show this picture now" onclick="showPic('+i+')">&#9654;</button><button type="button" class="scanbtn" style="color:var(--red)" title="Remove this picture (the following ones move up, saved at once)" onclick="picDel('+i+')">&#128465;</button></div></div>').join('');
 PICPAGE=null;$('p_sec').value=d.picSec||60;$('p_ov').checked=!!d.picOv;$('p_blk').checked=!!d.picBlk;$('p_clk').checked=!!d.picClk;$('p_best').checked=!!d.picBest;$('p_dash').checked=!!d.picDash;$('p_rk').checked=!!d.picRk;$('pstat').style.color='';$('pstat').textContent=d.picMsg||'';$('pov').classList.add('open')}
// d42 (User): leeres Feld -> die Bilder darunter ruecken einen Platz nach oben (auch beim Speichern)
// d42: Ziehen/Loeschen wie Stream-Radio (radio.h): Zeile blasst ab, gelber Strich am Ziel, sofort gespeichert
function pgMap(a,b,pg){if(pg<2)return pg;const u=a.filter(x=>x)[pg-2],k=b.filter(x=>x).indexOf(u);return k<0?pg:2+k}
function picCommit(old){const pg=pgMap(old,picUrls(),PICPAGE!==null?PICPAGE:(PD.page|0));PICPAGE=pg;PD.page=pg;savePics()}
function picDel(i){const old=picUrls(),e=$('pu'+i);if(!old[i])return;if(e)e.value='';picPack();picCommit(old)}
let DSRC=null;function pDs(e,i){DSRC=i;e.currentTarget.classList.add('dragging');e.dataTransfer.effectAllowed='move'}
function pDe(r){r.classList.remove('dragging');r.draggable=false;document.querySelectorAll('.drag-over').forEach(x=>x.classList.remove('drag-over'))}
function pDo(e,r){if(DSRC===null)return;e.preventDefault();e.dataTransfer.dropEffect='move';document.querySelectorAll('.drag-over').forEach(x=>x.classList.remove('drag-over'));r.classList.add('drag-over')}
function pDr(e,i){e.preventDefault();const s=DSRC;DSRC=null;document.querySelectorAll('.drag-over').forEach(x=>x.classList.remove('drag-over'));if(s===null||s===i)return;
 const old=picUrls(),u=old.slice(),m=u.splice(s,1)[0];u.splice(i,0,m);u.forEach((v,k)=>{const el=$('pu'+k);if(el)el.value=v});picPack();picCommit(old)}
function picPack(){const u=picUrls().filter(x=>x);for(let i=0;i<PN;i++){const e=$('pu'+i);if(e)e.value=u[i]||''}}
let PN=10;async function savePics(){picPack();const urls=[];for(let i=0;i<PN;i++){const e=$('pu'+i);urls.push(e?e.value.trim():'')}
 const st=$('pstat');try{const r=await fetch('/api/display',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(Object.assign({pics:urls,picSec:parseInt($('p_sec').value)||60,picOv:$('p_ov').checked,picBlk:$('p_blk').checked,picClk:$('p_clk').checked,picBest:$('p_best').checked,picDash:$('p_dash').checked,picRk:$('p_rk').checked},PICPAGE!==null?{page:PICPAGE}:{}))});PICPAGE=null;
 st.textContent=r.ok?'Saved':await r.text();TKEY='';fLoad()}catch(e){st.textContent='Saving failed'}}
function picUrls(){const u=[];for(let i=0;i<PN;i++){const e=$('pu'+i);u.push(e?e.value.trim():'')}return u}
// Geraetetyp der Datei: NM-TV / CYD quer / CYD hochkant - eine Datei passt nur auf denselben Typ
function picDev(){const b=PD.board||'';return b.startsWith('CYD')?b+(PD.rotation%2?' landscape':' portrait'):b}
function picExport(){const j={espressminer_pictures:1,device:picDev(),pics:picUrls().filter(x=>x),picSec:parseInt($('p_sec').value)||60,picOv:$('p_ov').checked,page:PD.page|0,ip:location.hostname};
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(j,null,1)],{type:'application/json'}));
 a.download='pictures_'+((PD.board||'').startsWith('NM')?'NM-TV':'CYD')+'_'+location.hostname.split('.').pop()+'.json';a.click()}
// d24: Ablehnung deutlich - Hinweisfenster + rote Zeile (graue Zeile wurde uebersehen)
function picRefuse(m){const st=$('pstat');st.style.color='#ff6b6b';st.textContent=m;alert(m+' - nothing was changed.')}
function picImport(inp){const f=inp.files[0];inp.value='';if(!f)return;const r=new FileReader();r.onload=()=>{const st=$('pstat');st.style.color='';let j;
 try{j=JSON.parse(r.result)}catch(e){picRefuse('Not a JSON file');return}
 if(!j||!j.espressminer_pictures||!Array.isArray(j.pics)){picRefuse('Not a picture file from ESPressMiner32');return}
 if(j.device!==picDev()){picRefuse('Wrong device: this file is for "'+j.device+'", this display is "'+picDev()+'"');return}
 for(let i=0;i<PN;i++){const e=$('pu'+i);if(e)e.value=j.pics[i]||''}
 if(j.picSec)$('p_sec').value=j.picSec;if(typeof j.picOv==='boolean')$('p_ov').checked=j.picOv;PICPAGE=Number.isInteger(j.page)?j.page:null;
 st.innerHTML='Loaded '+Math.min(j.pics.length,PN)+' link(s) - press <b>Save</b>.'};r.readAsText(f)}
async function showPic(i){const urls=[];for(let k=0;k<PN;k++){const e=$('pu'+k);urls.push(e?e.value.trim():'')}
 if(!urls[i]){$('pstat').textContent='Empty';return}let page=2;for(let k=0;k<i;k++)if(urls[k])page++;
 await fetch('/api/display',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({pics:urls,page:page})});
 setTimeout(async()=>{try{const d=await(await fetch('/api/display')).json();$('pstat').textContent=d.picMsg||''}catch(e){}},4000)}
function dSeg(id,key,val,names){$(id).innerHTML=names.map((n,i)=>'<button type="button" class="'+(i===val?'act':'')+'" onclick="dSave({'+key+':'+i+'})">'+n+'</button>').join('')}
async function pSave(o){const m=$('pmsg');
 try{const r=await fetch('/api/persist',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});m.textContent=r.ok?'Saved':await r.text()}catch(e){m.textContent='Saving failed'}}
dSlider('d_day','dayBri');dSlider('d_ngt','nightBri');
// --- d36: Bildwaehler auf dem Dashboard (Vorlage MiniTV 5.0025). Kostet den Miner nichts: Vorschaubilder holt der
// Browser selbst vom Bildserver (png=1), Dashboard/Uhr zeichnet der Browser nach. /api/display nur alle 12 s und nur wenn sichtbar.
let D={},PP=[],TKEY='',LS={},fN=0;
function esc(s){return String(s==null?'':s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]))}
function lab(u){if(!u)return'';let m=u.match(/[?&]titel=([^&]*)/);if(m){try{return decodeURIComponent(m[1].replace(/\+/g,' '))}catch(e){return m[1]}}
 let p=u.replace(/^https?:\/\/[^\/]*/,'');let q=p.indexOf('?');let f=(q<0?p:p.slice(0,q)).split('/').pop()||p;return q<0?f:f+p.slice(q,q+12)}
function thumb(u){let v=u.replace(/([?&])png=0\b/,'$1png=1');if(v===u)v+=(/[?&]$/.test(u)?'':(u.includes('?')?'&':'?'))+'png=1';return v}
function isCyd(){return(D.board||'').startsWith('CYD')}
function fWide(){return isCyd()&&D.rotation%2===1}
async function fLoad(){try{const r=await fetch('/api/display',{cache:'no-store'});if(!r.ok)return;D=await r.json();$('picbtn').style.display='';front()}catch(e){}}
async function dPost(o){const fm=$('f_msg');try{const r=await fetch('/api/display',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});
 if(!r.ok){fm.textContent=await r.text();fm.style.color='var(--red)';return false}fm.style.color=''}catch(e){fm.textContent='No connection';return false}
 await fLoad();setTimeout(fLoad,4000);return true}
// Seiten wie am Display: 0 Dashboard, 1 Uhr, 2.. = n-te belegte Bild-URL
function pages(){const P=[{p:0,cv:'dash',i:'⛏',t:'Dashboard',sub:'hashrate, shares'},{p:1,cv:'clock',i:'\u{1F552}',t:'Clock',sub:'time'+(D.ckRight?', dollar':PF?'':', blocks')}];
 let n=0;(D.pics||[]).forEach((u,i)=>{if(u){P.push({p:2+n,slot:i,i:String(i+1),img:thumb(u),t:lab(u),sub:'Picture '+(i+1)});n++}});
 if(PF)P.splice(0,1);   // d43: Photoframe hat kein Dashboard
 P.forEach(x=>x.act=x.p===D.page);PP=P;return P}
function go(i){const x=PP[i];if(x)dPost({page:x.p})}
function tDs(e,i){DSRC=PP[i].slot;e.currentTarget.classList.add('dragging');e.dataTransfer.effectAllowed='move'}
function tDo(e,r,i){if(DSRC===null||!PP[i]||PP[i].slot==null)return;pDo(e,r)}
function tDr(e,i){e.preventDefault();const s=DSRC,x=PP[i];DSRC=null;document.querySelectorAll('.drag-over').forEach(q=>q.classList.remove('drag-over'));if(s===null||!x||x.slot==null||s===x.slot)return;
 const old=(D.pics||[]).slice(),p=old.slice(),m=p.splice(s,1)[0];p.splice(x.slot,0,m);TKEY='';dPost({pics:p,page:pgMap(old,p,D.page)}).then(ok=>{if(ok)$('f_msg').textContent='✔ Picture '+(s+1)+' moved to place '+(x.slot+1)})}
function step(k){const P=pages();let i=P.findIndex(x=>x.act);i=(i+k+P.length)%P.length;go(i)}
function prv(c,k){const g=c.getContext('2d'),W=c.width,H=c.height,ds=DESIGNS[D.design|0]||DESIGNS[0],p=n=>String(n).padStart(2,'0');
 g.fillStyle=ds[1];g.fillRect(0,0,W,H);g.textAlign='center';g.textBaseline='middle';
 if(k==='dash'){g.fillStyle=ds[3];g.font='700 22px sans-serif';g.fillText(LS.minerName||'ESP32 Miner',W/2,34);
  g.fillStyle=ds[2];g.fillRect(14,64,W-28,96);g.fillStyle=ds[4];g.font='700 54px sans-serif';g.fillText(LS.hashrate?LS.hashrate.toFixed(0):'-',W/2,106);
  g.fillStyle=ds[5];g.font='600 18px sans-serif';g.fillText('kH/s',W/2,146);
  g.fillStyle=ds[3];g.font='600 18px sans-serif';g.fillText((LS.rejected|0)+'/'+(LS.accepted|0)+' shares',W/2,196)}
 else{const d=new Date();g.fillStyle=ds[3];g.font='700 76px sans-serif';g.fillText(p(d.getHours())+':'+p(d.getMinutes()),W/2,H/2-12);
  g.fillStyle=ds[5];g.font='600 20px sans-serif';g.fillText(p(d.getDate())+'.'+p(d.getMonth()+1)+'.'+d.getFullYear(),W/2,H/2+52)}}
function front(){const has=(D.pics||[]).some(u=>u),on=D.picDash||PF;$('fbox').style.display=on&&has?'':'none';if(!on||!has)return;   // d43: im Photoframe immer
 const P=pages(),cur=P.find(x=>x.act)||{},cw=fWide()?320:240;
 $('f_dd').innerHTML=P.map((x,i)=>'<option value="'+i+'"'+(x.act?' selected':'')+'>'+esc(x.t+' · '+x.sub)+'</option>').join('');
 const key=P.map(x=>x.t+x.sub+(x.img||'')).join('|')+D.picRk+cw;
 if(key!==TKEY){TKEY=key;$('f_sel').innerHTML=P.map((x,i)=>'<button type="button" class="pg" onclick="go('+i+')"'+(x.slot!=null?' ondragstart="tDs(event,'+i+')" ondragend="pDe(this)" ondragover="tDo(event,this,'+i+')" ondrop="tDr(event,'+i+')"':'')+(x.img&&D.picRk?' oncontextmenu="rk(event,'+i+')" title="Right click: adjust the link (time range, format …)"':'')+'>'+(x.slot!=null?'<i class="drag-handle" title="Drag to sort" onclick="event.stopPropagation()" onpointerdown="this.closest(\'.pg\').draggable=true">&#9776;</i>':'')+'<b>'+(x.img?'<img draggable="false" src="'+esc(x.img)+'" alt="'+x.i+'" loading="lazy" onerror="this.replaceWith(this.alt)">':'<canvas width="'+cw+'" height="240" data-k="'+x.cv+'"></canvas>')+'</b><span>'+esc(x.t)+'</span><small>'+esc(x.sub)+'</small></button>').join('')}
 [...$('f_sel').children].forEach((e,i)=>e.classList.toggle('act',!!(P[i]&&P[i].act)));
 $('f_sel').querySelectorAll('canvas').forEach(c=>prv(c,c.dataset.k));
 const fm=$('f_msg'),pm=D.page>=2;fm.style.color=pm&&D.picMsg&&!/ OK$/.test(D.picMsg)?'var(--red)':'';
 fm.textContent=pm?(D.picMsg||(cur.sub+': '+cur.t)):'On screen: '+(cur.t||'-')}
// Rechtsklick auf eine Bild-Kachel -> Schalter der URL (gleiche Tabelle wie MiniTV / Panel-2 auf .99). CYD: Format + Ausrichtung immer waehlbar.
const SCH={R:{a:'l',x:'Orientation',w:[['V','landscape'],['H','portrait (CYD)']],s:'V'},t:{a:'l',frei:1,x:'Time range (or e.g. 15m, 2h, 5d)',w:[['10','10 min'],['30','30 min'],['1h','1 h'],['3h','3 h'],['6h','6 h'],['12h','12 h'],['treffer','hits']],s:'10'},
 s:{a:'r',x:'Start (hour)',min:-1,max:23,s:'-1',z:v=>+v<0?'rolling':v+':00'},ip:{a:'z',x:'Miner (last IP digit)',min:1,max:254},
 punkte:{a:'h',x:'show single shares',s:'1'},fein:{a:'h',x:'only shares since count start',s:'0'},dotted:{a:'h',x:'dotted line',s:'0'},
 bester:{a:'h',x:'blue best-value line',s:'0'},ecken:{a:'h',x:'corners free (miner boxes)',s:'1'},geist:{a:'h',x:'ghost segments',s:'1'},
 nm:{a:'l',x:'Top strip',w:[['0','normal'],['1','room for miner boxes'],['2','big heading']],s:'0'},cyd:{a:'l',x:'Format',w:[['1','320×240 (CYD wide)'],['0','240×240']],s:'1'},
 min:{a:'z',x:'Scale min'},max:{a:'z',x:'Scale max'},ticks:{a:'z',x:'Scale ticks'},days:{a:'z',x:'Days'},titel:{a:'t',x:'Heading'}};
const SCH_INT=['png','_t','ts'],SCH_STD=['t','titel','min','max','ticks','cyd','R','nm'],SCH_KURVE=['ip','t','s','punkte','fein','dotted','bester'];
const SCH_TG={a:'l',frei:1,x:'Time range (or e.g. 15m, 2h, 5d)',w:[['10','10 min'],['30','30 min'],['1h','1 h'],['3h','3 h'],['6h','6 h'],['12h','12 h'],['1d','1 day'],['2d','2 days'],['3d','3 days'],['7d','7 days'],['14d','14 days'],['30d','30 days'],['heute','today 0–24']],s:'1d'},
 SCH_TG_RE=/(heizung_MixAnalog|tasmoread_|RadioACT_MixAnalog|FunPoolMix)[^\/]*\.php$/;
function rkZu(){document.querySelectorAll('.rk').forEach(m=>m.remove())}
document.addEventListener('pointerdown',e=>{if(!e.target.closest('.rk'))rkZu()});
document.addEventListener('keydown',e=>{if(e.key==='Escape')rkZu()});
function rk(ev,i){const x=PP[i];if(!x||!x.img||!D.picRk)return;ev.preventDefault();rkZu();
 const slot=x.slot,alt=(D.pics||[])[slot];if(!alt)return;let u;try{u=new URL(alt)}catch(e){return}
 const img=$('f_sel').children[i].querySelector('img'),kurve=/miner_kurve\.php$/.test(u.pathname),tage=SCH_TG_RE.test(u.pathname),SD=k=>k==='t'&&tage?SCH_TG:SCH[k],ALT=k=>/^\d+$/.test(k)||k==='days'||k==='T';
 const namen=[...new Set([...(tage?SCH_STD:[]),...u.searchParams.keys(),...(kurve?SCH_KURVE:[]),...(isCyd()?['cyd','R']:[])])].filter(k=>!SCH_INT.includes(k)&&!(PF&&k==='nm')&&!(tage&&ALT(k))&&(SD(k)||u.searchParams.get(k)!=='')),wv={};
 namen.forEach(k=>wv[k]=u.searchParams.has(k)?u.searchParams.get(k):null);
 // CYD ohne cyd= in der URL: gilt als 240x240 (so liefert der Server dann auch)
 if(isCyd()&&wv.cyd==null)wv.cyd='0';
 if(tage&&wv.t==null){const q=u.searchParams,n=[...q.keys()].find(k=>/^\d+$/.test(k));wv.t=q.get('T')==='2'?'heute':(q.get('days')||n||'1')+'d'}
 const neu=()=>{const y=new URL(alt);if(tage)[...y.searchParams.keys()].filter(ALT).forEach(k=>y.searchParams.delete(k));for(const k of namen){const v=wv[k],d=SD(k)&&SD(k).s;
  if(v==null||v===''||(!y.searchParams.has(k)&&(v===d||(k==='cyd'&&v==='0'))))y.searchParams.delete(k);else y.searchParams.set(k,v)}return y.toString().replace(/%2C/g,',').replace(/([?&][^=&]+)=(?=&|$)/g,(q,k)=>u.searchParams.get(k.slice(1))===''&&!alt.includes(k+'=')?k:q)};
 const m=document.createElement('div');m.className='rk';m.style.left=Math.max(4,Math.min(ev.clientX,innerWidth-450))+'px';m.style.top=Math.max(4,Math.min(ev.clientY,innerHeight-430))+'px';
 m.innerHTML='<div class="kopf">&#9881; Adjust · Picture '+(slot+1)+' · '+esc(lab(alt))+'</div>';
 const g=document.createElement('div');g.className='einst';m.append(g);
 const uz=document.createElement('div');uz.className='url';uz.textContent=alt;let pv=null;
 const vor=()=>{const n=neu();uz.textContent=n;clearTimeout(pv);pv=setTimeout(()=>{if(img)img.src=thumb(n)},350)};
 for(const k of namen){const d=SD(k)||{a:'t',x:''},v=wv[k]??d.s??'';
  const n=document.createElement('div');n.className='n';n.innerHTML='<b>'+esc(k)+'</b>'+(d.x?'<br>'+d.x:'');
  let el,w=document.createElement('div');w.className='w';
  if(d.a==='h'){el=document.createElement('input');el.type='checkbox';el.checked=String(v)==='1';el.onchange=()=>{wv[k]=el.checked?'1':'0';vor()}}
  else if(d.a==='r'){el=document.createElement('input');el.type='range';el.min=d.min;el.max=d.max;el.value=v;w.textContent=d.z?d.z(v):v;
   el.oninput=()=>{wv[k]=el.value;w.textContent=d.z?d.z(el.value):el.value;vor()}}
  else if(d.a==='l'&&d.frei){el=document.createElement('input');el.type='text';el.value=v;el.placeholder='e.g. 15m';el.style.width='100%';
   const dl=document.createElement('datalist');dl.id='rk_dl_'+k;
   const fill=x=>{dl.innerHTML='';const n=/^\d+$/.test(x)?x:'';const l=n?[[n,n+' min'],[n+'h',n+' h'],[n+'d',n+(n==='1'?' day':' days')]]:d.w;
    for(const[a,b]of l){const op=document.createElement('option');op.value=a;op.label=b;dl.append(op)}};fill('');
   el.setAttribute('list',dl.id);w.append(dl);const lb=()=>{const t=el.value.trim(),o=d.w.find(q=>q[0]===t)||(/^\d+$/.test(t)?[t,t+' min']:/^\d+h$/.test(t)?[t,parseInt(t)+' h']:/^\d+[dt]$/.test(t)?[t,parseInt(t)+' days']:/^\d+m$/.test(t)?[t,parseInt(t)+' min']:null);w.firstChild&&w.firstChild.nodeType===3&&w.firstChild.remove();w.prepend(o?o[1]:'')};lb();
   el.onfocus=()=>{el.dataset.alt=el.value;el.value=''};el.onblur=()=>{if(!el.value.trim())el.value=el.dataset.alt||''};
   el.oninput=()=>{const x=el.value.trim().toLowerCase();fill(x);if(x){wv[k]=x;lb();vor()}}}
  else if(d.a==='l'){el=document.createElement('select');const o=[...d.w];if(v&&!o.some(q=>q[0]===v))o.unshift([v,v]);
   for(const[a,b]of o){const op=document.createElement('option');op.value=a;op.textContent=b;el.append(op)}el.value=v;el.onchange=()=>{wv[k]=el.value;vor()}}
  else{el=document.createElement('input');el.type=d.a==='z'?'number':'text';if(d.min!=null)el.min=d.min;if(d.max!=null)el.max=d.max;el.value=v;el.oninput=()=>{wv[k]=el.value;vor()}}
  g.append(n,el,w)}
 if(!namen.length)g.innerHTML='<div class="n">This link has no switches.</div>';
 g.append(uz);const kn=document.createElement('div');kn.className='kn';
 const ab=document.createElement('button');ab.type='button';ab.textContent='Cancel';
 const ok=document.createElement('button');ok.type='button';ok.className='ok';ok.textContent='Apply';
 // d42 (User): Loeschen direkt im Rechtsklick-Fenster, die Bilder dahinter ruecken einen Platz nach oben
 const del=document.createElement('button');del.type='button';del.className='del';del.textContent='🗑 Delete';del.title='Remove this picture, the following ones move up';
 del.onclick=async()=>{if(!confirm('Delete picture '+(slot+1)+'?\n'+alt))return;const p=(D.pics||[]).slice();p.splice(slot,1);p.push('');rkZu();TKEY='';
  const o={pics:p};if(D.page>x.p)o.page=D.page-1;if(await dPost(o)){$('f_msg').textContent='✔ Picture '+(slot+1)+' deleted, the following ones moved up'}};
 ab.onclick=()=>{if(img)img.src=thumb(alt);rkZu()};
 ok.onclick=async()=>{const p=(D.pics||[]).slice();p[slot]=neu();rkZu();TKEY='';if(await dPost({pics:p,page:x.p})){$('f_msg').textContent='✔ Picture '+(slot+1)+' saved and shown on the display'}};
 kn.append(del,ab,ok);g.append(kn);document.body.append(m)}
fLoad();
async function saveCfg(){const m=$('cmsg'),b=$('csave');
 const body={minerName:$('c_name').value,hostname:$('c_host').value,wifiSsid:$('c_ssid').value,wifiPass:$('c_wpass').value,
 wifiSsid2:$('c_ssid2').value,wifiPass2:$('c_wpass2').value,
 poolAltMin:parseInt($('c_altmin').value)||0,
 pools:[0,1].map(i=>({url:$('p'+i+'url').value,user:$('p'+i+'user').value,pass:$('p'+i+'pass').value}))};
 b.disabled=true;m.className='msg';m.textContent='Saving ...';
 try{const r=await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
 const t=await r.text();if(!r.ok){m.className='msg err';m.textContent=t;b.disabled=false;return}
 m.className='msg ok';
 if(portal){m.textContent='Saved! Restarting and connecting to "'+body.wifiSsid+'". Then open: http://'+body.hostname+'.local/';return}
 m.textContent='Saved. Miner is restarting (about 15 s) ...';waitBack()}
 catch(e){m.className='msg err';m.textContent='Saving failed';b.disabled=false}}
function waitBack(){setTimeout(async function p(){try{await fetch('/api/stats',{cache:'no-store'});location.reload()}catch(e){setTimeout(p,2000)}},8000)}
// Abschnitte auf-/zuklappen (wie .81): Bit i = Abschnitt i offen. 0xFFFF = Standard
// (General, Wi-Fi 1, Primary offen). Zustand im Miner gespeichert -> Handy und PC gleich.
function fold(bits){const S=[...document.querySelectorAll('#ov .sec')];
 S.forEach((k,i)=>{const o=bits==0xFFFF?(i<2||i==3):(bits>>i)&1;k.classList.toggle('zu',!o);
  k.firstElementChild.onclick=()=>{k.classList.toggle('zu');if(portal)return;let b=0;S.forEach((x,j)=>{if(!x.classList.contains('zu'))b|=1<<j});
   fetch('/api/fold?b='+b,{method:'POST'}).catch(()=>{})}})}
async function saveWifi2(){if(portal){$('w2msg').textContent='in the setup portal: use Save & restart';return}
 $('w2msg').textContent='saving ...';
 try{const r=await fetch('/api/wifi2',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({wifiSsid2:$('c_ssid2').value.trim(),wifiPass2:$('c_wpass2').value})});
  $('w2msg').textContent=(r.ok?'✔ ':'')+await r.text()}catch(e){$('w2msg').textContent='failed'}}
['c_ssid2','c_wpass2'].forEach(i=>{const e=$(i);if(e)e.addEventListener('keydown',ev=>{if(ev.key==='Enter'){ev.preventDefault();saveWifi2()}})});
async function loadLogin(){try{const l=await(await fetch('/api/login')).json();$('lg_on').checked=!!l.on;$('lg_user').value=l.user||'admin'}catch(e){}}
async function saveLogin(){const on=$('lg_on').checked;
 if(on&&!confirm('Switch the login on?\nFrom now on the browser asks for user and password.'))return;
 try{const r=await fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({on:on,user:$('lg_user').value.trim(),pw:$('lg_pw').value})});
 $('lgmsg').textContent=(r.ok?'✔ ':'')+await r.text();if(r.ok)$('lg_pw').value=''}catch(e){$('lgmsg').textContent='failed'}}
async function delLogin(){if(!confirm('Delete user and password and switch the login off?'))return;
 try{const r=await fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({delete:true})});
 $('lgmsg').textContent=(r.ok?'\u2714 ':'')+await r.text();if(r.ok){$('lg_on').checked=false;$('lg_pw').value=''}}catch(e){$('lgmsg').textContent='failed'}}
loadLogin();
// d17: Passwort-Auge an jedem Passwortfeld (User 18.11.)
document.querySelectorAll('input[type=password]').forEach(i=>{const w=document.createElement('div');w.className='scanrow';
 i.parentNode.insertBefore(w,i);w.appendChild(i);const b=document.createElement('button');b.type='button';b.className='scanbtn';
 b.title='Show / hide password';b.textContent='👁';b.style.opacity='.55';
 b.onclick=()=>{const s=i.type==='password';i.type=s?'text':'password';b.style.opacity=s?'1':'.55'};w.appendChild(b)});
function uploadFw(){const f=$('c_fw').files[0];if(!f){$('fwmsg').textContent='choose a .bin file first';return}
 if(!confirm('Install '+f.name+' ('+(f.size/1024).toFixed(0)+' KB)?\nMining pauses, then the miner restarts.'))return;
 const fd=new FormData();fd.append('firmware',f,f.name);const x=new XMLHttpRequest();
 x.upload.onprogress=e=>{if(e.lengthComputable)$('fwmsg').textContent='uploading '+Math.round(e.loaded*100/e.total)+' %'};
 x.onload=()=>{$('fwmsg').textContent=x.responseText;if(x.status==200){setTimeout(()=>location.reload(),15000)}};
 x.onerror=()=>{$('fwmsg').textContent='upload failed'};x.open('POST','/api/update');x.send(fd)}
async function swapWifi(){if(portal||!$('c_ssid2').value.trim()){alert('Enter and save Wi-Fi 2 first');return}
 if(!confirm('Swap Wi-Fi 1 and Wi-Fi 2 permanently?\nSaved right away, the current connection stays.'))return;
 try{const r=await fetch('/api/swapwifi',{method:'POST'});const t=await r.text();if(!r.ok){alert(t);return}}catch(e){}
 openCfg()}
async function switchPool(){if(!confirm('Swap Primary and Secondary Pool permanently?\nSaved right away, the miner connects to the new Primary (no restart).'))return;
 const b=$('swbtn');b.disabled=true;b.textContent='swapping ...';
 try{const r=await fetch('/api/switchpool',{method:'POST'});const t=await r.text();if(!r.ok){alert(t);b.disabled=false;b.innerHTML='&#8645; Swap pools (saved)';return}}catch(e){}
 setTimeout(()=>{b.disabled=false;b.innerHTML='&#8645; Swap pools (saved)';if($('ov').classList.contains('open'))openCfg()},2500)}
async function scanWifi(n){const x=n==2?'2':'',b=$('scanbtn'+x),sel=$('ssidsel'+x);b.disabled=true;const old=b.innerHTML;b.textContent='Scanning ...';
 try{const j=await(await fetch('/api/scan')).json();const ns=j.nets||[];
 ns.sort((a,c)=>c.rssi-a.rssi);
 sel.innerHTML='<option value="">'+(ns.length?('-- '+ns.length+' networks found --'):'-- no networks found --')+'</option>';
 ns.forEach(n=>{const o=document.createElement('option');o.value=n.ssid;
  const q=n.rssi>-60?'++++':n.rssi>-70?'+++':n.rssi>-80?'++':'+';
  o.textContent=n.ssid+'   ['+q+']'+(n.lock?' 🔒':'');sel.appendChild(o)});
 sel.style.display=''}catch(e){alert('Wi-Fi scan failed')}
 b.disabled=false;b.innerHTML=old}

function fd(d){if(d<1)return d.toFixed(6);const u=['','K','M','G','T','P'];let i=0;while(d>=1000&&i<5){d/=1000;i++}return d.toFixed(2)+u[i]}
function fu(s){const d=Math.floor(s/86400);s%=86400;const p=n=>String(n).padStart(2,'0');
 return(d?d+'d ':'')+p(Math.floor(s/3600))+':'+p(Math.floor(s/60)%60)+':'+p(s%60)}
function fh(h){const u=['','K','M','G','T'];let i=0;while(h>=1000&&i<4){h/=1000;i++}return h.toFixed(2)+' '+u[i]+'Hashes'}
function draw(h){lastHist=h;const c=$('cv'),r=devicePixelRatio||1,w=c.clientWidth,H=c.clientHeight;
 c.width=w*r;c.height=H*r;const x=c.getContext('2d');x.scale(r,r);x.clearRect(0,0,w,H);
 if(h.length<2)return;const mx=Math.max(...h)*1.15||1;
 const cs=getComputedStyle(document.documentElement);
 const grid=cs.getPropertyValue('--line').trim(),lab=cs.getPropertyValue('--dim').trim(),acc=cs.getPropertyValue('--accent').trim();
 x.strokeStyle=grid;x.fillStyle=lab;x.font='11px sans-serif';x.lineWidth=1;
 for(let g=0;g<=4;g++){const y=H-18-(H-26)*g/4;x.beginPath();x.moveTo(40,y);x.lineTo(w,y);x.stroke();x.fillText(Math.round(mx*g/4),2,y+4)}
 x.beginPath();h.forEach((v,i)=>{const px=40+(w-40)*i/(h.length-1),py=H-18-(H-26)*v/mx;i?x.lineTo(px,py):x.moveTo(px,py)});
 x.strokeStyle=acc;x.lineWidth=2;x.stroke();x.lineTo(w,H-18);x.lineTo(40,H-18);x.closePath();
 x.fillStyle=acc+'22';x.fill()}
// d43: Betriebsart - Photoframe versteckt den ganzen Miner (Klasse mine), zeigt die Bildmonitor-Teile (Klasse pf) wie MiniTV
let PF=false;
function pfFill(s){if(!PF)return;const n=(D.pics||[]).filter(u=>u).length,P=pages(),cur=P.find(x=>x.act)||{},pm=D.page>=2;
 $('k_mode').textContent=pm&&cur.slot!=null?'Pic '+(cur.slot+1):(cur.t||'-');$('k_modes').textContent='reload every '+(D.picSec||60)+' s';
 $('k_pic').textContent=n?(pm?(D.page-1)+' / '+n:'- / '+n):'-';
 $('k_pics').innerHTML=!pm?'not on screen':(D.picMsg&&!/ OK$/.test(D.picMsg)?'<span style="color:var(--red)">'+esc(D.picMsg)+'</span>':'<span style="color:var(--green)">OK</span>');
 $('k_bri').textContent=(D.nowBri!=null?D.nowBri:'-')+' %';$('k_bris').textContent=D.hasLdr?(D.autoLight?'auto light':'auto light off'):'fixed';
 $('k_upt').textContent=fu(s.uptime);$('k_ups').textContent=s.ip+' · '+s.hostname;$('k_up').textContent=fu(s.uptime)+' · '+s.ip+' · '+s.hostname;
 $('i_reset').textContent=s.resetReason||'-';$('p_url').textContent=pm?((D.pics||[]).filter(u=>u)[D.page-2]||'-'):'-'}
async function toggleMode(){const to=PF;   // PF an -> zurueck zum Mining
 if(!confirm(to?'Switch to MINING mode?\nThe device restarts and mines again.':'Switch to PHOTOFRAME mode?\nMining and pool stop, the device restarts as a picture monitor (cooler, less power).\nPictures and all settings stay.'))return;
 const m=$('cmsg');m.className='msg';m.textContent='Switching ...';
 try{const r=await fetch('/api/mining',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({mining:to})});m.textContent=await r.text();if(r.ok)waitBack()}catch(e){m.textContent='No connection'}}
async function tick(){try{const s=await(await fetch('/api/stats')).json();LS=s;
 if(PF!==(s.mode==='photoframe')){PF=s.mode==='photoframe';document.body.classList.toggle('pf',PF);$('cmode').innerHTML=PF?'&#9935; Mining mode':'&#128444; Photoframe mode';TKEY='';fLoad()}if($('fbox').style.display!=='none'){if(++fN%4===0)fLoad();else $('f_sel').querySelectorAll('canvas').forEach(c=>prv(c,c.dataset.k))}
 if(s.minerName){$('mn').textContent=s.minerName;document.title=s.minerName}
 $('hr').textContent=s.hashrate.toFixed(1);$('avg').textContent=s.average.toFixed(1);
 const tot=s.accepted+s.rejected;$('sh').textContent=s.rejected+'/'+s.accepted+'/'+(tot?s.accepted*100/tot:100).toFixed(1)+'%';
 $('shsub').textContent=s.submitted+' sent / '+s.accepted+' accepted · '+s.rejected+' rejected';
 {const we=s.waveErrors||0, le=(s.hwErrors||0)-we;
  // v1.3.1: Wellen-Teil nur mit SHOW_WAVE_ERRORS 1 (config.h, kommt als showWave aus /api/stats)
  $('shsub2').textContent=le+' discarded (calculation errors)'
    +(s.showWave&&we?' (+'+we+' from '+(s.guardBursts||0)+' Wi-Fi wave'+((s.guardBursts||0)==1?'':'s')+')':'');}
 $('best').textContent=fd(s.bestDiff);$('bestsub').textContent=s.keepBest?'kept (saved)':'since start';if(s.opSeconds!=null)$('optime').textContent=Math.floor(s.opSeconds/86400)+' d '+Math.floor(s.opSeconds/3600%24)+' h';if($('c_keep'))$('c_keep').checked=!!s.keepBest;$('up').textContent=fu(s.uptime)+(s.restarts?' ↻'+s.restarts:'');$('up').title=s.restarts?s.restarts+' restart(s) without power loss - uptime continues':'since power-on';$('tot').textContent=fh(s.totalHashes);
 $('pool').textContent=s.noPool?'no pool yet - enter it in Settings':s.pool+(s.authorized?'':s.connected?' (connecting...)':' (disconnected)');
 $('pd').className='dot'+(s.authorized?' on':'');$('pname').textContent=s.poolName+(s.poolAltMin?' ⇆ every '+s.poolAltMin+' min':'');$('user').textContent=s.user;
 $('swbtn').style.display=s.hasSecondary?'':'none';
 $('pdiff').textContent=fd(s.poolDiff);$('ndiff').textContent=fd(s.netDiff);$('blk').textContent=s.blocks;
 $('wifi').textContent=(s.wifiNet==2?'Wi-Fi 2 · ':'')+s.ip+' · '+s.rssi+' dBm';$('wifi').title=s.ssid||'';
 $('ctemp').textContent=(s.chipTemp?s.chipTemp.toFixed(1)+' °C':'-')+(s.thermalLevel?' · '+s.thermal:'');$('heap').textContent=(s.heap/1024).toFixed(1)+' KB';
 $('ver').textContent=s.version+(s.photoframe?' / Photoframe '+s.photoframe:'');pfFill(s);if(!PF)draw(s.history);if(s.portal&&!portal){portal=true;openCfg()}}catch(e){$('pd').className='dot'}}
tick();setInterval(tick,3000);addEventListener('resize',()=>{if(lastHist.length)draw(lastHist)});
</script></body></html>)rawliteral";
