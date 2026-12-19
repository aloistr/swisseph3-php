--TEST--
setest reference values: crossings of the Sun, the Moon and the planets
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
// $res of a crossing function; at the time found the body is at the
// longitude searched
$check_cross = function ($res, $calc, $ipl, $c, $t) {
  $t->close('jx', $res['jx'], $c['jx']);
  $t->equal('serr', $res['serr'], $c['serr']);
  $xx = $calc($res['jx'], $ipl, $c['iephe']);
  $t->equal('rc', $xx['rc'], $c['rc']);
  $t->close('longitude at jx', swe_difdeg2n($xx[0], $c['xcross']), 0.0, 1e-6);
};
run_cases('SOLCROSS', function ($c, $t) use ($check_cross) {
  $check_cross(swe_solcross($c['xcross'], $c['jd'], $c['iephe']), 'swe_calc', SE_SUN, $c, $t);
}, ['jd', 'xcross']);
run_cases('SOLCROSS_UT', function ($c, $t) use ($check_cross) {
  $check_cross(swe_solcross_ut($c['xcross'], $c['jd'], $c['iephe']), 'swe_calc_ut', SE_SUN, $c, $t);
}, ['jd', 'xcross']);
run_cases('MOONCROSS', function ($c, $t) use ($check_cross) {
  $check_cross(swe_mooncross($c['xcross'], $c['jd'], $c['iephe']), 'swe_calc', SE_MOON, $c, $t);
}, ['jd', 'xcross']);
run_cases('MOONCROSS_UT', function ($c, $t) use ($check_cross) {
  $check_cross(swe_mooncross_ut($c['xcross'], $c['jd'], $c['iephe']), 'swe_calc_ut', SE_MOON, $c, $t);
}, ['jd', 'xcross']);
// at the time found the latitude of the Moon is 0
$check_node = function ($res, $calc, $c, $t) {
  $t->close('jx xlon xlat', [$res['jx'], $res['xlon'], $res['xlat']], [$c['jx'], $c['xlon'], $c['xlat']]);
  $t->equal('serr', $res['serr'], $c['serr']);
  $xx = $calc($res['jx'], SE_MOON, $c['iephe']);
  $t->equal('rc', $xx['rc'], $c['rc']);
  $t->close('latitude at jx', $xx[1], 0.0, 1e-6);
};
run_cases('MOONCROSS_NODE', function ($c, $t) use ($check_node) {
  $check_node(swe_mooncross_node($c['jd'], $c['iephe']), 'swe_calc', $c, $t);
}, ['jd']);
run_cases('MOONCROSS_NODE_UT', function ($c, $t) use ($check_node) {
  $check_node(swe_mooncross_node_ut($c['jd'], $c['iephe']), 'swe_calc_ut', $c, $t);
}, ['jd']);
run_cases('HELIO_CROSS', function ($c, $t) {
  $res = swe_helio_cross($c['ipl'], $c['xcross'], $c['jd'], $c['iephe'], $c['dir']);
  $t->close('jx', $res['jx'], $c['jx']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['ipl', 'dir']);
run_cases('HELIO_CROSS_UT', function ($c, $t) {
  $res = swe_helio_cross_ut($c['ipl'], $c['xcross'], $c['jd'], $c['iephe'], $c['dir']);
  $t->close('jx', $res['jx'], $c['jx']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['ipl', 'dir']);
?>
--EXPECT--
SOLCROSS: 2 ok
SOLCROSS_UT: 2 ok
MOONCROSS: 2 ok
MOONCROSS_UT: 2 ok
MOONCROSS_NODE: 1 ok
MOONCROSS_NODE_UT: 1 ok
HELIO_CROSS: 3 ok
HELIO_CROSS_UT: 3 ok
