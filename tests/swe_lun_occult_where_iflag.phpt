--TEST--
swe_lun_occult_where(): the flags reach the library (SEFLG_JPLEPH without JPL file: error)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// Until 19 Dec 2026 $iflag was read as a double into a long variable: the
// library got the bit pattern of a double, 0 for small flags, and every
// flag was ignored.
swe_set_ephe_path(__DIR__);
$t = swe_lun_occult_when_glob(2454466.5, SE_VENUS, '', 0, 0, 0)['tret'][0];
$r = swe_lun_occult_where($t, SE_VENUS, '', SEFLG_SWIEPH);
var_dump($r['retflag'], round($r['geopos'][0], 4), round($r['geopos'][1], 4));
$r = swe_lun_occult_where($t, SE_VENUS, '', SEFLG_JPLEPH);
var_dump($r['retflag'], strpos($r['serr'], 'de441.eph') !== false);
?>
--EXPECT--
int(5)
float(-132.4483)
float(-3.2243)
int(-1)
bool(true)
