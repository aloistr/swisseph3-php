--TEST--
setest reference values: angles, centiseconds, split degrees, strings
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
run_cases('DEGNORM', function ($c, $t) {
  $t->close('degnorm', swe_degnorm($c['x']), $c['dn']);
  $t->close('radnorm', swe_radnorm(deg2rad($c['x'])), $c['rn']);
}, ['x']);
run_cases('DIFDEG', function ($c, $t) {
  $p1 = $c['p1'];
  $p2 = $c['p2'];
  $t->close('difdegn', swe_difdegn($p1, $p2), $c['dn']);
  $t->close('difdeg2n', swe_difdeg2n($p1, $p2), $c['d2n']);
  $t->close('difrad2n', swe_difrad2n(deg2rad($p1), deg2rad($p2)), $c['r2n']);
  $t->close('deg_midp', swe_deg_midp($p1, $p2), $c['mid']);
  $t->close('rad_midp', swe_rad_midp(deg2rad($p1), deg2rad($p2)), $c['rmid']);
}, ['p1', 'p2']);
run_cases('CENTISEC', function ($c, $t) {
  $c1 = $c['c1'];
  $c2 = $c['c2'];
  $t->equal('csnorm', swe_csnorm($c1), $c['csn']);
  $t->equal('difcsn', swe_difcsn($c1, $c2), $c['difcsn']);
  $t->equal('difcs2n', swe_difcs2n($c1, $c2), $c['difcs2n']);
  $t->equal('csroundsec', swe_csroundsec($c1), $c['csr']);
  $t->equal('d2l', swe_d2l($c1 / 100.0 + 0.5), $c['d2l']);
}, ['c1', 'c2']);
run_cases('SPLIT_DEG', function ($c, $t) {
  $res = swe_split_deg($c['ddeg'], $c['roundflag']);
  $t->equal('deg min sec sgn', [$res['deg'], $res['min'], $res['sec'], $res['sgn']], [$c['ideg'], $c['imin'], $c['isec'], $c['isgn']]);
  $t->close('secfr', $res['secfr'], $c['dsecfr']);
}, ['ddeg', 'roundflag']);
run_cases('CS2STR', function ($c, $t) {
  $c1 = $c['c1'];
  $t->equal('cs2timestr', swe_cs2timestr($c1, ord(':'), 0), $c['stime']);
  $t->equal('cs2timestr suppressZero', swe_cs2timestr($c1, ord(':'), 1), $c['stime0']);
  $t->equal('cs2lonlatstr', swe_cs2lonlatstr($c1, 'N', 'S'), $c['slonlat']);
  // the string begins with spaces, which setest_values drops
  $t->equal('cs2degstr', trim(swe_cs2degstr($c1)), $c['sdeg']);
}, ['c1']);
?>
--EXPECT--
DEGNORM: 2 ok
DIFDEG: 2 ok
CENTISEC: 2 ok
SPLIT_DEG: 4 ok
CS2STR: 2 ok
