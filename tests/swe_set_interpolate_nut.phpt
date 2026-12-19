--TEST--
swe_set_interpolate_nut(): nutation interpolated from three points in 1-day steps (error up to about 3 mas)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
swe_set_ephe_path(__DIR__);
$jd = 2451545.3;
// nutation in longitude, computed
$off = swe_calc_ut($jd + 0.37, SE_ECL_NUT, 0)[2];
// interpolated: the first call sets the data points, the second interpolates
var_dump(swe_set_interpolate_nut(true));
swe_calc_ut($jd, SE_ECL_NUT, 0);
$on = swe_calc_ut($jd + 0.37, SE_ECL_NUT, 0)[2];
var_dump($on !== $off, abs($on - $off) * 3600 < 0.003);
// switched off again: computed as before
swe_set_interpolate_nut(false);
var_dump(swe_calc_ut($jd + 0.37, SE_ECL_NUT, 0)[2] === $off);
?>
--EXPECT--
NULL
bool(true)
bool(true)
bool(true)
