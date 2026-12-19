--TEST--
swe_rise_trans(), swe_rise_trans_true_hor(): star name null (?string $starname) for a planet, as ''
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// The stub declares ?string $starname = null; until 19 Dec 2026 the
// extension parsed it as string, and null gave "Deprecated: Passing null
// to parameter #3" (PHP 8.1 and later).
error_reporting(E_ALL);
swe_set_ephe_path(__DIR__);
$geo = [8.55, 47.38, 400, 1013.25, 15];
$a = swe_rise_trans(2451545.0, SE_SUN, null, 0, SE_CALC_RISE, ...$geo);
$b = swe_rise_trans(2451545.0, SE_SUN, '', 0, SE_CALC_RISE, ...$geo);
var_dump($a === $b, $a['rc'], isset($a['star']));
$a = swe_rise_trans_true_hor(2451545.0, SE_SUN, null, 0, SE_CALC_SET, ...array_merge($geo, [0.5]));
$b = swe_rise_trans_true_hor(2451545.0, SE_SUN, '', 0, SE_CALC_SET, ...array_merge($geo, [0.5]));
var_dump($a === $b, $a['rc'], isset($a['star']));
$ctx = new Swisseph3\Context(__DIR__);
var_dump($ctx->rise_trans(2451545.0, SE_SUN, null, 0, SE_CALC_RISE, ...$geo)['rc']);
?>
--EXPECT--
bool(true)
int(0)
bool(false)
bool(true)
int(0)
bool(false)
int(0)
