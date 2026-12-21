--TEST--
Basic test
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--ENV--
SE_EPHE_PATH=
--FILE--
<?php
include 'utility/Format.php';
swe_set_ephe_path(__DIR__);
swe_calc(2452275.5, 0, SEFLG_SWIEPH);
var_dump(Format::round(swe_get_current_file_data(0)));
?>
--EXPECT--
array(4) {
  ["path"]=>
  string(11) "sepl_18.se3"
  ["tfstart"]=>
  float(2378496.5)
  ["tfend"]=>
  float(2597651.359146)
  ["denum"]=>
  int(441)
}
