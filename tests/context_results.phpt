--TEST--
Swisseph3\Context: every method gives the result of its function, under the same settings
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
$ctx = new Context(__DIR__);
$jd = 2451545.0;
$geo = [8.55, 47.38, 400.0];
// times of eclipses and occultations, from a context of their own (the
// thread state and $ctx see the same calls)
$tmp = new Context(__DIR__);
$sol = $tmp->sol_eclipse_when_glob($jd, 0, 0, 0)['tret'][0];
$lun = $tmp->lun_eclipse_when($jd, 0, 0, 0)['tret'][0];
$occ = $tmp->lun_occult_when_glob(2454466.5, SE_VENUS, '', 0, 0, 0)['tret'][0];
// heliacal event of setest (Regulus)
$v = require __DIR__ . '/setest/setest_values.php';
$h = $v['HELIACAL_UT'][0];
$hel = [$h['jd'], $h['geolon'], $h['geolat'], $h['altitude'], $h['atpress'], $h['attemp'],
  $h['athumid'], $h['atktot'], $h['obsage'], $h['obsSN'], 0, 0, 0, 0];
$calls = [
  ['calc', [$jd, SE_MOON, SEFLG_SPEED]],
  ['calc_ut', [$jd, SE_MARS, SEFLG_SPEED | SEFLG_EQUATORIAL]],
  ['calc_pctr', [$jd, SE_VENUS, SE_MARS, SEFLG_SPEED]],
  ['solcross', [90.0, $jd, 0]],
  ['solcross_ut', [90.0, $jd, 0]],
  ['mooncross', [0.0, $jd, 0]],
  ['mooncross_ut', [0.0, $jd, 0]],
  ['mooncross_node', [$jd, 0]],
  ['mooncross_node_ut', [$jd, 0]],
  ['helio_cross', [SE_MARS, 0.0, $jd, 0, 1]],
  ['helio_cross_ut', [SE_MARS, 0.0, $jd, 0, 1]],
  ['fixstar', ['Spica', $jd, 0]],
  ['fixstar2', ['Spica', $jd, 0]],
  ['fixstar_ut', ['Aldebaran', $jd, SEFLG_SPEED]],
  ['fixstar2_ut', ['Aldebaran', $jd, SEFLG_SPEED]],
  ['fixstar_mag', ['Spica']],
  ['fixstar2_mag', ['Sirius']],
  ['get_planet_name', [SE_CHIRON]],
  ['get_ayanamsa', [$jd]],
  ['get_ayanamsa_ex', [$jd, 0]],
  ['get_ayanamsa_ut', [$jd]],
  ['get_ayanamsa_ex_ut', [$jd, SEFLG_NONUT]],
  ['get_current_file_data', [0]],
  ['jdet_to_utc', [$jd, SE_GREG_CAL]],
  ['jdut1_to_utc', [$jd, SE_GREG_CAL]],
  ['utc_to_jd', [2000, 1, 1, 12, 0, 0.0, SE_GREG_CAL]],
  ['houses', [$jd, 47.38, 8.55, 'P']],
  ['houses_ex', [$jd, SEFLG_SIDEREAL, 47.38, 8.55, 'K']],
  ['houses_ex2', [$jd, 0, 47.38, 8.55, 'P']],
  ['houses_armc', [100.0, 47.38, 23.44, 'P']],
  ['houses_armc_ex2', [100.0, 47.38, 23.44, 'K']],
  ['house_pos', [100.0, 47.38, 23.44, 'P', 120.0, 0.0]],
  ['gauquelin_sector', [$jd, SE_MARS, '', 0, 0, 8.55, 47.38, 400.0, 1013.25, 15.0]],
  ['sol_eclipse_where', [$sol, 0]],
  ['lun_occult_where', [$occ, SE_VENUS, '', 0]],
  ['sol_eclipse_how', [$sol, 0, ...$geo]],
  ['sol_eclipse_when_loc', [$jd, 0, ...array_merge($geo, [0])]],
  ['lun_occult_when_loc', [2454466.5, SE_VENUS, '', 0, 12.1, 49.0, 330.0, 0]],
  ['sol_eclipse_when_glob', [$jd, 0, 0, 0]],
  ['lun_occult_when_glob', [2454466.5, SE_VENUS, '', 0, 0, 0]],
  ['lun_eclipse_how', [$lun, 0, ...$geo]],
  ['lun_eclipse_when', [$jd, 0, 0, 0]],
  ['lun_eclipse_when_loc', [$jd, 0, ...array_merge($geo, [0])]],
  ['pheno', [$jd, SE_VENUS, 0]],
  ['pheno_ut', [$jd, SE_MOON, 0]],
  ['heliacal_ut', array_merge($hel, [$h['object'], $h['evtype'], $h['helflag']])],
  ['heliacal_pheno_ut', array_merge($hel, [$h['object'], $h['evtype'], $h['helflag']])],
  ['vis_limit_mag', array_merge($hel, [$h['object'], $h['helflag']])],
  ['azalt', [$jd, SE_ECL2HOR, ...array_merge($geo, [1013.25, 15.0, 120.0, 0.0])]],
  ['azalt_rev', [$jd, SE_HOR2ECL, ...array_merge($geo, [120.0, 30.0])]],
  ['rise_trans', [$jd, SE_SUN, '', 0, SE_CALC_RISE, ...array_merge($geo, [1013.25, 15.0])]],
  ['rise_trans_true_hor', [$jd, SE_SUN, '', 0, SE_CALC_SET, ...array_merge($geo, [1013.25, 15.0, 0.5])]],
  ['nod_aps', [$jd, SE_MARS, 0, SE_NODBIT_MEAN]],
  ['nod_aps_ut', [$jd, SE_MOON, 0, SE_NODBIT_OSCU]],
  ['get_orbital_elements', [$jd, SE_MARS, 0]],
  ['orbit_max_min_true_distance', [$jd, SE_MARS, 0]],
  ['deltat', [$jd]],
  ['deltat_ex', [$jd, SEFLG_SWIEPH]],
  ['time_equ', [$jd]],
  ['lmt_to_lat', [$jd, 8.55]],
  ['lat_to_lmt', [$jd, 8.55]],
  ['sidtime0', [$jd, 23.44, 0.0]],
  ['sidtime', [$jd]],
  ['get_tid_acc', []],
  ['get_denum', []],
  ['split_deg', [123.456789, SE_SPLIT_DEG_ROUND_SEC | SE_SPLIT_DEG_NAKSHATRA]],
  // settings: the same setting in the thread state and in the context, then
  // calls that use them
  ['set_sid_mode', [SE_SIDM_LAHIRI, 0.0, 0.0]],
  ['set_topo', $geo],
  ['set_tid_acc', [SE_TIDAL_DE441]],
  ['set_delta_t_userdef', [SE_DELTAT_AUTOMATIC]],
  ['set_lapse_rate', [0.0065]],
  ['set_interpolate_nut', [true]],
  ['calc_ut', [$jd, SE_MOON, SEFLG_SIDEREAL | SEFLG_TOPOCTR | SEFLG_SPEED]],
  ['get_ayanamsa_ut', [$jd]],
  ['split_deg', [123.456789, SE_SPLIT_DEG_ROUND_SEC | SE_SPLIT_DEG_NAKSHATRA]],
  ['get_tid_acc', []],
  ['set_interpolate_nut', [false]],
  ['set_jpl_file', ['de441.eph']],
  ['close', []],
  ['set_ephe_path', [__DIR__]],
  ['calc_ut', [$jd, SE_SUN, SEFLG_SPEED]],
  ['get_ayanamsa_ut', [$jd]],
];
$called = [];
$differ = [];
foreach ($calls as $i => $c) {
  list($m, $args) = $c;
  $f = ("swe_$m")(...$args);
  $r = $ctx->$m(...$args);
  $called[$m] = true;
  // var_export: exact representation of floats, NAN included
  if (var_export($f, true) !== var_export($r, true))
    $differ[] = "$i $m";
}
$methods = [];
foreach ((new ReflectionClass('Swisseph3\Context'))->getMethods() as $m)
  if ($m->name != '__construct')
    $methods[] = $m->name;
$missing = array_diff($methods, array_keys($called));
printf("%d calls of %d methods\n", count($calls), count($called));
echo $missing ? 'not called: ' . implode(' ', $missing) . "\n" : "every method called\n";
echo $differ ? 'differ: ' . implode(', ', $differ) . "\n" : "all results equal\n";
?>
--EXPECT--
82 calls of 75 methods
every method called
all results equal
