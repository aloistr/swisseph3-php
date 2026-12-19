--TEST--
setest reference values: swe_calc, swe_calc_ut, topocentric, swe_calc_pctr, sidereal, user Delta T
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
$check = function ($res, $case, $t) {
  $t->close('xx', array_slice($res, 0, 6), $case['xx']);
  $t->equal('rc', $res['rc'], $case['rc']);
  $t->equal('serr', $res['serr'], $case['serr']);
};
run_cases('CALC', function ($c, $t) use ($check) {
  $check(swe_calc($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe']), $c, $t);
}, ['jd', 'ipl', 'iflag']);
run_cases('CALC_UT', function ($c, $t) use ($check) {
  $check(swe_calc_ut($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe']), $c, $t);
}, ['jd', 'ipl', 'iflag']);
run_cases('CALC_TOPO', function ($c, $t) use ($check) {
  swe_set_topo($c['geolon'], $c['geolat'], $c['altitude']);
  $check(swe_calc($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe']), $c, $t);
}, ['jd', 'ipl', 'iflag']);
run_cases('CALC_PCTR', function ($c, $t) use ($check) {
  $check(swe_calc_pctr($c['jd'], $c['ipl'], $c['iplctr'], $c['iflag'] | $c['iephe']), $c, $t);
}, ['jd', 'ipl', 'iplctr']);
run_cases('CALC_SIDEREAL', function ($c, $t) use ($check) {
  swe_set_sid_mode($c['sid_mode'], $c['t0'], $c['ayan_t0']);
  $check(swe_calc($c['jd'], $c['ipl'], $c['iflag']), $c, $t);
}, ['jd', 'ipl', 'sid_mode']);
// user-defined Delta T: calc_ut(jd) = calc(jd + Delta T)
run_cases('DELTA_T_USERDEF', function ($c, $t) {
  swe_set_delta_t_userdef($c['dt_user']);
  $t->close('deltat', swe_deltat($c['jd']), $c['dt_user']);
  $res = swe_calc_ut($c['jd'], $c['ipl'], SEFLG_SPEED);
  $t->close('xx', array_slice($res, 0, 6), $c['xx']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $et = swe_calc($c['jd'] + $c['dt_user'], $c['ipl'], SEFLG_SPEED);
  $t->close('xx = calc(jd + dt)', array_slice($res, 0, 6), array_slice($et, 0, 6));
}, ['jd', 'dt_user']);
?>
--EXPECT--
CALC: 4 ok
CALC_UT: 2 ok
CALC_TOPO: 3 ok
CALC_PCTR: 1 ok
CALC_SIDEREAL: 3 ok
DELTA_T_USERDEF: 2 ok
