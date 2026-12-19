--TEST--
swe_set_lapse_rate(): the lapse rate changes the dip of the horizon (sunrise with horhgt -100, the horizon at the dip)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
swe_set_ephe_path(__DIR__);
function sunrise()
{
  $r = swe_rise_trans_true_hor(2461370.5, SE_SUN, '', SEFLG_SWIEPH, SE_CALC_RISE, 8.55, 65.0, 3000.0, 1013.25, 15, -100);
  return $r['tret'][0];
}
$default = sunrise();
var_dump(swe_set_lapse_rate(0.01));
$t = sunrise();
// later than with the default 0.0065 (setest 16.2: 2461370.840183338)
var_dump($t > $default, round($t, 8));
swe_set_lapse_rate(0.0065);
var_dump(sunrise() === $default);
?>
--EXPECT--
NULL
bool(true)
float(2461370.84018334)
bool(true)
