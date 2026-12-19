--TEST--
setest reference values: houses, house positions, house names, polar latitudes
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
// true obliquity as setest computes it (swe_calc with jd_ut)
function eps_of($jd_ut)
{
  return swe_calc($jd_ut, SE_ECL_NUT, 0)[0];
}

$check = function ($res, $c, $t) {
  // C numbering: cusps[0] is 0, cusps[1] to cusps[12]
  $t->equal('number of cusps', count($res['cusps']), 13);
  $t->close('cusps', $res['cusps'], $c['cusps']);
  $t->close('ascmc', $res['ascmc'], $c['ascmc']);
  if (isset($c['cusp_speed']))
    $t->close('cusp_speed', $res['cusp_speed'], $c['cusp_speed']);
  if (isset($c['ascmc_speed']))
    $t->close('ascmc_speed', $res['ascmc_speed'], $c['ascmc_speed']);
  $t->equal('rc', $res['rc'], $c['rc']);
  // only the _ex2 functions return the error text
  if (array_key_exists('serr', $res)) {
    if ($c['rc'] < 0)
      $t->equal('serr given', $res['serr'] !== '', true);
    else
      $t->equal('serr', $res['serr'], $c['serr'] ?? '');
  }
};
run_cases('HOUSES', function ($c, $t) use ($check) {
  $check(swe_houses($c['jd_ut'], $c['geolat'], $c['geolon'], chr($c['ihsy'])), $c, $t);
}, ['jd_ut', 'geolat', 'ihsy']);
run_cases('HOUSES_EX', function ($c, $t) use ($check) {
  $check(swe_houses_ex($c['jd_ut'], $c['iflag'], $c['geolat'], $c['geolon'], chr($c['ihsy'])), $c, $t);
}, ['jd_ut', 'geolat', 'ihsy', 'iflag']);
run_cases('HOUSES_EX_SIDEREAL', function ($c, $t) use ($check) {
  swe_set_sid_mode($c['isid'], 0, 0);
  $check(swe_houses_ex($c['jd_ut'], $c['iflag'], $c['geolat'], $c['geolon'], chr($c['ihsy'])), $c, $t);
}, ['jd_ut', 'geolat', 'ihsy', 'isid']);
run_cases('HOUSES_EX2', function ($c, $t) use ($check) {
  $check(swe_houses_ex2($c['jd_ut'], $c['iflag'], $c['geolat'], $c['geolon'], chr($c['ihsy'])), $c, $t);
}, ['jd_ut', 'geolat', 'ihsy', 'iflag']);
run_cases('HOUSES_ARMC', function ($c, $t) use ($check) {
  $eps = eps_of($c['jd'] + $c['ut'] / 24);
  $check(swe_houses_armc($c['armc'], $c['geolat'], $eps, chr($c['ihsy'])), $c, $t);
}, ['armc', 'geolat', 'ihsy']);
run_cases('HOUSES_ARMC_EX2', function ($c, $t) use ($check) {
  $eps = eps_of($c['jd'] + $c['ut'] / 24);
  $check(swe_houses_armc_ex2($c['armc'], $c['geolat'], $eps, chr($c['ihsy'])), $c, $t);
}, ['armc', 'geolat', 'ihsy']);
// within the polar circle: Porphyry cusps with the reason in serr
run_cases('HOUSES_POLAR', function ($c, $t) use ($check) {
  $check(swe_houses_armc_ex2($c['armc'], $c['geolat'], 23.4392911, chr($c['ihsy'])), $c, $t);
}, ['armc', 'geolat', 'ihsy']);
run_cases('HOUSE_POS', function ($c, $t) {
  $jd_ut = $c['jd'] + $c['ut'] / 24;
  $sun = swe_calc($jd_ut, SE_SUN, 0);
  $t->close('Sun', $sun[0], $c['xx'][0]);
  $hp = swe_house_pos($c['armc'], $c['geolat'], eps_of($jd_ut), chr($c['ihsy']), $sun[0], $sun[1]);
  $t->close('hp', $hp, $c['hp']);
}, ['armc', 'geolat', 'ihsy']);
run_cases('HOUSE_NAME', function ($c, $t) {
  $t->equal('name', swe_house_name(chr($c['ihsy'])), $c['sp']);
}, ['ihsy']);
?>
--EXPECT--
HOUSES: 4 ok
HOUSES_EX: 4 ok
HOUSES_EX_SIDEREAL: 4 ok
HOUSES_EX2: 4 ok
HOUSES_ARMC: 4 ok
HOUSES_ARMC_EX2: 4 ok
HOUSES_POLAR: 4 ok
HOUSE_POS: 4 ok
HOUSE_NAME: 4 ok
