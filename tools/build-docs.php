<?php
// Builds the HTML documentation of the PHP extension swisseph3, published on
// https://www.astro.com/swisseph/bindings/php/ (rules of the documentation of
// the Astrodienst bindings: built from the release at its tag, a bar with a
// link to all bindings on every page, the chart first).
//
// usage: php tools/build-docs.php OUTDIR [SRCDIR]
//   writes the pages OUTDIR/*.htm (start page index.htm) and
//   OUTDIR/.htaccess. The content comes from SRCDIR (default: the tree of
//   this script), which must be a clean checkout at a release tag, e.g. the
//   release clone; the layout from this script, which may be newer than the
//   release (Alois 20 Dec 2026: the website must be convenient to navigate,
//   the documentation need not be identical in the repository).
//   SWISSEPH3_DOCS_UNTAGGED=1 builds from another state (for checks only;
//   the bar then says "untagged").
//
// Sources, all in SRCDIR:
// - swisseph3.c: the version, and the pod comment of every function
// - swisseph3.stub.php: the PHP signatures; swisseph3_context.stub.php: the
//   methods of Swisseph3\Context
// - tests/doc_chart.phpt, tests/doc_asteroids.phpt: the example programs and
//   their output (make test checks both)
// - csrc/swephexp.h: the constants; csrc/SE_SOURCE: the Swiss Ephemeris version
$outdir = $argv[1] ?? '';
if ($outdir === '')
  fail("usage: php tools/build-docs.php OUTDIR [SRCDIR]");
$top = isset($argv[2]) ? rtrim($argv[2], '/') : dirname(__DIR__);
if (!is_file("$top/swisseph3.c"))
  fail("$top: not a swisseph3 source tree");
// state of the tree: a release tag and no changes (or the explicit override)
$tag = trim((string) shell_exec('cd ' . escapeshellarg($top) . ' && git describe --exact-match --tags HEAD 2>/dev/null'));
$dirty = trim((string) shell_exec('cd ' . escapeshellarg($top) . ' && git status --porcelain 2>/dev/null'));
if ($tag === '' || $dirty !== '') {
  if (getenv('SWISSEPH3_DOCS_UNTAGGED') !== '1')
    fail("not a clean checkout at a release tag (tag '$tag'); build the documentation from the release at its tag");
  $tag = 'untagged';
}
$csrc = file_get_contents("$top/swisseph3.c");
if (!preg_match('/^#define SWISSEPH3_EXTENSION_VERSION "([^"]+)"/m', $csrc, $m))
  fail("SWISSEPH3_EXTENSION_VERSION not found in swisseph3.c");
$version = $m[1];
if (!preg_match('/^SE_VERSION=(\S+)/m', file_get_contents("$top/csrc/SE_SOURCE"), $m))
  fail("SE_VERSION not found in csrc/SE_SOURCE");
