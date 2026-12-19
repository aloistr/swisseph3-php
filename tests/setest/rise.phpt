--TEST--
setest reference values: rising, setting, transits, lapse rate, heliacal events, limiting magnitude
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
// star name, or null for a planet (ipl != -1)
function star_or_null($c)
{
  return $c['ipl'] == -1 ? $c['star'] : null;
}

run_cases('RISE_TRANS', function ($c, $t) {
  $res = swe_rise_trans($c['jd'], $c['ipl'], star_or_null($c), $c['iephe'], $c['ifltype'] | $c['method'],
    $c['geolon'], $c['geolat'], $c['altitude'], $c['atpress'], $c['attemp']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('tret', $res['tret'][0], $c['tret']);
}, ['jd', 'ipl', 'ifltype']);
run_cases('RISE_TRANS_TRUE_HOR', function ($c, $t) {
  $res = swe_rise_trans_true_hor($c['jd'], $c['ipl'], star_or_null($c), $c['iephe'], $c['ifltype'] | $c['method'],
    $c['geolon'], $c['geolat'], $c['altitude'], $c['atpress'], $c['attemp'], $c['horhgt']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('tret', $res['tret'][0], $c['tret']);
}, ['jd', 'ipl', 'ifltype']);
// sunrise with horhgt -100, the horizon at the dip (swecl.c:4618-4622):
// the lapse rate changes the dip of the horizon (setest 16.2)
run_cases('LAPSE_RATE', function ($c, $t) {
  swe_set_lapse_rate($c['lapse_rate']);
  $res = swe_rise_trans_true_hor($c['jd'], SE_SUN, '', SEFLG_SWIEPH, SE_CALC_RISE,
    $c['geolon'], $c['geolat'], $c['geoalt'], 1013.25, 15, -100);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('tret', $res['tret'][0], $c['tret']);
}, ['lapse_rate', 'geolat']);
// geographic position, atmosphere and observer as the C functions take them
function helargs($c)
{
  return [$c['jd'], $c['geolon'], $c['geolat'], $c['altitude'],
    $c['atpress'], $c['attemp'], $c['athumid'], $c['atktot'],
    $c['obsage'], $c['obsSN'], 0, 0, 0, 0];
}

run_cases('HELIACAL_UT', function ($c, $t) {
  $res = swe_heliacal_ut(...array_merge(helargs($c), [$c['object'], $c['evtype'], $c['helflag']]));
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('dret', $res, $c['xxtret']);
}, ['object', 'evtype']);
run_cases('HELIACAL_PHENO_UT', function ($c, $t) {
  $res = swe_heliacal_pheno_ut(...array_merge(helargs($c), [$c['object'], $c['evtype'], $c['helflag']]));
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('darr', $res, $c['xxtret']);
}, ['object', 'evtype']);
run_cases('VIS_LIMIT_MAG', function ($c, $t) {
  $res = swe_vis_limit_mag(...array_merge(helargs($c), [$c['object'], $c['helflag']]));
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('dret', $res, $c['xxtret']);
}, ['object']);
?>
--EXPECT--
RISE_TRANS: 3 ok
RISE_TRANS_TRUE_HOR: 3 ok
LAPSE_RATE: 2 ok
HELIACAL_UT: 1 ok
HELIACAL_PHENO_UT: 1 ok
VIS_LIMIT_MAG: 1 ok
