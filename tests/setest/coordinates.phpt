--TEST--
setest reference values: phenomena, azimuth and altitude, refraction, coordinate transformation
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
require __DIR__ . '/helpers.php';
run_cases('PHENO', function ($c, $t) {
  $res = swe_pheno($c['jd'], $c['ipl'], $c['iephe'] | $c['iflag']);
  $t->close('attr', $res['attr'], $c['xpheno']);
  $t->equal('serr', $res['serr'] ?? '', $c['serr']);  // serr only on error
}, ['jd', 'ipl']);
run_cases('PHENO_UT', function ($c, $t) {
  $res = swe_pheno_ut($c['jd'], $c['ipl'], $c['iephe'] | $c['iflag']);
  $t->close('attr', $res['attr'], $c['xpheno']);
  $t->equal('serr', $res['serr'] ?? '', $c['serr']);  // serr only on error
}, ['jd', 'ipl']);
// azimuth and altitude, and back from azimuth and true altitude
$azalt = function ($c, $t, $flag, $back, $k0, $k1) {
  $xaz = swe_azalt($c['jd'], $flag, $c['geolon'], $c['geolat'], $c['geoalt'], $c['atpress'], $c['attemp'], $c[$k0], $c[$k1]);
  $t->close('xaz', $xaz, $c['xaz']);
  $x = swe_azalt_rev($c['jd'], $back, $c['geolon'], $c['geolat'], $c['geoalt'], $xaz[0], $xaz[1]);
  $t->close('back lon', swe_difdeg2n($x[0], $c[$k0]), 0.0, 1e-7);
  $t->close('back lat', $x[1], $c[$k1], 1e-7);
};
run_cases('AZALT_ECL', function ($c, $t) use ($azalt) {
  $azalt($c, $t, SE_ECL2HOR, SE_HOR2ECL, 'lon', 'lat');
}, ['jd', 'lon', 'lat']);
run_cases('AZALT_EQU', function ($c, $t) use ($azalt) {
  $azalt($c, $t, SE_EQU2HOR, SE_HOR2EQU, 'ra', 'decl');
}, ['jd', 'ra', 'decl']);
run_cases('REFRAC', function ($c, $t) {
  $t->close('alt', swe_refrac($c['inalt'], $c['atpress'], $c['attemp'], $c['calc_flag']), $c['alt']);
}, ['inalt', 'calc_flag']);
run_cases('REFRAC_EXTENDED', function ($c, $t) {
  $res = swe_refrac_extended($c['inalt'], $c['geoalt'], $c['atpress'], $c['attemp'], $c['lapse_rate'], $c['calc_flag']);
  // the altitude is the return value of swe_refrac_extended()
  $t->close('alt', $res['retflag'], $c['alt']);
  $t->close('dret', $res, $c['xrefr']);
}, ['inalt', 'calc_flag']);
// to the other system with eps, and back with -eps
run_cases('COTRANS', function ($c, $t) {
  $xpn = swe_cotrans($c['lon'], $c['lat'], $c['dist'], $c['eps']);
  $t->close('xpn', $xpn, $c['xpn']);
  $back = swe_cotrans($xpn[0], $xpn[1], $xpn[2], -$c['eps']);
  $t->close('back lon', swe_difdeg2n($back[0], $c['lon']), 0.0, 1e-10);
  $t->close('back', [$back[1], $back[2]], [$c['lat'], $c['dist']]);
}, ['lon', 'lat', 'eps']);
run_cases('COTRANS_SP', function ($c, $t) {
  $xpn = swe_cotrans_sp($c['lon'], $c['lat'], $c['dist'], $c['lonspeed'], $c['latspeed'], $c['distspeed'], $c['eps']);
  $t->close('xpn', $xpn, $c['xpn']);
  $back = swe_cotrans_sp($xpn[0], $xpn[1], $xpn[2], $xpn[3], $xpn[4], $xpn[5], -$c['eps']);
  $t->close('back lon', swe_difdeg2n($back[0], $c['lon']), 0.0, 1e-10);
  $t->close('back', array_slice($back, 1, 5), [$c['lat'], $c['dist'], $c['lonspeed'], $c['latspeed'], $c['distspeed']]);
}, ['lon', 'lat', 'eps']);
?>
--EXPECT--
PHENO: 3 ok
PHENO_UT: 3 ok
AZALT_ECL: 2 ok
AZALT_EQU: 2 ok
REFRAC: 2 ok
REFRAC_EXTENDED: 2 ok
COTRANS: 2 ok
COTRANS_SP: 2 ok