$se_version = $m[1];
$pods = read_pods($csrc);
$sigs = read_signatures(file_get_contents("$top/swisseph3.stub.php"));
preg_match_all('/public function ([a-z0-9_]+)\(/', file_get_contents("$top/swisseph3_context.stub.php"), $m);
$methods = array_fill_keys(array_diff($m[1], ['__construct']), true);
$chart = read_phpt("$top/tests/doc_chart.phpt");
$asteroids = read_phpt("$top/tests/doc_asteroids.phpt");
$constants = read_constants("$top/csrc/swephexp.h", file_get_contents("$top/swisseph3_constants.h"));
// sections of the programmer's manual swephprg3 for each function:
// [number, anchor of https://www.astro.com/swisseph/swephprg3.htm]; the first
// numbered heading that names the function, else the section whose text
// first names it (from swephprg3 of Swiss Ephemeris 3.02.00)
$manual = [
  'swe_calc' => ['3', 'planetary-positions-the-functions-swe_calc_ut-swe_calc-and-swe_calc_pctr'],
  'swe_calc_ut' => ['3', 'planetary-positions-the-functions-swe_calc_ut-swe_calc-and-swe_calc_pctr'],
  'swe_calc_pctr' => ['3', 'planetary-positions-the-functions-swe_calc_ut-swe_calc-and-swe_calc_pctr'],
  'swe_solcross' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_solcross_ut' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_mooncross' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_mooncross_ut' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_mooncross_node' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_mooncross_node_ut' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_helio_cross' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_helio_cross_ut' => ['4', 'functions-to-find-crossings-of-planets-over-positions'],
  'swe_fixstar' => ['6.2', 'swe_fixstar2_ut-swe_fixstar2-swe_fixstar_ut-swe_fixstar'],
  'swe_fixstar2' => ['6.2', 'swe_fixstar2_ut-swe_fixstar2-swe_fixstar_ut-swe_fixstar'],
  'swe_fixstar_ut' => ['6.2', 'swe_fixstar2_ut-swe_fixstar2-swe_fixstar_ut-swe_fixstar'],
  'swe_fixstar2_ut' => ['6.2', 'swe_fixstar2_ut-swe_fixstar2-swe_fixstar_ut-swe_fixstar'],
  'swe_fixstar_mag' => ['6.3', 'swe_fixstar2_mag-swe_fixstar_mag'],
  'swe_fixstar2_mag' => ['6.3', 'swe_fixstar2_mag-swe_fixstar_mag'],
  'swe_close' => ['2.3', 'swe_close'],
  'swe_set_ephe_path' => ['2.2', 'swe_set_ephe_path'],
  'swe_set_jpl_file' => ['2.4', 'swe_set_jpl_file'],
  'swe_get_planet_name' => ['5', 'the-function-swe_get_planet_name'],
  'swe_set_topo' => ['11', 'the-function-swe_set_topo-for-topocentric-planet-positions'],
  'swe_set_sid_mode' => ['12.1', 'swe_set_sid_mode'],
  'swe_get_ayanamsa' => ['12.2', 'swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa'],
  'swe_get_ayanamsa_ex' => ['12.2', 'swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa'],
  'swe_get_ayanamsa_ut' => ['12.2', 'swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa'],
  'swe_get_ayanamsa_ex_ut' => ['12.2', 'swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa'],
  'swe_get_ayanamsa_name' => ['12.1', 'swe_set_sid_mode'],
  'swe_version' => ['2.5', 'swe_version'],
  'swe_get_library_path' => ['2.6', 'swe_get_library_path'],
  'swe_get_current_file_data' => ['2.7', 'swe_get_current_file_data'],
  'swe_date_conversion' => ['9.1', 'calendar-date-and-julian-day-swe_julday-swe_date_conversion-swe_revjul'],
  'swe_julday' => ['9.1', 'calendar-date-and-julian-day-swe_julday-swe_date_conversion-swe_revjul'],
  'swe_revjul' => ['9.1', 'calendar-date-and-julian-day-swe_julday-swe_date_conversion-swe_revjul'],
  'swe_jdet_to_utc' => ['9.2', 'utc-and-julian-day-swe_utc_time_zone-swe_utc_to_jd-swe_jdet_to_utc-swe_jdut1_to_utc'],
  'swe_jdut1_to_utc' => ['9.2', 'utc-and-julian-day-swe_utc_time_zone-swe_utc_to_jd-swe_jdet_to_utc-swe_jdut1_to_utc'],
  'swe_utc_to_jd' => ['9.2', 'utc-and-julian-day-swe_utc_time_zone-swe_utc_to_jd-swe_jdet_to_utc-swe_jdut1_to_utc'],
  'swe_utc_time_zone' => ['9.2', 'utc-and-julian-day-swe_utc_time_zone-swe_utc_to_jd-swe_jdet_to_utc-swe_jdut1_to_utc'],
  'swe_houses' => ['15.2', 'swe_houses'],
  'swe_houses_ex' => ['15.4', 'swe_houses_ex-and-swe_houses_ex2'],
  'swe_houses_ex2' => ['15.4', 'swe_houses_ex-and-swe_houses_ex2'],
  'swe_houses_armc' => ['15.3', 'swe_houses_armc-and-swe_houses_armc_ex2'],
  'swe_houses_armc_ex2' => ['15.3', 'swe_houses_armc-and-swe_houses_armc_ex2'],
  'swe_house_pos' => ['16', 'house-position-of-a-planet-swe_house_pos'],
  'swe_house_name' => ['15.1', 'swe_house_name'],
  'swe_gauquelin_sector' => ['16.1', 'calculating-the-gauquelin-sector-position-of-a-planet-with-swe_house_pos-or-swe_gauquelin_sector'],
  'swe_sol_eclipse_where' => ['8.5', 'swe_sol_eclipse_where'],
  'swe_lun_occult_where' => ['8.8', 'swe_lun_occult_where'],
  'swe_sol_eclipse_how' => ['8.4', 'swe_sol_eclipse_how'],
  'swe_sol_eclipse_when_loc' => ['8.2', 'swe_sol_eclipse_when_loc'],
  'swe_lun_occult_when_loc' => ['8.6', 'swe_lun_occult_when_loc'],
  'swe_sol_eclipse_when_glob' => ['8.3', 'swe_sol_eclipse_when_glob'],
  'swe_lun_occult_when_glob' => ['8.7', 'swe_lun_occult_when_glob'],
  'swe_lun_eclipse_how' => ['8.11', 'swe_lun_eclipse_how'],
  'swe_lun_eclipse_when' => ['8.10', 'swe_lun_eclipse_when'],
  'swe_lun_eclipse_when_loc' => ['8.9', 'swe_lun_eclipse_when_loc'],
  'swe_pheno' => ['8.13', 'swe_pheno_ut-and-swe_pheno-planetary-phenomena'],
  'swe_pheno_ut' => ['8.13', 'swe_pheno_ut-and-swe_pheno-planetary-phenomena'],
  'swe_refrac' => ['8.16', 'swe_refrac-swe_refrac_extended-refraction'],
  'swe_refrac_extended' => ['8.16', 'swe_refrac-swe_refrac_extended-refraction'],
  'swe_heliacal_ut' => ['8.17', 'heliacal-risings-etc.-swe_heliacal_ut'],
  'swe_heliacal_pheno_ut' => ['8.19', 'heliacal-details-swe_heliacal_pheno_ut'],
  'swe_vis_limit_mag' => ['8.18', 'magnitude-limit-for-visibility-swe_vis_limit_mag'],
  'swe_azalt' => ['8.14', 'swe_azalt-horizontal-coordinates-azimuth-altitude'],
  'swe_azalt_rev' => ['8.15', 'swe_azalt_rev'],
  'swe_rise_trans' => ['8.12', 'swe_rise_trans-and-swe_rise_trans_true_hor-risings-settings-meridian-transits'],
  'swe_rise_trans_true_hor' => ['8.12', 'swe_rise_trans-and-swe_rise_trans_true_hor-risings-settings-meridian-transits'],
  'swe_nod_aps' => ['7.1', 'swe_nod_aps_ut-and-swe_nod_aps'],
  'swe_nod_aps_ut' => ['7.1', 'swe_nod_aps_ut-and-swe_nod_aps'],
  'swe_get_orbital_elements' => ['7.2', 'swe_get_orbital_elements-kepler-elements-and-orbital-data'],
  'swe_orbit_max_min_true_distance' => ['7.3', 'swe_orbit_max_min_true_distance'],
  'swe_deltat' => ['10.2', 'swe_deltat'],
  'swe_deltat_ex' => ['10.1', 'swe_deltat_ex'],
  'swe_time_equ' => ['9.4', 'mean-solar-time-versus-true-solar-time-swe_time_equ-swe_lmt_to_lat-swe_lat_to_lmt'],
  'swe_lmt_to_lat' => ['9.4', 'mean-solar-time-versus-true-solar-time-swe_time_equ-swe_lmt_to_lat-swe_lat_to_lmt'],
  'swe_lat_to_lmt' => ['9.4', 'mean-solar-time-versus-true-solar-time-swe_time_equ-swe_lmt_to_lat-swe_lat_to_lmt'],
  'swe_sidtime0' => ['17', 'sidereal-time-with-swe_sidtime-and-swe_sidtime0'],
  'swe_sidtime' => ['17', 'sidereal-time-with-swe_sidtime-and-swe_sidtime0'],
  'swe_cotrans' => ['18.6.1', 'swe_cotrans-coordinate-transformation-from-ecliptic-to-equator-or-vice-versa'],
  'swe_cotrans_sp' => ['18.6.2', 'swe_cotrans_sp-coordinate-transformation-of-position-and-speed-from-ecliptic-to-equator-or-vice-versa'],
  'swe_get_tid_acc' => ['10.3', 'swe_set_tid_acc-swe_get_tid_acc'],
  'swe_set_tid_acc' => ['10.3', 'swe_set_tid_acc-swe_get_tid_acc'],
  'swe_set_delta_t_userdef' => ['10.4', 'swe_set_delta_t_userdef'],
  'swe_set_lapse_rate' => ['8.14', 'swe_azalt-horizontal-coordinates-azimuth-altitude'],
  'swe_degnorm' => ['18.6.4', 'swe_degnorm-normalize-degrees-to-the-range-0-...-360'],
  'swe_radnorm' => ['18.6.5', 'swe_radnorm-normalize-radians-to-the-range-0-...-2-pi'],
  'swe_rad_midp' => ['18.6.6', 'swe_deg_midp-swe_rad_midp-midpoint-of-two-angles'],
  'swe_deg_midp' => ['18.6.6', 'swe_deg_midp-swe_rad_midp-midpoint-of-two-angles'],
  'swe_split_deg' => ['18.6.8', 'swe_split_deg-split-degrees-to-signnakshatra-degrees-minutes-seconds-of-arc'],
  'swe_csnorm' => ['18.7.1', 'normalize-argument-into-interval-0..deg360'],
  'swe_difcsn' => ['18.7.2', 'distance-in-centisecs-p1---p2-normalized-to-0..360'],
  'swe_difdegn' => ['18.7.3', 'distance-in-degrees'],
  'swe_difcs2n' => ['18.7.4', 'distance-in-centisecs-p1---p2-normalized-to--180..180'],
  'swe_difdeg2n' => ['18.6.7', 'swe_difrad2n-distance-in-radians'],
  'swe_difrad2n' => ['18.6.7', 'swe_difrad2n-distance-in-radians'],
  'swe_csroundsec' => ['18.7.6', 'round-second-but-at-29.5959-always-down'],
  'swe_d2l' => ['18.7.7', 'double-to-long-with-rounding-no-overflow-check'],
  'swe_day_of_week' => ['18.7.8', 'day-of-week'],
  'swe_cs2timestr' => ['18.7.9', 'centiseconds---time-string'],
  'swe_cs2lonlatstr' => ['18.7.10', 'centiseconds---longitude-or-latitude-string'],
  'swe_cs2degstr' => ['18.7.11', 'centiseconds---degrees-string'],
];
// the order of the page: the chart first, then the other functions by
// subject, the astronomical ones last (rule of the documentation)
$chart_functions = ['swe_set_ephe_path', 'swe_close', 'swe_utc_time_zone',
  'swe_utc_to_jd', 'swe_julday', 'swe_revjul', 'swe_calc_ut',
  'swe_get_planet_name', 'swe_split_deg', 'swe_houses', 'swe_houses_ex',
  'swe_house_name'];
