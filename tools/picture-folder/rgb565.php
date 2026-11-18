<?php
// ESPressMiner32 picture folder - drop JPG/PNG/GIF files into a folder, the miner gets them as raw RGB565.
//
// Install: copy this file next to a folder "pictures/" on any web server with PHP + GD
//          (Apache/nginx on a Raspberry Pi, NAS, web space ...), put your pictures into "pictures/".
// Miner:   web UI -> tab "Pictures" -> URL, e.g.  http://192.168.0.10/minerpics/rgb565.php
//
// Switches (query string):
//   cats         use the folder "cats/" next to this file (any folder name), default "pictures/"
//   (none)       240 x 240  - NM-TV, CYD portrait, CYD landscape with side margins (overlay in the margins)
//   cyd=1        320 x 240  - CYD landscape, full screen
//   R=H          240 x 320  - CYD portrait, full screen (firmware d15+)
//   rot=90       turn the picture first: 90 / 180 / 270 degrees clockwise (phone photos lying on the side)
//   Z=1         zoom to fill (crop the edges), default = fit the whole picture with black bars
//   img=cat.jpg  always this picture, default = a random picture from the folder on every request
//   png=1        PNG preview for the browser (check the result before you enter the URL in the miner)
// Examples:
//   .../rgb565.php                     random picture, 240x240, black bars
//   .../rgb565.php?cyd=1&Z=1           random picture, 320x240 full screen, cropped
//   .../rgb565.php?cats                random picture from cats/
//   .../rgb565.php?holiday&cyd=1       random picture from holiday/, 320x240
//   .../rgb565.php?img=cat.jpg&png=1   preview of cat.jpg in the browser
//
// Output: RGB565 big-endian, rows top to bottom, 115200 bytes (240x240) or 153600 bytes (320x240).
// The miner appends ?t=<millis> / &t=<millis> against caches - ignored here.

// Folder: a bare word in the URL picks a folder next to this file, e.g. rgb565.php?cats -> cats/
// (or dir=cats). Without one: pictures/. Only folders directly next to this file, no paths.
$dir = __DIR__ . '/pictures/';
$pick = $_GET['dir'] ?? '';
if ($pick === '') foreach ($_GET as $k => $v) if ($v === '' && is_dir(__DIR__ . '/' . basename($k))) { $pick = $k; break; }
if ($pick !== '') {
    $pick = basename($pick);
    if ($pick === '' || $pick[0] === '.' || !is_dir(__DIR__ . '/' . $pick)) { http_response_code(404); echo 'Folder not found'; exit; }
    $dir = __DIR__ . '/' . $pick . '/';
}

$wide = isset($_GET['cyd']) && $_GET['cyd'] != '0';
$zoom = isset($_GET['Z'])   && $_GET['Z']   != '0';
$tall = isset($_GET['R'])   && strtoupper(trim($_GET['R'])) === 'H';
$rot  = (int)($_GET['rot'] ?? 0);
$W = $wide ? 320 : 240;
$H = $tall ? 320 : 240;
if ($wide && $tall) { http_response_code(400); echo 'cyd=1 and R=H together make no sense'; exit; }

function fail($code, $text) { http_response_code($code); header('Content-Type: text/plain'); echo $text; exit; }

if (!function_exists('imagecreatetruecolor')) fail(500, 'PHP GD extension missing (Debian: apt install php-gd)');

// 1. pick the picture
if (isset($_GET['img']) && $_GET['img'] !== '') {
    $file = $dir . basename($_GET['img']);       // basename: no ../ out of the folder
    if (!is_file($file)) fail(404, 'Picture not found');
} else {
    $all = glob($dir . '*.{gif,jpg,jpeg,png,GIF,JPG,JPEG,PNG}', GLOB_BRACE);
    if (!$all) fail(404, 'No pictures in the folder');
    $file = $all[array_rand($all)];
}

// 2. load
switch (strtolower(pathinfo($file, PATHINFO_EXTENSION))) {
    case 'gif':  $src = @imagecreatefromgif($file);  break;
    case 'jpg':
    case 'jpeg': $src = @imagecreatefromjpeg($file); break;
    case 'png':  $src = @imagecreatefrompng($file);  break;
    default:     $src = false;
}
if (!$src) fail(500, 'Picture could not be read');
if (in_array($rot, [90, 180, 270], true)) {       // imagerotate turns counter-clockwise
    $r = imagerotate($src, 360 - $rot, 0);
    if ($r) { imagedestroy($src); $src = $r; }
}

// 3. scale onto a black W x H canvas
$dst = imagecreatetruecolor($W, $H);
imagefill($dst, 0, 0, imagecolorallocate($dst, 0, 0, 0));
$sw = imagesx($src); $sh = imagesy($src);
$tr = $W / $H; $sr = $sw / $sh;
if ($zoom) {                                      // fill: crop the middle part
    if ($sr > $tr) { $cw = (int)round($sh * $tr); $ch = $sh; } else { $cw = $sw; $ch = (int)round($sw / $tr); }
    imagecopyresampled($dst, $src, 0, 0, (int)(($sw - $cw) / 2), (int)(($sh - $ch) / 2), $W, $H, $cw, $ch);
} else {                                          // fit: whole picture, black bars, never stretched
    if ($sr > $tr) { $nw = $W; $nh = (int)round($W / $sr); } else { $nh = $H; $nw = (int)round($H * $sr); }
    imagecopyresampled($dst, $src, (int)(($W - $nw) / 2), (int)(($H - $nh) / 2), 0, 0, $nw, $nh, $sw, $sh);
}
imagedestroy($src);

// no compression/buffering -> correct Content-Length (the miner checks the size)
if (function_exists('apache_setenv')) @apache_setenv('no-gzip', '1');
@ini_set('zlib.output_compression', '0');
while (ob_get_level() > 0) @ob_end_clean();

// 4a. browser preview
if (isset($_GET['png']) && $_GET['png'] != '0') {
    header('Content-Type: image/png');
    header('Cache-Control: no-store');
    imagepng($dst);
    exit;
}

// 4b. raw RGB565 big-endian for the miner
$buf = '';
for ($y = 0; $y < $H; $y++) {
    for ($x = 0; $x < $W; $x++) {
        $c = imagecolorat($dst, $x, $y);
        $v = ((($c >> 16) & 0xF8) << 8) | ((($c >> 8) & 0xFC) << 3) | (($c & 0xFF) >> 3);
        $buf .= chr($v >> 8) . chr($v & 0xFF);
    }
}
imagedestroy($dst);
header('Content-Type: application/octet-stream');
header('Content-Length: ' . strlen($buf));
header('Cache-Control: no-store');
echo $buf;
