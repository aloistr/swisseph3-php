--TEST--
setest reference values: ayanamsa, ayanamsa names, planet names
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
run_cases('AYANAMSA', function ($c, $t) {
  swe_set_sid_mode($c['sid_mode'], $c['t0'], $c['ayan_t0']);
  $t->close('daya_ut', swe_get_ayanamsa_ut($c['jd']), $c['daya_ut']);
  $t->close('daya', swe_get_ayanamsa($c['jd']), $c['daya']);
}, ['sid_mode', 'jd']);
run_cases('AYANAMSA_EX', function ($c, $t) {
  swe_set_sid_mode($c['sid_mode'], $c['t0'], $c['ayan_t0']);
  $res = swe_get_ayanamsa_ex_ut($c['jd'], $c['iephe']);
  $t->equal('rc_ut', $res['rc'], $c['rc_aya_ex_ut']);
  $t->close('daya_ut', $res['daya'], $c['daya_ex_ut']);
  $t->equal('serr_ut', $res['serr'] ?? '', $c['serr_ex_ut']);  // serr only if rc < 0
  $res = swe_get_ayanamsa_ex($c['jd'], $c['iephe']);
  $t->equal('rc', $res['rc'], $c['rc_aya_ex']);
  $t->close('daya', $res['daya'], $c['daya_ex']);
  $t->equal('serr', $res['serr'] ?? '', $c['serr_ex']);
}, ['sid_mode', 'jd']);
run_cases('AYANAMSA_NAME', function ($c, $t) {
  $t->equal('name', swe_get_ayanamsa_name($c['sid_mode']), $c['name']);
}, ['sid_mode']);
run_cases('PLANET_NAME', function ($c, $t) {
  $t->equal('name', swe_get_planet_name($c['ipl']), $c['name']);
}, ['ipl']);
?>
--EXPECT--
AYANAMSA: 3 ok
AYANAMSA_EX: 3 ok
AYANAMSA_NAME: 3 ok
PLANET_NAME: 4 ok