$other_groups = [
  ['Sidereal zodiac', 'sidereal', '<p>Sidereal positions: <code>swe_set_sid_mode()</code> chooses the ayanamsa, then <code>swe_calc_ut()</code> with <code>SEFLG_SIDEREAL</code> (swephprg3 12). <code>swe_houses_ex()</code> with <code>SEFLG_SIDEREAL</code> gives sidereal house cusps.</p>',
    ['swe_set_sid_mode', 'swe_get_ayanamsa_ex_ut', 'swe_get_ayanamsa_ut', 'swe_get_ayanamsa_ex', 'swe_get_ayanamsa', 'swe_get_ayanamsa_name']],
  ['Topocentric positions', 'topocentric', '<p>Positions for an observer on the surface of the earth: <code>swe_set_topo()</code>, then <code>swe_calc_ut()</code> with <code>SEFLG_TOPOCTR</code> (swephprg3 11).</p>',
    ['swe_set_topo']],
  ['Ephemeris Time and planetocentric positions', 'ephemeris-time', '',
    ['swe_calc', 'swe_calc_pctr']],
  ['Other house functions', 'other-houses', '',
    ['swe_houses_ex2', 'swe_houses_armc', 'swe_houses_armc_ex2', 'swe_house_pos', 'swe_gauquelin_sector']],
  ['Dates and times: more functions', 'more-dates', '',
    ['swe_date_conversion', 'swe_jdet_to_utc', 'swe_jdut1_to_utc', 'swe_day_of_week', 'swe_time_equ', 'swe_lmt_to_lat', 'swe_lat_to_lmt']],
  ['Delta T and sidereal time', 'delta-t', '',
    ['swe_deltat', 'swe_deltat_ex', 'swe_set_delta_t_userdef', 'swe_get_tid_acc', 'swe_set_tid_acc', 'swe_sidtime', 'swe_sidtime0']],
  ['Ephemeris files and versions', 'files', '',
    ['swe_set_jpl_file', 'swe_version', 'swe_get_library_path', 'swe_get_current_file_data', 'swe_get_denum']],
  ['Crossings', 'crossings', '',
    ['swe_solcross_ut', 'swe_solcross', 'swe_mooncross_ut', 'swe_mooncross', 'swe_mooncross_node_ut', 'swe_mooncross_node', 'swe_helio_cross_ut', 'swe_helio_cross']],
  ['Nodes, apsides and orbital elements', 'nodes', '',
    ['swe_nod_aps_ut', 'swe_nod_aps', 'swe_get_orbital_elements', 'swe_orbit_max_min_true_distance']],
  ['Coordinates and angles', 'angles', '',
    ['swe_cotrans', 'swe_cotrans_sp', 'swe_degnorm', 'swe_radnorm', 'swe_deg_midp', 'swe_rad_midp', 'swe_difdegn', 'swe_difdeg2n', 'swe_difrad2n']],
  ['Angles in centiseconds', 'centiseconds', '<p>Integer arithmetic with angles in centiseconds of arc (1/360000 degree).</p>',
    ['swe_csnorm', 'swe_difcsn', 'swe_difcs2n', 'swe_csroundsec', 'swe_d2l', 'swe_cs2timestr', 'swe_cs2lonlatstr', 'swe_cs2degstr']],
  ['Astronomical models', 'models', '',
    ['swe_set_interpolate_nut']],
];
$astro_groups = [
  ['Fixed stars', 'fixstars', '<p>The fixed star catalogue <code>sefstars.txt</code> is built into the library; a file of this name in the ephemeris path overrides it.</p>',
    ['swe_fixstar2_ut', 'swe_fixstar2', 'swe_fixstar_ut', 'swe_fixstar', 'swe_fixstar2_mag', 'swe_fixstar_mag']],
  ['Eclipses and occultations', 'eclipses', '',
    ['swe_sol_eclipse_when_glob', 'swe_sol_eclipse_when_loc', 'swe_sol_eclipse_where', 'swe_sol_eclipse_how', 'swe_lun_eclipse_when', 'swe_lun_eclipse_when_loc', 'swe_lun_eclipse_how', 'swe_lun_occult_when_glob', 'swe_lun_occult_when_loc', 'swe_lun_occult_where']],
  ['Rising, setting and meridian transits', 'rising', '',
    ['swe_rise_trans', 'swe_rise_trans_true_hor']],
  ['Phenomena', 'phenomena', '<p>Phase angle, phase, elongation, apparent diameter and magnitude.</p>',
    ['swe_pheno_ut', 'swe_pheno']],
  ['Horizontal coordinates and refraction', 'horizon', '',
    ['swe_azalt', 'swe_azalt_rev', 'swe_refrac', 'swe_refrac_extended', 'swe_set_lapse_rate']],
  ['Heliacal events', 'heliacal', '',
    ['swe_heliacal_ut', 'swe_heliacal_pheno_ut', 'swe_vis_limit_mag']],
];
// every function exactly once, and nothing else
$listed = $chart_functions;
foreach (array_merge($other_groups, $astro_groups) as $g)
  $listed = array_merge($listed, $g[3]);
