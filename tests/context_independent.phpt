--TEST--
Swisseph3\Context: every context has its own settings, independent of the other contexts and of the functions
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
use Swisseph3\Context;
swe_set_ephe_path(__DIR__);
$jd = 2451545.0;
// default sidereal mode of the functions: Fagan/Bradley
$fagan = swe_get_ayanamsa_ut($jd);
$lahiri = new Context(__DIR__);
$lahiri->set_sid_mode(SE_SIDM_LAHIRI, 0, 0);
$raman = new Context(__DIR__);
$raman->set_sid_mode(SE_SIDM_RAMAN, 0, 0);
$a = $lahiri->get_ayanamsa_ut($jd);
$b = $raman->get_ayanamsa_ut($jd);
var_dump(round($a, 6), round($b, 6));
// the contexts did not change the functions
var_dump(swe_get_ayanamsa_ut($jd) === $fagan);
// the same results as the functions with the same setting
swe_set_sid_mode(SE_SIDM_LAHIRI, 0, 0);
var_dump(swe_get_ayanamsa_ut($jd) === $a);
swe_set_sid_mode(SE_SIDM_RAMAN, 0, 0);
var_dump(swe_get_ayanamsa_ut($jd) === $b);
// the functions do not change a context
swe_set_sid_mode(SE_SIDM_KRISHNAMURTI, 0, 0);
var_dump($lahiri->get_ayanamsa_ut($jd) === $a);
// a new context has the default settings
$new = new Context(__DIR__);
var_dump($new->get_ayanamsa_ut($jd) === $fagan);
// every context has its own observer position (topocentric Moon)
$zurich = new Context(__DIR__);
$zurich->set_topo(8.55, 47.38, 400);
$sydney = new Context(__DIR__);
$sydney->set_topo(151.2, -33.87, 0);
$z = $zurich->calc_ut($jd, SE_MOON, SEFLG_TOPOCTR)[0];
$s = $sydney->calc_ut($jd, SE_MOON, SEFLG_TOPOCTR)[0];
swe_set_topo(8.55, 47.38, 400);
var_dump(abs($z - $s) > 0.1, swe_calc_ut($jd, SE_MOON, SEFLG_TOPOCTR)[0] === $z);
?>
--EXPECT--
float(23.857092)
float(22.410791)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
