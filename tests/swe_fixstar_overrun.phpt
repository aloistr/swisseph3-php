--TEST--
Test str length.
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
include 'utility/Format.php';
// The library reads a star name of digits with atoi(); for 40 digits the
// overflow differs between platforms (glibc -1: search by name, "could not
// find star name"; Windows 2147483647: "sequential fixed star number
// 2147483647 is not available"). The test is about the length of the name,
// so it shows only that there is an error text.
function result($r)
{
  if ($r['rc'] < 0 && $r['serr'] !== '')
    $r['serr'] = 'error';
  return Format::round($r);
}
swe_set_ephe_path(__DIR__);

# Long strings will be truncated.
$strOver40 = '12345678901234567890123456789012345678901';

echo "swe_fixstar\n";
var_dump(result(swe_fixstar($strOver40, 2452275.5, SEFLG_SWIEPH)));

echo "swe_fixstar2\n";
var_dump(result(swe_fixstar2($strOver40, 2452275.5, SEFLG_SWIEPH)));

echo "swe_fixstar_ut\n";
var_dump(result(swe_fixstar_ut($strOver40, 2452275.5, SEFLG_SWIEPH | SEFLG_EQUATORIAL)));

echo "swe_fixstar2_ut\n";
var_dump(result(swe_fixstar2_ut($strOver40, 2452275.5, SEFLG_SWIEPH | SEFLG_EQUATORIAL)));

echo "swe_fixstar2_mag\n";
var_dump(result(swe_fixstar2_mag($strOver40)));
?>
--EXPECT--
swe_fixstar
array(9) {
  [0]=>
  float(0)
  [1]=>
  float(0)
  [2]=>
  float(0)
  [3]=>
  float(0)
  [4]=>
  float(0)
  [5]=>
  float(0)
  ["star"]=>
  string(40) "1234567890123456789012345678901234567890"
  ["serr"]=>
  string(5) "error"
  ["rc"]=>
  int(-1)
}
swe_fixstar2
array(9) {
  [0]=>
  float(0)
  [1]=>
  float(0)
  [2]=>
  float(0)
  [3]=>
  float(0)
  [4]=>
  float(0)
  [5]=>
  float(0)
  ["star"]=>
  string(40) "1234567890123456789012345678901234567890"
  ["serr"]=>
  string(5) "error"
  ["rc"]=>
  int(-1)
}
swe_fixstar_ut
array(9) {
  [0]=>
  float(0)
  [1]=>
  float(0)
  [2]=>
  float(0)
  [3]=>
  float(0)
  [4]=>
  float(0)
  [5]=>
  float(0)
  ["star"]=>
  string(40) "1234567890123456789012345678901234567890"
  ["serr"]=>
  string(5) "error"
  ["rc"]=>
  int(-1)
}
swe_fixstar2_ut
array(9) {
  [0]=>
  float(0)
  [1]=>
  float(0)
  [2]=>
  float(0)
  [3]=>
  float(0)
  [4]=>
  float(0)
  [5]=>
  float(0)
  ["star"]=>
  string(40) "1234567890123456789012345678901234567890"
  ["serr"]=>
  string(5) "error"
  ["rc"]=>
  int(-1)
}
swe_fixstar2_mag
array(3) {
  ["star"]=>
  string(40) "1234567890123456789012345678901234567890"
  ["serr"]=>
  string(5) "error"
  ["rc"]=>
  int(-1)
}
