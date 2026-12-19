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
var_dump(swe_version());
?>
--EXPECT--
string(7) "3.02.00"
