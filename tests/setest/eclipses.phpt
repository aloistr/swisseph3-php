--TEST--
setest reference values: solar and lunar eclipses, occultations
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
// star name of an occultation, '' for a planet (ipl != -1)
function star_of($c)
{
  return $c['ipl'] == -1 ? $c['star'] : '';
}

// setest stores only the elements the C function documents; close()
// compares the elements of the expected array
run_cases('SOL_ECLIPSE_WHEN_GLOB', function ($c, $t) {
  $res = swe_sol_eclipse_when_glob($c['jd'], $c['iephe'], $c['ifltype'], $c['backward']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('tret', $res['tret'], $c['xxtret']);
}, ['jd', 'ifltype']);
run_cases('SOL_ECLIPSE_WHERE', function ($c, $t) {
  $res = swe_sol_eclipse_where($c['jd'], $c['iephe']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('geopos', $res['geopos'], $c['xxgeopos']);
  $t->close('attr', $res['attr'], $c['xxattr']);
}, ['jd']);
run_cases('SOL_ECLIPSE_WHEN_LOC', function ($c, $t) {
  $res = swe_sol_eclipse_when_loc($c['jd'], $c['iephe'], $c['geolon'], $c['geolat'], $c['altitude'], $c['backward']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('tret', $res['tret'], $c['xxtret']);
  $t->close('attr', $res['attr'], $c['xxattr'], ATTR_AT_MAX_TOL);
}, ['jd', 'backward']);
run_cases('SOL_ECLIPSE_HOW', function ($c, $t) {
  $res = swe_sol_eclipse_how($c['jd'], $c['iephe'], $c['geolon'], $c['geolat'], $c['altitude']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('attr', $res['attr'], $c['xxattr']);
}, ['jd']);
run_cases('LUN_OCCULT_WHEN_GLOB', function ($c, $t) {
  $res = swe_lun_occult_when_glob($c['jd'], $c['ipl'], star_of($c), $c['iephe'], $c['ifltype'], $c['backward']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('tret', $res['tret'], $c['xxtret']);
}, ['jd', 'ipl', 'backward']);
run_cases('LUN_OCCULT_WHERE', function ($c, $t) {
  $res = swe_lun_occult_where($c['jd'], $c['ipl'], star_of($c), $c['iephe']);
  $t->close('geopos', $res['geopos'], $c['xxgeopos']);
  $t->close('attr', $res['attr'], $c['xxattr']);
}, ['jd', 'ipl']);
run_cases('LUN_OCCULT_WHEN_LOC', function ($c, $t) {
  $res = swe_lun_occult_when_loc($c['jd'], $c['ipl'], star_of($c), $c['iephe'], $c['geolon'], $c['geolat'], $c['altitude'], $c['backward']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('tret', $res['tret'], $c['xxtret']);
  // attr[10] (saros member number) is not set for occultations; setest's
  // value is left over from an earlier call (pyswisseph3)
  $t->close('attr', $res['attr'], array_slice($c['xxattr'], 0, 10), ATTR_AT_MAX_TOL);
}, ['jd', 'ipl', 'backward']);
run_cases('LUN_ECLIPSE_WHEN', function ($c, $t) {
  $res = swe_lun_eclipse_when($c['jd'], $c['iephe'], $c['ifltype'], $c['backward']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  // the manual (8.10) documents tret[0] .. tret[7]; the extension returns
  // these 8, t.exp stores 10 (tret[8], tret[9] are 0)
  $t->close('tret', $res['tret'], array_slice($c['xxtret'], 0, 8));
}, ['jd', 'ifltype']);
run_cases('LUN_ECLIPSE_WHEN_LOC', function ($c, $t) {
  $res = swe_lun_eclipse_when_loc($c['jd'], $c['iephe'], $c['geolon'], $c['geolat'], $c['altitude'], $c['backward']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('tret', $res['tret'], $c['xxtret']);
  $t->close('attr', $res['attr'], $c['xxattr'], ATTR_AT_MAX_TOL);
}, ['jd', 'backward']);
run_cases('LUN_ECLIPSE_HOW', function ($c, $t) {
  $res = swe_lun_eclipse_how($c['jd'], $c['iephe'], $c['geolon'], $c['geolat'], $c['altitude']);
  $t->equal('retflag', $res['retflag'], $c['rc']);
  $t->close('attr', $res['attr'], $c['xxattr']);
}, ['jd']);
?>
--EXPECT--
SOL_ECLIPSE_WHEN_GLOB: 3 ok
SOL_ECLIPSE_WHERE: 1 ok
SOL_ECLIPSE_WHEN_LOC: 2 ok
SOL_ECLIPSE_HOW: 1 ok
LUN_OCCULT_WHEN_GLOB: 3 ok
LUN_OCCULT_WHERE: 1 ok
LUN_OCCULT_WHEN_LOC: 3 ok
LUN_ECLIPSE_WHEN: 3 ok
LUN_ECLIPSE_WHEN_LOC: 2 ok
LUN_ECLIPSE_HOW: 1 ok