$all = array_keys($sigs);
$dup = array_diff_assoc($listed, array_unique($listed));
$missing = array_diff($all, $listed);
$unknown = array_diff($listed, $all);
if ($dup || $missing || $unknown)
  fail("function lists: duplicate " . implode(' ', $dup) . "; missing " . implode(' ', $missing) . "; unknown " . implode(' ', $unknown));
foreach ($all as $f)
  if (!isset($pods[$f]))
    fail("no pod comment for $f in swisseph3.c");
$ctx = new DocContext($sigs, $pods, $methods, $manual);
// the pages: [file, title, sections]; a section is [id, heading, html,
// subsections for the contents]; the start page first
$bar = 'PHP binding for Swiss Ephemeris 3 &nbsp;-&nbsp; swisseph3 ' . h($version) . ' (' . h($tag) . ')';
$s = '<p>A complete chart: planets and lunar node (geocentric, tropical), with sign, degree and minute and the retrograde motion, and the Placidus houses.</p>' . "\n"
  . '<h3 id="chart-program">Program</h3>' . "\n" . pre($chart['FILE']) . "\n"
  . '<h3 id="chart-output">Output</h3>' . "\n" . pre($chart['EXPECT']) . "\n"
  . '<p>Geographic longitudes and time zones east of Greenwich are positive, west negative; latitudes north positive, south negative.</p>' . "\n"
  . bodies_table() . "\n"
  . '<p>The functions of the example, and the other functions an ordinary chart may need, follow.</p>' . "\n";
$sub = [['chart-program', 'Program'], ['chart-output', 'Output'], ['bodies', 'Bodies']];
foreach ($chart_functions as $f) {
  $s .= $ctx->entry($f, 'h3');
  $sub[] = [$f, $f . '()'];
}
$start = [
  ['overview', 'Overview', overview($version, $se_version), [['installation', 'Installation'], ['links', 'Links']]],
  ['chart', 'Calculating a chart', $s, $sub],
  ['asteroids', 'The built-in asteroids', '<p>Chiron, Pholus, Ceres, Pallas, Juno and Vesta are built into the library for 1200 CE to 2400 CE, like the planets; no files are needed.</p>' . "\n"
    . '<h3 id="asteroids-program">Program</h3>' . "\n" . pre($asteroids['FILE']) . "\n"
    . '<h3 id="asteroids-output">Output</h3>' . "\n" . pre($asteroids['EXPECT']) . "\n"
    . '<p>All other asteroids, comets and the fictitious bodies: <a href="#numbered-asteroids">Numbered asteroids, planetary moons and fictitious bodies</a>.</p>' . "\n"],
  ['more', 'More', more(), [['cusps', 'House cusp numbering'], ['dates', 'Dates and times'], ['ephemeris-files', 'Ephemeris files'], ['processes', 'Settings and PHP processes']]],
  ['license', 'License and credits', license()],
];
$groups_html = function (array $groups) use ($ctx): array {
  $s = '';
  $sub = [];
  foreach ($groups as $g) {
    $s .= '<h3 id="' . $g[1] . '">' . h($g[0]) . "</h3>\n" . $g[2] . "\n";
    foreach ($g[3] as $f)
      $s .= $ctx->entry($f, 'h4');
    $sub[] = [$g[1], $g[0]];
  }
  return [$s, $sub];
};
[$other_html, $other_sub] = $groups_html($other_groups);
[$astro_html, $astro_sub] = $groups_html($astro_groups);
$pages = [
  ['index.htm', 'PHP binding for Swiss Ephemeris 3', $start],
  ['contexts.htm', 'Contexts', [['contexts', 'Contexts: Swisseph3\Context', $ctx->contexts(), [['context-construct', 'Swisseph3\Context::__construct()'], ['context-methods', 'The methods']]]]],
  ['functions.htm', 'Other functions', [['other', 'Other functions',
    numbered_asteroids() . '<p>Grouped by subject. Each function is described in the programmer\'s manual <a href="https://www.astro.com/swisseph/swephprg3.htm">swephprg3</a>, in the section given with it.</p>' . "\n" . $other_html,
    array_merge([['numbered-asteroids', 'Numbered asteroids, planetary moons and fictitious bodies']], $other_sub)]]],
  ['astro.htm', 'Astronomical functions', [['astronomical', 'Astronomical functions - rarely needed in astrology programs',
    '<p>Of interest mainly in astronomy: these functions are rarely needed in astrology programs.</p>' . "\n" . $astro_html, $astro_sub]]],
  ['constants.htm', 'Constants', [['constants', 'Constants', constants_table($constants)]]],
];
$html = [];
foreach ($pages as $n => $p)
  $html[$p[0]] = page($pages, $n, $bar);
// links "#id" to an id on another page: "page.htm#id"
$where = [];
foreach ($html as $file => $t) {
  preg_match_all('/ id="([^"]+)"/', $t, $m);
  foreach (array_diff($m[1], ["contents", "index"]) as $id) {
    if (isset($where[$id]))
      fail("id $id on $where[$id] and $file");
    $where[$id] = $file;
  }
}
foreach ($html as $file => $t)
  $html[$file] = preg_replace_callback('/ href="#([^"]+)"/', function ($m) use ($where, $file) {
    if ($m[1] == "contents")
      return $m[0];
    if (!isset($where[$m[1]]))
      fail("link #$m[1] on $file: no such id");
    return $where[$m[1]] == $file ? $m[0] : ' href="' . $where[$m[1]] . '#' . $m[1] . '"';
  }, $t);
// output: only into a directory that is empty or was made by this script;
// pages of an earlier build that are no longer made are removed
$marker = '.build-docs-swisseph3';
if (is_dir($outdir) && !file_exists("$outdir/$marker") && count(array_diff(scandir($outdir), ['.', '..'])) > 0)
  fail("$outdir is not empty and was not made by tools/build-docs.php");
if (!is_dir($outdir) && !mkdir($outdir, 0775, true))
  fail("cannot create $outdir");
foreach (glob("$outdir/*.htm") as $old)
  if (!isset($html[basename($old)]))
    unlink($old);
file_put_contents("$outdir/$marker", '');
file_put_contents("$outdir/.htaccess", "DirectoryIndex index.htm index.html\n");
$bytes = 0;
foreach ($html as $file => $t) {
  file_put_contents("$outdir/$file", $t);
  $bytes += strlen($t);
}
printf("%s: %d pages (%s), %d bytes, %d functions, %d methods, %d constants (swisseph3 %s, %s)\n",
  $outdir, count($html), implode(' ', array_keys($html)), $bytes, count($all), count($methods), count($constants), $version, $tag);

