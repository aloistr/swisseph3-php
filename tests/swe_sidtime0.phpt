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
var_dump(round(swe_sidtime0(2452275.5, 23.4, 121.34), 6));
?>
--EXPECT--
float(14.122425)
