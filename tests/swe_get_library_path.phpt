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
swe_set_ephe_path(null);
var_dump(strrev(substr(strrev(swe_get_library_path()), 0, 21)));
?>
--EXPECT--
string(21) "/modules/swisseph3.so"
