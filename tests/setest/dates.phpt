--TEST--
setest reference values: dates, Delta T, tidal acceleration, time equation, sidereal time, UTC
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
run_cases('JULDAY', function ($c, $t) {
  $t->close('jd', swe_julday($c['year'], $c['month'], $c['day'], $c['hour'], $c['gregflag']), $c['jd']);
}, ['year', 'month', 'day']);
run_cases('REVJUL', function ($c, $t) {
  $res = swe_revjul($c['jd'], $c['gregflag']);
  $t->equal('date', [$res['year'], $res['month'], $res['day']], [$c['year'], $c['month'], $c['day']]);
  $t->close('ut', $res['hour'], $c['ut']);
}, ['jd', 'gregflag']);
run_cases('DATE_CONVERSION', function ($c, $t) {
  $tjd = swe_date_conversion($c['year'], $c['month'], $c['day'], $c['hour'], chr($c['cal']));
  // null if the date is not valid
  $t->equal('valid', $tjd !== null, $c['rc'] == 0);
  if ($tjd !== null && $c['rc'] == 0)
    $t->close('tjd', $tjd, $c['tjd']);
}, ['year', 'month', 'day']);
run_cases('DAY_OF_WEEK', function ($c, $t) {
  $t->equal('dow', swe_day_of_week($c['jd']), $c['dow']);
}, ['jd']);
run_cases('DELTAT', function ($c, $t) {
  if ($c['iephe'] > 0) {
    $res = swe_deltat_ex($c['jd'], $c['iephe']);
    $t->close('deltat', $res['dt'], $c['deltat']);
    $t->equal('serr', $res['serr'], '');
  } else {
    $t->close('deltat', swe_deltat($c['jd']), $c['deltat']);
  }
}, ['jd', 'iephe']);
run_cases('DELTAT_EX', function ($c, $t) {
  $res = swe_deltat_ex($c['jd'], $c['iephe']);
  $t->close('deltat', $res['dt'], $c['deltat']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['jd']);
run_cases('TID_ACC', function ($c, $t) {
  swe_set_tid_acc($c['tidacc_in']);
  $t->close('tidacc', swe_get_tid_acc(), $c['tidacc']);
  $t->close('deltat', swe_deltat($c['jd']), $c['deltat']);
}, ['tidacc_in']);
run_cases('TIME_EQU', function ($c, $t) {
  $res = swe_time_equ($c['jd']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('E', $res['te'], $c['E']);
}, ['jd']);
run_cases('LMT_TO_LAT', function ($c, $t) {
  $res = swe_lmt_to_lat($c['tjd_lmt'], $c['geolon']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('tjd_lat', $res['tjd_lat'], $c['tjd_lat']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['tjd_lmt']);
run_cases('LAT_TO_LMT', function ($c, $t) {
  $res = swe_lat_to_lmt($c['tjd_lat'], $c['geolon']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('tjd_lmt', $res['tjd_lmt'], $c['tjd_lmt']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['tjd_lat']);
run_cases('SIDTIME', function ($c, $t) {
  $jd = $c['jd'];
  $t->close('sidt', swe_sidtime($jd), $c['sidt']);
  $nut = swe_calc($jd + swe_deltat($jd), SE_ECL_NUT, 0);
  $t->close('sidtime0 true', swe_sidtime0($jd, $nut[0], $nut[2]), $c['sidt']);
  $t->close('sidtime0 mean', swe_sidtime0($jd, $nut[0], 0), $c['sidt_mean']);
}, ['jd']);
run_cases('UTC_TO_JD', function ($c, $t) {
  $res = swe_utc_to_jd($c['year'], $c['month'], $c['day'], $c['hour'], $c['min'], $c['sec'], $c['gregflag']);
  $t->equal('rc', $res['rc'], $c['rc']);
  // the extension returns serr only if rc < 0
  $t->equal('serr', $res['serr'] ?? '', $c['serr']);
  if ($c['rc'] < 0)
    return;
  $t->close('dret', [$res[0], $res[1]], $c['dret']);
  if (!$c['roundtrip'])
    return;
  // back to UTC from ET and from UT1
  foreach (['jdet_to_utc' => swe_jdet_to_utc($res[0], $c['gregflag']), 'jdut1_to_utc' => swe_jdut1_to_utc($res[1], $c['gregflag'])] as $fn => $b) {
    $t->equal("$fn date", [$b['year'], $b['month'], $b['day'], $b['hour'], $b['min']], [$c['year'], $c['month'], $c['day'], $c['hour'], $c['min']]);
    $t->close("$fn sec", $b['sec'], $c['sec'], 1e-4);
  }
}, ['year', 'month', 'day']);
run_cases('UTC_TIME_ZONE', function ($c, $t) {
  $res = swe_utc_time_zone($c['year'], $c['month'], $c['day'], $c['hour'], $c['min'], $c['sec'], $c['tz']);
  $t->equal('date', [$res['year'], $res['month'], $res['day'], $res['hour'], $res['min']], [$c['ry'], $c['rm'], $c['rd'], $c['rh'], $c['rmi']]);
  $t->close('sec', $res['sec'], $c['rsec'], 1e-4);
  $back = swe_utc_time_zone($res['year'], $res['month'], $res['day'], $res['hour'], $res['min'], $res['sec'], -$c['tz']);
  $t->equal('back date', [$back['year'], $back['month'], $back['day'], $back['hour'], $back['min']], [$c['year'], $c['month'], $c['day'], $c['hour'], $c['min']]);
  $t->close('back sec', $back['sec'], $c['sec'], 1e-4);
}, ['year', 'month', 'day', 'tz']);
?>
--EXPECT--
JULDAY: 3 ok
REVJUL: 2 ok
DATE_CONVERSION: 3 ok
DAY_OF_WEEK: 2 ok
DELTAT: 3 ok
DELTAT_EX: 2 ok
TID_ACC: 2 ok
TIME_EQU: 1 ok
LMT_TO_LAT: 1 ok
LAT_TO_LMT: 1 ok
SIDTIME: 2 ok
UTC_TO_JD: 3 ok
UTC_TIME_ZONE: 2 ok
