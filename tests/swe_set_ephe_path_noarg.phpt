--TEST--
swe_set_ephe_path() without argument: the default path, as with null
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
var_dump(swe_set_ephe_path());
$x = swe_calc_ut(2451545.0, SE_SUN, 0);
var_dump($x['rc'], round($x[0], 7));
?>
--EXPECT--
NULL
int(2)
float(280.3689185)
