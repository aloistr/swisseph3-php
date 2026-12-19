--TEST--
Star names: a long name is cut on a copy (the PHP string is not changed), no overflow; the full name is returned
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// The library reads at most 40 characters of a star name. Until 19 Dec 2026
// the extension cut a longer name by writing a NUL into the PHP string, and
// swe_gauquelin_sector() and swe_lun_occult_where() copied it with strcpy()
// into 256 bytes on the stack (a name of 5000 characters crashed PHP).
swe_set_ephe_path(__DIR__);
$jd = 2451545.0;
$calls = [
  'swe_fixstar' => function ($s) use ($jd) { return swe_fixstar($s, $jd, 0); },
  'swe_fixstar2' => function ($s) use ($jd) { return swe_fixstar2($s, $jd, 0); },
  'swe_fixstar_ut' => function ($s) use ($jd) { return swe_fixstar_ut($s, $jd, 0); },
  'swe_fixstar2_ut' => function ($s) use ($jd) { return swe_fixstar2_ut($s, $jd, 0); },
  'swe_fixstar_mag' => function ($s) { return swe_fixstar_mag($s); },
  'swe_fixstar2_mag' => function ($s) { return swe_fixstar2_mag($s); },
  'swe_gauquelin_sector' => function ($s) use ($jd) {
    return swe_gauquelin_sector($jd, 0, $s, 0, 0, 8.55, 47.38, 400, 1013.25, 15); },
  'swe_lun_occult_where' => function ($s) use ($jd) { return swe_lun_occult_where($jd, 0, $s, 0); },
  'swe_lun_occult_when_loc' => function ($s) use ($jd) {
    return swe_lun_occult_when_loc($jd, 0, $s, 0, 8.55, 47.38, 400, 0); },
  'swe_lun_occult_when_glob' => function ($s) use ($jd) { return swe_lun_occult_when_glob($jd, 0, $s, 0, 0, 0); },
  'swe_rise_trans' => function ($s) use ($jd) {
    return swe_rise_trans($jd, 0, $s, 0, SE_CALC_RISE, 8.55, 47.38, 400, 1013.25, 15); },
  'swe_rise_trans_true_hor' => function ($s) use ($jd) {
    return swe_rise_trans_true_hor($jd, 0, $s, 0, SE_CALC_RISE, 8.55, 47.38, 400, 1013.25, 15, 0); },
];
foreach ($calls as $name => $f) {
  // a new string for every call: a cut by an earlier call must not hide an
  // overflow
  $a = $f(str_repeat('x', 5000));
  $b = $f(str_repeat('Spica', 30));
  $c = $f('Spica');
  // return code of the C function, and the name the library returns
  printf("%s: %d %d %d %s\n", $name, $a['rc'] ?? $a['retflag'], $b['rc'] ?? $b['retflag'],
    $c['rc'] ?? $c['retflag'], $c['star'] ?? '-');
}
// the strings of the caller are unchanged
$long = str_repeat('x', 5000);
$spicas = str_repeat('Spica', 30);
foreach ($calls as $f) {
  $f($long);
  $f($spicas);
}
var_dump($long === str_repeat('x', 5000), $spicas === str_repeat('Spica', 30));
?>
--EXPECT--
swe_fixstar: -1 0 0 Spica,alVir
swe_fixstar2: -1 0 0 Spica,alVir
swe_fixstar_ut: -1 2 2 Spica,alVir
swe_fixstar2_ut: -1 2 2 Spica,alVir
swe_fixstar_mag: -1 -1 0 Spica,alVir
swe_fixstar2_mag: -1 -1 0 Spica,alVir
swe_gauquelin_sector: -1 0 0 Spica,alVir
swe_lun_occult_where: -1 0 0 Spica,alVir
swe_lun_occult_when_loc: -1 32644 32644 Spica,alVir
swe_lun_occult_when_glob: -1 6 6 Spica,alVir
swe_rise_trans: -1 0 0 Spica,alVir
swe_rise_trans_true_hor: -1 0 0 Spica,alVir
bool(true)
bool(true)