function fail(string $msg): void
{
  fwrite(STDERR, "build-docs: $msg\n");
  exit(1);
}

function h(string $s): string
{
  return htmlspecialchars($s, ENT_QUOTES | ENT_SUBSTITUTE, "UTF-8");
}

function pre(string $text): string
{
  return '<pre>' . h(rtrim($text, "\n")) . '</pre>';
}

// pod comments of swisseph3.c: "=head1 function swe_x(args)" (or "=head1
// method ...") up to "=cut"; the body as paragraphs: ['h', label] for
// =head3, ['pre', text] for verbatim paragraphs (indented), ['p', text]
function read_pods(string $src): array
{
  preg_match_all('/^=head1 (function|method) ([^\s(]+)[ \t]*\(([^\n]*)\)[ \t]*;?[ \t]*\n(.*?)^=cut/ms', $src, $m, PREG_SET_ORDER);
  $pods = [];
  foreach ($m as $b) {
    $paras = [];
    foreach (preg_split('/\n[ \t]*\n/', trim($b[4], "\n")) as $p) {
      if (trim($p) === '')
        continue;
      if (preg_match('/^=head3\s*(.*)$/s', $p, $hm))
        $paras[] = ['h', trim($hm[1])];
      elseif (preg_match('/^[ \t]/', $p) && $paras && end($paras)[0] === 'pre')
        $paras[count($paras) - 1][1] .= "\n\n" . rtrim($p);
      elseif (preg_match('/^[ \t]/', $p))
        $paras[] = ['pre', rtrim($p)];
      else
        $paras[] = ['p', preg_replace('/\s+/', ' ', trim($p))];
    }
    $pods[$b[2]] = ['args' => $b[3], 'paras' => $paras];
  }
  return $pods;
}

// "function swe_x(...): type {}" of the stub, as one line each
function read_signatures(string $stub): array
{
  preg_match_all('/function\s+(swe_[a-z0-9_]+)\s*(\((?:[^()]|\((?:[^()])*\))*\)\s*(?::\s*[^{]+)?)\{\}/s', $stub, $m, PREG_SET_ORDER);
  $sigs = [];
  foreach ($m as $f)
    $sigs[$f[1]] = $f[1] . preg_replace('/\s+/', ' ', preg_replace('/\(\s+/', '(', preg_replace('/,?\s+\)/', ')', trim($f[2]))));
  return $sigs;
}

// sections FILE and EXPECT of a phpt test
function read_phpt(string $file): array
{
  $t = file_get_contents($file);
  if (!preg_match('/^--FILE--\n(.*?)^--EXPECT--\n(.*)$/ms', $t, $m))
    fail("no FILE and EXPECT in $file");
  return ['FILE' => preg_replace('/\n\?>\s*$/', "\n", $m[1]), 'EXPECT' => $m[2]];
}

// the constants of the extension (names in swisseph3_constants.h), with value
// and comment of their #define in swephexp.h, in the order of the header
function read_constants(string $header, string $reg): array
{
  // SWISSEPH3_REGISTER_CONSTANT(NAME) (3.2.0) or, since 3.2.1, with the
  // typed function: SWISSEPH3_REGISTER_CONSTANT(zend_register_long_constant, NAME)
  preg_match_all('/SWISSEPH3_REGISTER_CONSTANT\((?:zend_register_[a-z]+_constant, )?([A-Z0-9_]+)\);/', $reg, $m);
  if (count($m[1]) == 0)
    fail("no constants found in swisseph3_constants.h");
  $names = array_fill_keys($m[1], true);
  $out = [];
  foreach (file($header, FILE_IGNORE_NEW_LINES) as $line) {
    if (!preg_match('/^\s*#\s*define\s+([A-Z0-9_]+)\s+(.*)$/', $line, $d) || !isset($names[$d[1]]) || isset($out[$d[1]]))
      continue;
    $rest = $d[2];
    $comment = '';
    if (preg_match('{^(.*?)\s*/\*\s*(.*?)\s*(\*/.*)?$}', $rest, $c)) {
      $rest = $c[1];
      $comment = $c[2];
    } elseif (preg_match('{^(.*?)\s*//\s*(.*)$}', $rest, $c)) {
      $rest = $c[1];
      $comment = $c[2];
    }
    $out[$d[1]] = [trim($rest), $comment];
  }
  if (count($out) != count($names))
    fail("constants: " . count($out) . " found in swephexp.h, " . count($names) . " registered");
  return $out;
}

class DocContext
{
  function __construct(private array $sigs, private array $pods, private array $methods, private array $manual)
  {
  }

  // one function: signature, C function and manual section, method of
  // Swisseph3\Context, then the pod comment
  function entry(string $f, string $hx): string
  {
    $s = "<$hx id=\"$f\">" . h($f) . "()</$hx>\n";
    $s .= '<pre class="sig">' . h($this->sigs[$f]) . "</pre>\n";
    $ref = 'C function: <code>' . h($f) . '()</code>';
    if (isset($this->manual[$f]))
      $ref .= ', <a href="https://www.astro.com/swisseph/swephprg3.htm#' . h($this->manual[$f][1]) . '">swephprg3 ' . h($this->manual[$f][0]) . '</a>';
    $ref .= '.';
    $m = substr($f, 4);
    if (isset($this->methods[$m]))
      $ref .= ' Also the method <code>$ctx-&gt;' . h($m) . '()</code> of <a href="#contexts">Swisseph3\Context</a>.';
    $s .= '<p class="ref">' . $ref . "</p>\n";
    $s .= $this->pod_html($this->pods[$f]['paras']);
    return $s;
  }

  function pod_html(array $paras): string
  {
    $s = '';
    $label = '';
    foreach ($paras as [$type, $text]) {
      // the C declaration is code also where the pod does not indent it
      if ($type == 'h') {
        $label = $text;
        $s .= '<p class="label">' . h($text) . "</p>\n";
      } elseif ($type == 'pre' || str_starts_with($label, 'C declaration'))
        $s .= pre(dedent($text)) . "\n";
      else
        $s .= '<p>' . h($text) . "</p>\n";
    }
    return $s;
  }

