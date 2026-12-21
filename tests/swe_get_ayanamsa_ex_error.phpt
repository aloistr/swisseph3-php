--TEST--
swe_get_ayanamsa_ex(), swe_get_ayanamsa_ex_ut(): rc -1 (ERR) on an error, also without SEFLG_NONUT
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
// True Citra needs the position of Spica; jd 2000000 (763 CE) is outside the
// built-in data (1200 CE - 2400 CE) and the ephemeris path has no file
// sepl_06.se3: an error. SE3 before 7f1851a returned -65 without SEFLG_NONUT.
swe_set_ephe_path(__DIR__);
swe_set_sid_mode(SE_SIDM_TRUE_CITRA, 0, 0);
foreach ([SEFLG_SWIEPH, SEFLG_SWIEPH | SEFLG_NONUT] as $iflag) {
    $r = swe_get_ayanamsa_ex(2000000, $iflag);
    $u = swe_get_ayanamsa_ex_ut(2000000, $iflag);
    var_dump($r['rc'], $u['rc'], $r['serr'] !== '', $u['serr'] !== '');
}
?>
--EXPECT--
int(-1)
int(-1)
bool(true)
bool(true)
int(-1)
int(-1)
bool(true)
bool(true)
