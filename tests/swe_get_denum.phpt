--TEST--
swe_get_denum(): number of the JPL ephemeris from which the ephemeris of the Sun was derived
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// no files in the ephemeris path: the built-in data, derived from DE441
swe_set_ephe_path(__DIR__);
var_dump(swe_get_denum());
?>
--EXPECT--
int(441)