  // the section Contexts: text, constructor, the methods
  function contexts(): string
  {
    $s = '<p>An object of the class <code>Swisseph3\Context</code> holds a state of the library of its own (swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#contexts-several-independent-states-since-3.01.00">20</a>): its own ephemeris path, sidereal mode, observer position, Delta T and tidal acceleration, lapse rate and open files. Its methods are the ' . count($this->methods) . ' functions that use such settings, without the prefix <code>swe_</code>, with the same parameters and results: <code>$ctx-&gt;calc_ut()</code> is <code>swe_calc_ut()</code> with the settings of <code>$ctx</code>.</p>' . "\n";
    $s .= pre(<<<'EOT'
<?php
use Swisseph3\Context;
$jd = swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL);
$lahiri = new Context();                              // default ephemeris path
$lahiri->set_sid_mode(SE_SIDM_LAHIRI, 0, 0);
$raman = new Context();
$raman->set_sid_mode(SE_SIDM_RAMAN, 0, 0);
printf("%.6f\n", $lahiri->get_ayanamsa_ut($jd));      // 23.857092
printf("%.6f\n", $raman->get_ayanamsa_ut($jd));       // 22.410791
$moon = $lahiri->calc_ut($jd, SE_MOON, SEFLG_SIDEREAL);
printf("Moon %.7f\n", $moon[0]);                      // 199.4705287
EOT) . "\n";
    $s .= "<ul>\n"
      . '<li><code>new Context($ephe_path)</code>: a new context has the settings of a new thread and the ephemeris path <code>$ephe_path</code>; without argument (or null) the default path, as <code>swe_set_ephe_path(null)</code>.</li>' . "\n"
      . '<li>The functions <code>swe_*()</code> and the contexts do not change each other\'s settings. The functions without state (e.g. <code>swe_julday()</code>, <code>swe_degnorm()</code>, <code>swe_house_name()</code>; swephprg3 20.2) are not methods.</li>' . "\n"
      . '<li>The settings of a context end with the object: when the last reference to it goes (at the latest at the end of the request), the context is freed and its files are closed. They do not pass on to the next request of the same PHP process, unlike the settings made with <code>swe_set_*()</code>.</li>' . "\n"
      . '<li><code>close()</code> closes the files of the context and resets its settings, as <code>swe_close()</code>; call <code>set_ephe_path()</code> before further calculations with it.</li>' . "\n"
      . '<li>A context cannot be cloned or serialized. It must not be used by two threads at the same time (swephprg3 20).</li>' . "\n"
      . "</ul>\n";
    $c = $this->pods['Swisseph3\\Context::__construct'] ?? null;
    if ($c !== null) {
      $s .= '<h3 id="context-construct">Swisseph3\Context::__construct()</h3>' . "\n";
      $s .= '<pre class="sig">new Swisseph3\Context(?string $ephe_path = null)</pre>' . "\n";
      $s .= $this->pod_html($c['paras']);
    }
    $s .= '<h3 id="context-methods">The methods</h3>' . "\n" . '<p>Each method is described with its function.</p>' . "\n" . '<ul id="methods">' . "\n";
    $names = array_keys($this->methods);
    sort($names);
    foreach ($names as $m)
      $s .= '<li><a href="#swe_' . h($m) . '"><code>' . h($m) . "()</code></a></li>\n";
    return $s . "</ul>\n";
  }
}

// remove the common indentation of a verbatim paragraph, after expanding
// the tabs (tab stops every 4 columns: the columns of the pods align so)
function dedent(string $text): string
{
  $lines = array_map('expand_tabs', explode("\n", $text));
  $text = implode("\n", $lines);
  $min = null;
  foreach ($lines as $l)
    if (trim($l) !== '') {
      preg_match('/^[ ]*/', $l, $m);
      $min = $min === null ? strlen($m[0]) : min($min, strlen($m[0]));
    }
  if (!$min)
    return $text;
  return implode("\n", array_map(fn($l) => substr($l, min($min, strspn($l, ' '))), $lines));
}

function expand_tabs(string $line): string
{
  $out = '';
  foreach (str_split($line) as $ch)
    $out .= $ch === "\t" ? str_repeat(' ', 4 - strlen($out) % 4) : $ch;
  return $out;
}

function overview(string $version, string $se_version): string
{
  return '<p><b>swisseph3</b> is the PHP extension for the Swiss Ephemeris 3 C library of Astrodienst AG. swisseph3 ' . h($version) . ' contains Swiss Ephemeris ' . h($se_version) . '; the C library is compiled into the extension, no other library is needed.</p>' . "\n"
    . '<p>The functions have the names and the input parameters of the C functions: <code>swe_calc_ut()</code> calls the C function <code>swe_calc_ut()</code>. A function with several results returns them in an array, e.g. <code>$r[0]</code> .. <code>$r[5]</code> of <code>swe_calc_ut()</code>; where the C function returns a status and an error text, the array holds them in <code>[\'rc\']</code> (negative: error) and <code>[\'serr\']</code>. Each function below lists its parameters and its result. The names are those of the PHP extension php-sweph, on which swisseph3 is based: a program written for php-sweph switches by loading <code>swisseph3.so</code> instead of <code>swephp.so</code>. The changes are listed in the <a href="https://github.com/aloistr/swisseph3-php#migration-from-php-sweph">README</a>.</p>' . "\n"
    . '<h3 id="installation">Installation</h3>' . "\n"
    . '<p>PHP 8.1 to 8.6, tested on Linux, Windows and macOS (Apple Silicon). With <a href="https://github.com/php/pie">PIE</a>, the PHP extension installer, which builds the extension on Linux and downloads the ready-built DLL on Windows:</p>' . "\n"
    . pre('pie install astrodienst/swisseph3') . "\n"
    . '<p>On Windows by hand: each <a href="https://github.com/aloistr/swisseph3-php/releases">release</a> has one ZIP file per PHP version, thread safety (nts, ts) and architecture (x86, x86_64), e.g. <code>php_swisseph3-v3.2.2-8.3-nts-vs16-x86_64.zip</code>; <code>php -v</code> shows which one fits. The ZIP holds the DLL under the same name, its debug symbols (<code>.pdb</code>) and <code>LICENSE</code>. Copy the DLL into the <code>ext</code> folder of PHP as <code>php_swisseph3.dll</code> and add <code>extension=swisseph3</code> to php.ini.</p>' . "\n"
    . '<p>On Linux by hand, from the source, with the PHP development tools (<code>phpize</code>, <code>php-config</code>) and a C compiler:</p>' . "\n"
    . pre("git clone https://github.com/aloistr/swisseph3-php.git\ncd swisseph3-php\nphpize\n./configure\nmake\nmake test\nsudo make install") . "\n"
    . '<p>Then load the extension in php.ini: <code>extension=swisseph3.so</code>.</p>' . "\n"
    . '<h3 id="links">Links</h3>' . "\n"
    . "<ul>\n"
    . '<li>Source: <a href="https://github.com/aloistr/swisseph3-php">github.com/aloistr/swisseph3-php</a></li>' . "\n"
    . '<li>Programmer\'s manual of the C library: <a href="https://www.astro.com/swisseph/swephprg3.htm">swephprg3</a>; general documentation: <a href="https://www.astro.com/swisseph/swisseph3.htm">swisseph3</a></li>' . "\n"
    . '<li>Questions and bug reports: Swiss Ephemeris mailing list, <a href="https://groups.io/g/swisseph">groups.io/g/swisseph</a></li>' . "\n"
    . "</ul>\n";
}

