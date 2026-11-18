<?php
// ESPressMiner32 picture folder - overview page. Lists every picture folder next to this file with ready-made URLs.
// Lives next to rgb565.php. New folder = new picture source, no new script needed.
// Language: browser setting (de/en), or ?lang=de / ?lang=en

$lang = $_GET['lang'] ?? (stripos($_SERVER['HTTP_ACCEPT_LANGUAGE'] ?? '', 'de') === 0 ? 'de' : 'en');
$T = [
  'en' => [
    'title' => 'Picture folders', 'sub' => 'One script, as many folders as you like. Every request shows a random picture of the folder.',
    'folders' => 'Folders', 'pics' => 'pictures', 'none' => 'No folders yet – create one next to rgb565.php and drop JPG/PNG/GIF files in.',
    'url' => 'URL for the miner (web UI → tab Pictures)', 'copy' => 'copy', 'copied' => 'copied',
    'switches' => 'Switches', 'sw' => 'Switch', 'what' => 'What it does',
    'rows' => [
      ['?<i>folder</i>', 'folder next to rgb565.php (e.g. <code>?cats</code>), without: <code>pictures/</code>'],
      ['(nothing)', '240 × 240 – NM-TV, CYD with side margins (overlay in the margins)'],
      ['cyd=1', '320 × 240 – CYD landscape, full screen'],
      ['R=H', '240 × 320 – CYD portrait, full screen (firmware d15+)'],
      ['Z=1', 'zoom to fill, edges are cut off (default: whole picture with black bars)'],
      ['rot=90', 'turn first: 90 / 180 / 270° clockwise'],
      ['img=name.jpg', 'always this picture instead of a random one'],
      ['png=1', 'PNG preview for the browser – never in the miner'],
    ],
    'how' => 'How to', 'steps' => [
      'Create a folder next to this page (e.g. <code>cats</code>) and copy pictures into it.',
      'Copy the URL of the folder below, add switches if needed (<code>&amp;cyd=1</code>, <code>&amp;Z=1</code> …).',
      'Miner web UI → tab <b>Pictures</b> → paste the URL, choose the reload time, overlay on/off.',
    ],
    'variant' => 'Variants', 'preview' => 'preview',
  ],
  'de' => [
    'title' => 'Bilderordner', 'sub' => 'Ein Skript, beliebig viele Ordner. Jeder Abruf zeigt ein zufälliges Bild aus dem Ordner.',
    'folders' => 'Ordner', 'pics' => 'Bilder', 'none' => 'Noch keine Ordner – neben rgb565.php einen anlegen und JPG/PNG/GIF hineinlegen.',
    'url' => 'URL für den Miner (Weboberfläche → Reiter Pictures)', 'copy' => 'kopieren', 'copied' => 'kopiert',
    'switches' => 'Schalter', 'sw' => 'Schalter', 'what' => 'Wirkung',
    'rows' => [
      ['?<i>ordner</i>', 'Ordner neben rgb565.php (z. B. <code>?katzen</code>), ohne: <code>pictures/</code>'],
      ['(nichts)', '240 × 240 – NM-TV, CYD mit Rand (Einblendung im Rand)'],
      ['cyd=1', '320 × 240 – CYD quer, Vollbild'],
      ['R=H', '240 × 320 – CYD hochkant, Vollbild (ab Firmware d15)'],
      ['Z=1', 'formatfüllend zoomen, Ränder werden abgeschnitten (sonst ganzes Bild mit schwarzen Balken)'],
      ['rot=90', 'vorher drehen: 90 / 180 / 270° im Uhrzeigersinn'],
      ['img=name.jpg', 'immer dieses Bild statt Zufall'],
      ['png=1', 'PNG-Vorschau für den Browser – nie in den Miner'],
    ],
    'how' => 'So geht’s', 'steps' => [
      'Neben dieser Seite einen Ordner anlegen (z. B. <code>katzen</code>) und Bilder hineinkopieren.',
      'Unten die URL des Ordners kopieren, bei Bedarf Schalter anhängen (<code>&amp;cyd=1</code>, <code>&amp;Z=1</code> …).',
      'Miner-Weboberfläche → Reiter <b>Pictures</b> → URL einfügen, Ladezeit wählen, Einblendung an/aus.',
    ],
    'variant' => 'Varianten', 'preview' => 'Vorschau',
  ],
];
$t = $T[$lang] ?? $T['en'];

