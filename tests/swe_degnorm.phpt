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
var_dump(swe_degnorm(0));
var_dump(swe_degnorm(360));
var_dump(swe_degnorm(-1));
?>
--EXPECT--
float(0)
float(0)
float(359)