function bodies_table(): string
{
  return '<h3 id="bodies">Bodies</h3>' . "\n"
    . '<p>Built into the library, no files needed (1200 CE to 2400 CE):</p>' . "\n"
    . "<table>\n<tr><th>Bodies</th><th>Constants</th></tr>\n"
    . '<tr><td>Sun, Moon, Mercury .. Pluto</td><td><code>SE_SUN</code>, <code>SE_MOON</code>, <code>SE_MERCURY</code>, <code>SE_VENUS</code>, <code>SE_MARS</code>, <code>SE_JUPITER</code>, <code>SE_SATURN</code>, <code>SE_URANUS</code>, <code>SE_NEPTUNE</code>, <code>SE_PLUTO</code></td></tr>' . "\n"
    . '<tr><td>lunar nodes, lunar apogee</td><td><code>SE_MEAN_NODE</code>, <code>SE_TRUE_NODE</code>, <code>SE_MEAN_APOG</code></td></tr>' . "\n"
    . '<tr><td>asteroids</td><td><code>SE_CHIRON</code>, <code>SE_PHOLUS</code>, <code>SE_CERES</code>, <code>SE_PALLAS</code>, <code>SE_JUNO</code>, <code>SE_VESTA</code></td></tr>' . "\n"
    . "</table>\n"
    . '<p>The flags of <code>swe_calc_ut()</code> (<code>SEFLG_SPEED</code>, <code>SEFLG_EQUATORIAL</code>, <code>SEFLG_SIDEREAL</code>, <code>SEFLG_TOPOCTR</code>, ...) are listed under <a href="#constants">Constants</a> and in swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#planetary-positions-the-functions-swe_calc_ut-swe_calc-and-swe_calc_pctr">3</a>.</p>' . "\n";
}

function more(): string
{
  return '<h3 id="cusps">House cusp numbering</h3>' . "\n"
    . '<p>The house functions return the cusps as in C: <code>$h[\'cusps\'][1]</code> is the cusp of house 1, <code>$h[\'cusps\'][12]</code> that of house 12; <code>$h[\'cusps\'][0]</code> is not used (0). With the Gauquelin sectors (house system <code>\'G\'</code>) the array has 37 elements, the sectors 1 to 36. <code>$h[\'ascmc\']</code> holds the Ascendant (<code>$h[\'ascmc\'][SE_ASC]</code>), the MC (<code>SE_MC</code>), the ARMC, the vertex and other points (swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#swe_houses_ex-and-swe_houses_ex2">15.4</a>).</p>' . "\n"
    . '<h3 id="dates">Dates and times</h3>' . "\n"
    . '<p>The functions take a Julian day number, in one of two time scales:</p>' . "\n"
    . "<ul>\n"
    . '<li>Universal Time (UT, more exactly UT1): the functions with the suffix <code>_ut</code>, e.g. <code>swe_calc_ut()</code>, and <code>swe_houses()</code>. This is the time of a birth chart, converted from local time and UTC.</li>' . "\n"
    . '<li>Ephemeris Time (ET, Terrestrial Time TT): the functions without <code>_ut</code>, e.g. <code>swe_calc()</code>. ET = UT + Delta T (<code>swe_deltat()</code>, swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#delta-t-related-functions">10</a>).</li>' . "\n"
    . "</ul>\n"
    . '<p>From a civil date: <code>swe_utc_time_zone()</code> (local time to UTC), then <code>swe_utc_to_jd()</code> (UTC to ET and UT, with leap seconds), as in the chart example; or <code>swe_julday()</code> for a date and hour that are already in UT. Back to a date: <code>swe_revjul()</code>, <code>swe_jdut1_to_utc()</code>, <code>swe_jdet_to_utc()</code>.</p>' . "\n"
    . '<p>Dates before 15 October 1582 are usually given in the Julian calendar (<code>SE_JUL_CAL</code>), later dates in the Gregorian calendar (<code>SE_GREG_CAL</code>). Years are astronomical: 1 BCE is year 0, 2 BCE is year -1 (swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#a-note-on-year-numbering">9.5</a>).</p>' . "\n"
    . '<h3 id="ephemeris-files">Ephemeris files</h3>' . "\n"
    . '<p>The built-in data cover 1200 CE to 2400 CE, together with built-in copies of the fixed star file <code>sefstars.txt</code> and of <code>seorbel.txt</code> (fictitious bodies). For other dates, or for other asteroids, put the ephemeris files into a directory and call <code>swe_set_ephe_path()</code> with it. A file of the same name in the ephemeris path overrides the built-in data. If the environment variable <code>SE_EPHE_PATH</code> is set, the C library uses it instead (swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#swe_set_ephe_path">2.2</a>). The planetary files <code>sepl*.se3</code> cover 13000 BCE to 17000 CE; download: <a href="https://github.com/aloistr/swisseph3/tree/main/ephe">folder ephe of the Swiss Ephemeris 3 repository</a>.</p>' . "\n"
    . '<h3 id="processes">Settings and PHP processes</h3>' . "\n"
    . '<p>Settings such as <code>swe_set_ephe_path()</code>, <code>swe_set_sid_mode()</code> or <code>swe_set_topo()</code> stay in effect in the PHP process until they are changed. A PHP process (e.g. a PHP-FPM worker) serves many requests one after the other, so a request inherits the settings of the previous requests of the same process. Make all settings a script relies on in that script, or use a <a href="#contexts">context</a>, whose settings end with the object. In a thread-safe PHP (ZTS), the Swiss Ephemeris keeps its settings per thread.</p>' . "\n";
}

function numbered_asteroids(): string
{
  return '<h3 id="numbered-asteroids">Numbered asteroids, planetary moons and fictitious bodies</h3>' . "\n"
    . '<p>All other asteroids need an ephemeris file per asteroid (e.g. <code>se00433s.se1</code> for Eros, body number <code>SE_AST_OFFSET + 433</code> in <code>swe_calc_ut()</code>), which you download and put into the ephemeris path: general documentation swisseph3 <a href="https://www.astro.com/swisseph/swisseph3.htm#asteroids">2.3</a> and <a href="https://www.astro.com/swisseph/swisseph3.htm#which-asteroids-are-available">2.3.1</a>; programmer\'s manual swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#additional-asteroids-comets-interstellar-objects">3.2.1</a>. Planetary moons and the fictitious bodies (e.g. the Uranian planets) are described in swephprg3 <a href="https://www.astro.com/swisseph/swephprg3.htm#planetary-positions-the-functions-swe_calc_ut-swe_calc-and-swe_calc_pctr">3</a>.</p>' . "\n";
}

