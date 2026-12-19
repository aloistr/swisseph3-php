--TEST--
Basic test
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
swe_set_ephe_path(__DIR__);
var_dump(round(swe_get_ayanamsa_ut(2452275.499255786), 6));
?>
--EXPECT--
float(24.768238)
