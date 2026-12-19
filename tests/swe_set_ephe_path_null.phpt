--TEST--
Null test
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
var_dump(swe_set_ephe_path(null));
?>
--EXPECT--
NULL
