--TEST--
Documentation example: the six built-in asteroids (tools/build-docs.php shows FILE and EXPECT)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
swe_set_ephe_path(null);
$tjd_ut = swe_julday(2000, 1, 1, 11.0, SE_GREG_CAL);
foreach ([SE_CHIRON, SE_PHOLUS, SE_CERES, SE_PALLAS, SE_JUNO, SE_VESTA] as $ipl) {
  $r = swe_calc_ut($tjd_ut, $ipl, SEFLG_SPEED);
  if ($r['rc'] < 0)
    exit("swe_calc_ut: {$r['serr']}\n");
  printf("%-7s %10.6f %10.6f\n", swe_get_planet_name($ipl), $r[0], $r[3]);
}
?>
--EXPECT--
Chiron  251.612864   0.114334
Pholus  215.489391   0.048265
Ceres   184.443922   0.219866
Pallas  134.051500  -0.195118
Juno    277.980573   0.372364
Vesta   245.950327   0.520144