$self = 'http://' . ($_SERVER['HTTP_HOST'] ?? 'localhost') . rtrim(dirname($_SERVER['SCRIPT_NAME'] ?? '/'), '/') . '/rgb565.php';
$folders = [];
foreach (glob(__DIR__ . '/*', GLOB_ONLYDIR) as $d) {
    $n = basename($d);
    if ($n[0] === '.' || $n[0] === '_') continue;          // _ and . = hidden
    $folders[$n] = count(glob($d . '/*.{gif,jpg,jpeg,png,GIF,JPG,JPEG,PNG}', GLOB_BRACE));
}
ksort($folders, SORT_NATURAL | SORT_FLAG_CASE);
$h = fn($s) => htmlspecialchars($s, ENT_QUOTES);
$variants = ['' => '240×240', '&cyd=1' => '320×240', '&R=H' => '240×320', '&Z=1' => 'Zoom', '&cyd=1&Z=1' => '320×240 Zoom'];
?><!doctype html>
<html lang="<?= $h($lang) ?>"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title><?= $h($t['title']) ?></title>
<style>
:root{--bg:#14161a;--card:#1d2026;--line:#2c3038;--text:#e6e6e6;--muted:#9aa0a8;--acc:#e0a040;--ok:#5fbf6f}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--text);font:15px/1.5 system-ui,sans-serif}
main{max-width:980px;margin:0 auto;padding:20px 16px}h1{margin:0 0 4px;font-size:26px}h2{margin:28px 0 10px;font-size:18px;color:var(--acc)}
.sub{color:var(--muted);margin:0 0 8px}code{background:#0d0f12;padding:1px 5px;border-radius:4px;font-size:13px}
table{width:100%;border-collapse:collapse}td,th{padding:6px 8px;border-bottom:1px solid var(--line);text-align:left;vertical-align:top}
th{color:var(--muted);font-weight:600}ol{padding-left:20px}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(290px,1fr));gap:14px}
.card{background:var(--card);border:1px solid var(--line);border-radius:10px;padding:12px;display:flex;flex-direction:column;gap:8px}
.card img{width:100%;max-width:240px;aspect-ratio:1;object-fit:contain;background:#000;border-radius:6px;align-self:center}
.name{font-weight:700;font-size:17px}.cnt{color:var(--muted);font-size:13px}
.url{display:flex;gap:6px}.url input{flex:1;min-width:0;background:#0d0f12;color:var(--text);border:1px solid var(--line);border-radius:6px;padding:5px 7px;font:12px monospace}
button{background:var(--acc);color:#111;border:0;border-radius:6px;padding:5px 10px;font-weight:600;cursor:pointer}button.ok{background:var(--ok)}
.var{display:flex;flex-wrap:wrap;gap:6px}.var a{color:var(--acc);font-size:13px;text-decoration:none;border:1px solid var(--line);border-radius:5px;padding:1px 6px}
.lang{float:right;font-size:13px}.lang a{color:var(--muted)}
</style></head><body><main>
<div class="lang"><a href="?lang=de">DE</a> · <a href="?lang=en">EN</a></div>
<h1>🖼 <?= $h($t['title']) ?></h1><p class="sub"><?= $h($t['sub']) ?></p>

<h2><?= $h($t['how']) ?></h2><ol><?php foreach ($t['steps'] as $s) echo "<li>$s</li>"; ?></ol>

<h2><?= $h($t['folders']) ?> (<?= count($folders) ?>)</h2>
<?php if (!$folders): ?><p class="sub"><?= $h($t['none']) ?></p><?php endif; ?>
<div class="grid">
<?php foreach ($folders as $n => $c): $u = $self . '?' . rawurlencode($n); ?>
  <div class="card">
    <div><span class="name">📁 <?= $h($n) ?></span> <span class="cnt"><?= $c ?> <?= $h($t['pics']) ?></span></div>
    <?php if ($c): ?><img loading="lazy" src="<?= $h($u) ?>&amp;png=1" alt=""><?php endif; ?>
    <div class="cnt"><?= $h($t['url']) ?></div>
    <div class="url"><input readonly value="<?= $h($u) ?>"><button onclick="cp(this)"><?= $h($t['copy']) ?></button></div>
    <div class="var"><span class="cnt"><?= $h($t['preview']) ?>:</span><?php foreach ($variants as $q => $l) echo '<a target="_blank" href="' . $h($u . $q . '&png=1') . '">' . $h($l) . '</a>'; ?></div>
  </div>
<?php endforeach; ?>
</div>

<h2><?= $h($t['switches']) ?></h2>
<table><tr><th><?= $h($t['sw']) ?></th><th><?= $h($t['what']) ?></th></tr>
<?php foreach ($t['rows'] as $r) echo '<tr><td><code>' . $r[0] . '</code></td><td>' . $r[1] . '</td></tr>'; ?>
</table>
<p class="sub" style="margin-top:14px">ESPressMiner32 · rgb565.php · RGB565 big-endian, 115200 / 153600 bytes</p>
</main>
<script>
function cp(b){const i=b.previousElementSibling;i.select();
 (navigator.clipboard?navigator.clipboard.writeText(i.value):Promise.reject()).catch(()=>document.execCommand('copy'));
 const o=b.textContent;b.textContent=<?= json_encode($t['copied']) ?>;b.classList.add('ok');setTimeout(()=>{b.textContent=o;b.classList.remove('ok')},1500);}
</script>
</body></html>
