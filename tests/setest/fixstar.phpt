--TEST--
setest reference values: fixed stars and their magnitudes
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
run_cases('FIXSTAR', function ($c, $t) {
  $res = swe_fixstar($c['star'], $c['jd'], $c['iflag']);
  $t->close('xx', array_slice($res, 0, 6), $c['xx']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->equal('serr', $res['serr'], $c['serr']);
}, ['star', 'jd']);
run_cases('FIXSTAR2', function ($c, $t) {
  $res = swe_fixstar2($c['star'], $c['jd'], $c['iflag']);
  $t->equal('rc', $res['rc'], $c['rc']);
  if ($c['rc'] < 0) {
    $t->equal('serr', $res['serr'], $c['serr']);
    return;
  }
  $t->close('xx', array_slice($res, 0, 6), $c['xx']);
}, ['star', 'jd']);
run_cases('FIXSTAR_MAG', function ($c, $t) {
  $res = swe_fixstar_mag($c['star']);
  $t->equal('rc', $res['rc'], $c['rc']);
  $t->close('mag', $res['mag'], $c['mag']);
}, ['star']);
// swe_fixstar2_mag() and swe_fixstar_mag() give the same result
run_cases('FIXSTAR2_MAG', function ($c, $t) {
  $res = swe_fixstar2_mag($c['star']);
  $res1 = swe_fixstar_mag($c['star']);
  $t->equal('rc', $res['rc'], $c['rc']);
  if ($c['rc'] < 0) {
    $t->equal('serr', $res['serr'], $c['serr']);
    $t->equal('rc of swe_fixstar_mag', $res1['rc'] < 0, true);
    return;
  }
  $t->close('mag', $res['mag'], $c['mag']);
  $t->equal('star', $res['star'], $c['sname']);
  $t->close('mag of swe_fixstar_mag', $res1['mag'], $c['mag']);
}, ['star']);
?>
--EXPECT--
FIXSTAR: 1 ok
FIXSTAR2: 1 ok
FIXSTAR_MAG: 1 ok
FIXSTAR2_MAG: 2 ok
