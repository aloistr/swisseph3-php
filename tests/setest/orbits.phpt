--TEST--
setest reference values: nodes and apsides, orbital elements, orbit distances
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
$check = function ($res, $c, $t) {
  $keys = ['xnasc' => 'xxnasc', 'xndsc' => 'xxndsc', 'xnperi' => 'xxperi', 'xnaphe' => 'xxaphe'];
  foreach ($keys as $php => $texp) {
    // positions strictly, speeds (numerical differences) with NUM_SPEED_TOL
    $t->close($php, array_slice($res[$php], 0, 3), array_slice($c[$texp], 0, 3));
    $t->close("$php speed", array_slice($res[$php], 3, 3), array_slice($c[$texp], 3, 3), NUM_SPEED_TOL);
  }
  $t->equal('retflag', $res['retflag'], $c['rc']);
  // the extension returns serr only if the return flag is negative
  $t->equal('serr', $res['serr'] ?? '', $c['serr']);
};
run_cases('NOD_APS', function ($c, $t) use ($check) {
  $check(swe_nod_aps($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe'], $c['method']), $c, $t);
}, ['jd', 'ipl', 'method']);
run_cases('NOD_APS_UT', function ($c, $t) use ($check) {
  $check(swe_nod_aps_ut($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe'], $c['method']), $c, $t);
}, ['jd', 'ipl', 'method']);
run_cases('ORBITAL_ELEMENTS', function ($c, $t) {
  $res = swe_get_orbital_elements($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe']);
  $t->close('dret', $res, $c['xxdret']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['jd', 'ipl']);
run_cases('ORBIT_DISTANCES', function ($c, $t) {
  $res = swe_orbit_max_min_true_distance($c['jd'], $c['ipl'], $c['iflag'] | $c['iephe']);
  $t->close('dmax', $res['dmax'], $c['dmax']);
  $t->close('dmin', $res['dmin'], $c['dmin']);
  $t->close('dtrue', $res['dtrue'], $c['dtrue']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['jd', 'ipl']);
?>
--EXPECT--
NOD_APS: 3 ok
NOD_APS_UT: 2 ok
ORBITAL_ELEMENTS: 3 ok
ORBIT_DISTANCES: 3 ok
