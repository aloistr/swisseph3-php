--TEST--
swe_get_library_path(): the file of the extension (swisseph3.so, on Windows php_swisseph3.dll)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
swe_set_ephe_path(null);
$p = swe_get_library_path();
// the library is compiled into the extension: its path is the extension's file
var_dump((bool) preg_match('/(^|[\/\\\\])(swisseph3\.so|php_swisseph3\.dll)$/', $p));
var_dump(is_file($p));
?>
--EXPECT--
bool(true)
bool(true)