function constants_table(array $constants): string
{
  $s = '<p>Every constant of the C header <code>swephexp.h</code> whose name begins with <code>SE_</code>, <code>SEFLG_</code> or <code>SEMOD_</code> is a PHP constant with the same name, value and type (integer, float or string), in the order of the header. <code>SE_EPHE_PATH</code> is the default ephemeris path the extension was built with.</p>' . "\n";
  $s .= '<div class="wrap"><table class="const">' . "\n<tr><th>Name</th><th>Value in swephexp.h</th><th>Comment in swephexp.h</th></tr>\n";
  foreach ($constants as $name => [$value, $comment])
    $s .= '<tr><td><code>' . h($name) . '</code></td><td><code>' . h($value) . '</code></td><td>' . h($comment) . "</td></tr>\n";
  return $s . "</table></div>\n";
}

function license(): string
{
  return '<p>As the Swiss Ephemeris: dual license, either the GNU Affero General Public License (AGPL) or the Swiss Ephemeris Professional License. To use it under the Swiss Ephemeris Professional License, you must own such a license from Astrodienst AG. See the file <code>LICENSE</code>.</p>' . "\n"
    . '<p>PHP extension php-sweph: Copyright (c) 2007-2025 Joel Chen and Kevin DeCapite, with contributions by Alois Treindl and others. Modified by Astrodienst AG for Swiss Ephemeris 3, 2026. Swiss Ephemeris: Copyright (C) 2026 Astrodienst AG, Switzerland.</p>' . "\n"
    . '<p>swisseph3 is built on <a href="https://github.com/kevindecapite/php-sweph">php-sweph</a>, release 4.0.12. We thank Joel Chen, who wrote php-sweph, and Kevin DeCapite, who maintains it.</p>' . "\n";
}

// contents list of sections: [id, heading, subsections [[id, heading]]];
// $file: the page they are on ('' for the current page)
function contents_list(array $sections, string $file = ''): string
{
  $s = '';
  foreach ($sections as $sec) {
    $s .= '<li><a href="' . $file . '#' . $sec[0] . '">' . h($sec[1]) . '</a>';
    if (!empty($sec[3])) {
      $s .= "<ul>\n";
      foreach ($sec[3] as [$sid, $shead])
        $s .= '<li><a href="' . $file . '#' . $sid . '">' . h($shead) . "</a></li>\n";
      $s .= '</ul>';
    }
    $s .= "</li>\n";
  }
  return $s;
}

// one page of the documentation: the bar, the navigation between the pages,
// the contents (on the start page: of all pages), the sections; every
// heading h2 .. h4 has an "up" button to the contents
function page(array $pages, int $n, string $bar): string
{
  [$file, $ptitle, $sections] = $pages[$n];
  $title = 'PHP swisseph3 - ' . $ptitle;
  $nav = [];
  foreach ($pages as $i => $p) {
    $label = $i == 0 ? 'Start page' : $p[1];
    $nav[] = $i == $n ? '<b>' . h($label) . '</b>' : '<a href="' . $p[0] . '">' . h($label) . '</a>';
  }
  $index = contents_list($sections);
  if ($n == 0)
    foreach (array_slice($pages, 1) as $p)
      $index .= '<li><a href="' . $p[0] . '">' . h($p[1]) . ' (page)</a>' . "<ul>\n" . contents_list($p[2], $p[0]) . "</ul></li>\n";
  $body = '';
  foreach ($sections as $sec)
    $body .= '<h2 id="' . $sec[0] . '">' . h($sec[1]) . "</h2>\n" . $sec[2];
  $body = preg_replace('{<(h[2-4]) id="([^"]+)">}', '<$1 id="$2"><a class="up" href="#contents" title="up to the contents of this page">up</a>', $body);
  $nav = implode(' &nbsp;|&nbsp; ', $nav);
  return <<<EOT
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{$title}</title>
<style>
.se3-bar{box-sizing:border-box;display:flex;flex-wrap:wrap;justify-content:space-between;gap:4px 16px;padding:6px 14px;background:#2b4a6f;color:#fff;font:600 15px sans-serif;}
.se3-bar a{color:#fff;text-decoration:underline;font-weight:400;}
body{margin:0;font:16px/1.45 sans-serif;color:#222;background:#fff;}
.se3-page{max-width:60em;margin:0 auto;padding:0 16px 40px;}
p.nav{font-size:15px;margin:10px 0 0;padding:6px 0;border-bottom:1px solid #ccc;}
pre{background:#f4f4f4;border:1px solid #ddd;padding:8px 10px;overflow-x:auto;font-size:14px;line-height:1.35;}
pre.sig{background:#eef3f8;border-color:#c5d3e2;font-weight:600;}
code{font-size:95%;}
h1{font-size:1.6em;margin:0.6em 0 0.4em;}
h2{font-size:1.4em;border-bottom:2px solid #2b4a6f;padding-bottom:3px;margin-top:1.8em;}
h3{font-size:1.15em;margin-top:1.6em;}
h4{font-size:1.05em;margin-top:1.6em;}
a.up{float:right;margin-left:0.5em;padding:0 7px;border:1px solid #2b4a6f;border-radius:3px;font:400 13px/1.6 sans-serif;color:#2b4a6f;text-decoration:none;}
a.up:hover{background:#2b4a6f;color:#fff;}
p.ref{font-size:15px;color:#444;margin:4px 0;}
p.label{font-weight:600;margin:10px 0 2px;}
table{border-collapse:collapse;margin:8px 0;}
th,td{border:1px solid #ccc;padding:3px 6px;text-align:left;vertical-align:top;font-size:15px;}
.wrap{overflow-x:auto;}
ul#index{font-size:15px;margin:6px 0 12px;padding-left:1.2em;}
ul#index ul{columns:2 18em;}
ul#methods{columns:3 12em;font-size:15px;}
ul#index li,ul#methods li{break-inside:avoid;}
.se3-page p,.se3-page li,.se3-page h2,.se3-page h3,.se3-page h4{overflow-wrap:anywhere;}
</style>
</head>
<body>
<div class="se3-bar"><span>{$bar}</span><a href="/swisseph/bindings/">All Swiss Ephemeris bindings</a></div>
<div class="se3-page">
<p class="nav">{$nav}</p>
<h1>{$title}</h1>
<div id="contents"><p class="label">Contents</p>
<ul id="index">
{$index}</ul></div>
{$body}</div>
</body>
</html>

EOT;
}
