--TEST--
Values of result arrays that the library does not write are 0 (e.g. swe_sol_eclipse_where(), swe_sol_eclipse_how(), swe_heliacal_pheno_ut(), swe_rise_trans())
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// The functions return 20 values attr[], of which the library writes
// attr[0..10] (manual 8.4, 8.5), 30 values darr[], of which the library
// writes darr[0..27] (swehel.c), and 10 values tret[], of which the library
// writes tret[0] (manual 8.12). The others were memory of the stack
// (php-sweph), different from call to call. All result arrays of the
// extension are initialised to 0.
swe_set_ephe_path(__DIR__);
$jd = swe_sol_eclipse_when_glob(2451545.0, 0, 0, 0)['tret'][0];
$w = swe_sol_eclipse_where($jd, 0);
$h = swe_sol_eclipse_how($jd, 0, 8.55, 47.38, 400);
var_dump(count($w['attr']), array_slice($w['attr'], 11) === array_fill(0, 9, 0.0));
var_dump(count($h['attr']), array_slice($h['attr'], 11) === array_fill(0, 9, 0.0));
$p = swe_heliacal_pheno_ut(2461045.5, 8.55, 47.38, 400, 1013.25, 15, 40, 0, 36, 1, 0, 0, 0, 0,
  'Venus', SE_HELIACAL_RISING, 0);
var_dump($p['rc'], count($p) - 1, $p[28], $p[29]);
foreach ([swe_rise_trans(2451545.0, SE_SUN, '', 0, SE_CALC_RISE, 8.55, 47.38, 400, 1013.25, 15),
  swe_rise_trans_true_hor(2451545.0, SE_SUN, '', 0, SE_CALC_SET, 8.55, 47.38, 400, 1013.25, 15, 0.5)] as $r)
  var_dump($r['rc'], count($r['tret']), array_slice($r['tret'], 1) === array_fill(0, 9, 0.0));
?>
--EXPECT--
int(20)
bool(true)
int(20)
bool(true)
int(0)
int(30)
float(0)
float(0)
int(0)
int(10)
bool(true)
int(0)
int(10)
bool(true)
