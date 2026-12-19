<?php
// Write tests/setest/setest_values.php: reference values for the swisseph3
// tests, taken from the expectation file t.exp of setest, the test program
// of Swiss Ephemeris 3 (setest/ in the SE3 sources; developed in cooperation
// with Ruediger Plantiko, by Dieter Koch; maintained by Alois Treindl since
// July 2021).
//
// usage: php tools/make_setest_values.php <path of t.exp> [<output file>]
//
// Port of tests/reference/make_setest_values.py of pyswisseph3, with the
// same selection, so that both bindings test the same iterations:
// only the table suites 1 - 17 of setest (inputs and results of a call);
// only dates 1200 - 2400 CE (the data compiled into the library), the Swiss
// Ephemeris (no JPL file, no Moshier flag), no asteroid files, house systems
// P, K, E and W; a few iterations per test case. Test cases that test an
// order of calls are left out.
// range of the built-in data (sepl_12.se3, sepl_18.se3): 1200-01-01 (Julian
// calendar) to 2400-01-10
const JD_MIN = 2159357.5;
const JD_MAX = 2597651.0;
const HOUSE_SYSTEMS = [80, 75, 69, 87];   // ord('P'), ord('K'), ord('E'), ord('W')
const FICT_OFFSET = 40;                   // SE_FICT_OFFSET in swephexp.h
const JD_KEYS = ['jd', 'tjd_lmt', 'tjd_lat'];
// [suite, case] => [name in setest_values.php, number of iterations, key that
// the iterations should differ in, if possible]
const CASES = [
  [1, 1, 'CALC', 4, 'ipl'],
  [1, 2, 'CALC_UT', 2, 'ipl'],
  [1, 3, 'CALC_TOPO', 3, 'ipl'],
  [1, 5, 'CALC_PCTR', 3, 'ipl'],
  [2, 1, 'FIXSTAR', 2, 'star'],
  [2, 3, 'FIXSTAR_MAG', 1, null],
  [2, 6, 'FIXSTAR2', 2, 'star'],
  [3, 1, 'PLANET_NAME', 4, 'ipl'],
  [3, 2, 'AYANAMSA_NAME', 3, 'sid_mode'],
  [4, 1, 'CALC_SIDEREAL', 3, 'sid_mode'],
  [4, 2, 'AYANAMSA_EX', 3, 'sid_mode'],
  [4, 3, 'AYANAMSA', 3, 'sid_mode'],
  [5, 1, 'JULDAY', 3, null],
  [5, 2, 'REVJUL', 2, null],
  [5, 3, 'DELTAT', 3, 'iephe'],
  [5, 4, 'TIME_EQU', 1, null],
  [5, 5, 'LMT_TO_LAT', 1, null],
  [5, 6, 'LAT_TO_LMT', 1, null],
  [6, 1, 'HOUSES', 4, 'ihsy'],
  [6, 2, 'HOUSES_EX', 4, 'ihsy'],
  [6, 3, 'HOUSES_EX_SIDEREAL', 4, 'ihsy'],
  [6, 4, 'HOUSES_ARMC', 4, 'ihsy'],
  [6, 5, 'HOUSE_NAME', 4, 'ihsy'],
  [6, 6, 'HOUSE_POS', 4, 'ihsy'],
  [6, 8, 'HOUSES_EX2', 4, 'ihsy'],
  [6, 9, 'HOUSES_ARMC_EX2', 4, 'ihsy'],
  [7, 1, 'NOD_APS', 3, 'method'],
  [7, 2, 'NOD_APS_UT', 2, 'method'],
  [7, 3, 'ORBITAL_ELEMENTS', 3, 'ipl'],
  [7, 4, 'ORBIT_DISTANCES', 3, 'ipl'],
  [8, 1, 'SOL_ECLIPSE_WHEN_GLOB', 3, 'ifltype'],
  [8, 2, 'SOL_ECLIPSE_WHERE', 1, null],
  [8, 3, 'SOL_ECLIPSE_WHEN_LOC', 2, 'backward'],
  [8, 4, 'SOL_ECLIPSE_HOW', 1, null],
  [8, 5, 'LUN_OCCULT_WHEN_GLOB', 3, 'ipl'],
  [8, 6, 'LUN_OCCULT_WHERE', 1, null],
  [8, 7, 'LUN_OCCULT_WHEN_LOC', 3, 'ipl'],
  [8, 8, 'LUN_ECLIPSE_WHEN', 3, 'ifltype'],
  [8, 9, 'LUN_ECLIPSE_WHEN_LOC', 2, 'backward'],
  [8, 10, 'LUN_ECLIPSE_HOW', 1, null],
  [9, 1, 'RISE_TRANS', 3, 'ifltype'],
  [9, 2, 'RISE_TRANS_TRUE_HOR', 3, 'ifltype'],
  [9, 3, 'HELIACAL_UT', 1, null],
  [9, 4, 'HELIACAL_PHENO_UT', 1, null],
  [9, 5, 'VIS_LIMIT_MAG', 1, null],
  [10, 1, 'SOLCROSS', 2, null],
  [10, 2, 'SOLCROSS_UT', 2, null],
  [10, 3, 'MOONCROSS', 2, null],
  [10, 4, 'MOONCROSS_UT', 2, null],
  [10, 5, 'MOONCROSS_NODE', 2, null],
  [10, 6, 'MOONCROSS_NODE_UT', 2, null],
  [10, 7, 'HELIO_CROSS', 3, 'ipl'],
  [10, 8, 'HELIO_CROSS_UT', 3, 'ipl'],
  [11, 1, 'PHENO', 3, 'ipl'],
  [11, 2, 'PHENO_UT', 3, 'ipl'],
  [11, 3, 'AZALT_ECL', 2, null],
  [11, 4, 'AZALT_EQU', 2, null],
  [11, 5, 'REFRAC', 2, 'calc_flag'],
  [11, 6, 'REFRAC_EXTENDED', 2, 'calc_flag'],
  [11, 7, 'COTRANS', 2, null],
  [11, 8, 'COTRANS_SP', 2, null],
  [12, 1, 'UTC_TO_JD', 3, 'rc'],
  [12, 2, 'UTC_TIME_ZONE', 2, null],
  [12, 3, 'DATE_CONVERSION', 3, 'rc'],
  [12, 4, 'DAY_OF_WEEK', 2, null],
  [13, 1, 'DELTAT_EX', 2, null],
  [13, 2, 'TID_ACC', 2, null],
  [13, 3, 'DELTA_T_USERDEF', 2, null],
  [13, 5, 'SIDTIME', 2, null],
  [14, 1, 'DEGNORM', 2, null],
  [14, 2, 'DIFDEG', 2, null],
  [14, 3, 'CENTISEC', 2, null],
  [14, 4, 'SPLIT_DEG', 4, 'roundflag'],
  [14, 5, 'CS2STR', 2, null],
  [16, 1, 'FIXSTAR2_MAG', 2, 'rc'],
  [16, 2, 'LAPSE_RATE', 2, null],
  [17, 1, 'HOUSES_POLAR', 4, 'ihsy'],
];
// test cases of functions that use no ephemeris data: any date
const ANY_DATE = ['3.1', '3.2', '5.1', '5.2', '12.1', '12.2', '12.3', '12.4',
  '14.1', '14.2', '14.3', '14.4', '14.5', '11.5', '11.6', '11.7', '11.8'];

// Iterations of t.exp as arrays; values as strings, comments removed.
// Returns [iterations, descriptions]; every iteration has '_id' "suite.case".
// Only the iterations of the test cases in $wanted are kept (t.exp is large).
function parse_texp($path, $wanted)
{
  $its = [];
  $descr = [];
  $suite = $case = null;
  $cur = null;
  $fh = fopen($path, 'r');
  if ($fh === false) {
    fwrite(STDERR, "cannot open $path\n");
    exit(1);
  }
  while (($line = fgets($fh)) !== false) {
    $s = trim($line);
    if ($s === '' || $s[0] === '#')
      continue;
    $ind = strlen($line) - strlen(ltrim($line, ' '));
    if ($s === 'TESTSUITE' || $s === 'TESTCASE') {
      $cur = null;
      continue;
    }
    if ($s === 'ITERATION') {
      $cur = null;
      if (isset($wanted["$suite.$case"])) {
        $its[] = ['_id' => "$suite.$case"];
        $cur = count($its) - 1;
      }
      continue;
    }
    if (!preg_match('/^([^:]+):\s?(.*)$/s', $s, $m))
      continue;
    $k = trim($m[1]);
    $v = $m[2];
    // a comment starts with whitespace and '#'
    $v = (strpos($v, ' #') !== false) ? trim(preg_split('/\s+#/', $v, 2)[0]) : trim($v);
    if ($ind == 2 && $k === 'section-id')
      $suite = (int) $v;
    elseif ($ind == 4 && $k === 'section-id')
      $case = (int) $v;
    elseif ($ind == 4 && $k === 'section-descr')
      $descr["$suite.$case"] = $v;
    elseif ($cur !== null && $ind >= 6 && $k !== 'section-id')
      $its[$cur][$k] = $v;
  }
  fclose($fh);
  return [$its, $descr];
}

// int, float or string of a t.exp value
function texp_value($s)
{
  if (preg_match('/^-?\d+$/', $s))
    return (int) $s;
  if (preg_match('/^-?(\d+\.\d*|\.\d+|\d+)([eE][-+]?\d+)?$/', $s))
    return (float) $s;
  if (preg_match('/^(-?)(nan|inf)$/', $s, $m))
    return $m[2] === 'nan' ? NAN : ($m[1] === '-' ? -INF : INF);
  return $s;
}

// Join the array elements x[0], x[1] ... into one array 'x'.
function combine($it)
{
  $out = [];
  $arrays = [];
  foreach ($it as $k => $v) {
    if ($k === '_id' || $k === 'initialize')
      continue;
    if (preg_match('/^(\w+)\[(\d+)\]$/', $k, $m))
      $arrays[$m[1]][(int) $m[2]] = texp_value($v);
    else
      $out[$k] = texp_value($v);
  }
  foreach ($arrays as $name => $d) {
    ksort($d);
    $out[$name] = array_values($d);
  }
  return $out;
}

// true if the iteration runs with the compiled-in data alone
function usable($it, $any_date)
{
  if (!$any_date) {
    foreach (JD_KEYS as $k) {
      if (array_key_exists($k, $it) && !(JD_MIN <= $it[$k] && $it[$k] <= JD_MAX))
        return false;
    }
  }
  if (!in_array($it['iephe'] ?? 2, [0, 2], true))
    return false;
  foreach (['ipl', 'iplctr'] as $k) {
    $ipl = $it[$k] ?? 0;
    // fictitious bodies (seorbel.txt), planetary moons, asteroid files
    if (is_int($ipl) && $ipl >= FICT_OFFSET)
      return false;
  }
  if (array_key_exists('ihsy', $it) && !in_array($it['ihsy'], HOUSE_SYSTEMS, true))
    return false;
  return true;
}

// round half to even, as round() of Python 3
function py_round($x)
{
  $r = round($x);
  if (abs($x - floor($x) - 0.5) < 1e-12)
    $r = (fmod(floor($x), 2) == 0) ? floor($x) : floor($x) + 1;
  return (int) $r;
}

// n iterations spread over the list, different in key if possible
function choose($its, $n, $key)
{
  $picked = [];
  if ($key !== null) {
    $seen = [];
    foreach ($its as $it) {
      $kv = var_export($it[$key] ?? null, true);
      if (!isset($seen[$kv])) {
        $seen[$kv] = true;
        $picked[] = $it;
      }
    }
  }
  if (count($picked) < $n) {
    $step = max(1, intdiv(count($its), $n));
    for ($i = 0; $i < count($its); $i += $step) {
      if (!in_array($its[$i], $picked, false))
        $picked[] = $its[$i];
    }
  }
  if (count($picked) > $n) {
    $idx = [0];
    if ($n > 1) {
      $idx = [];
      for ($i = 0; $i < $n; $i++)
        $idx[] = py_round($i * (count($picked) - 1) / ($n - 1));
    }
    $idx = array_unique($idx);
    sort($idx);
    $sel = [];
    foreach ($idx as $i)
      $sel[] = $picked[$i];
    $picked = $sel;
  }
  return $picked;
}

function main($argv)
{
  if (count($argv) < 2) {
    fwrite(STDERR, "usage: php {$argv[0]} <path of t.exp> [<output file>]\n");
    exit(2);
  }
  $texp = $argv[1];
  $out = $argv[2] ?? 'tests/setest/setest_values.php';
  $wanted = [];
  foreach (CASES as [$suite, $case])
    $wanted["$suite.$case"] = true;
  [$its, $descr] = parse_texp($texp, $wanted);
  $header = [];
  $fh = fopen($texp, 'r');
  while (($line = fgets($fh)) !== false) {
    if (strncmp($line, 'TESTSUITE', 9) == 0)
      break;
    if (preg_match('/^(swisseph-version|localtime): (.*)$/', rtrim($line), $m))
      $header[$m[1]] = trim($m[2]);
  }
  fclose($fh);
  $lines = [
    '<?php',
    '// Reference values for the swisseph3 tests, generated by',
    '// tools/make_setest_values.php from t.exp of setest, the test',
    '// program of Swiss Ephemeris 3 (developed in cooperation with Ruediger',
    '// Plantiko, by Dieter Koch; maintained by Alois Treindl since July 2021).',
    sprintf('// t.exp: Swiss Ephemeris %s, made %s.', $header['swisseph-version'] ?? '?', $header['localtime'] ?? '?'),
    '// Do not edit; run the script again after a new t.exp.',
    'return [',
  ];
  $ncases = 0;
  $nits = 0;
  foreach (CASES as [$suite, $case, $name, $n, $key]) {
    $id = "$suite.$case";
    $sel = [];
    foreach ($its as $it) {
      if ($it['_id'] === $id) {
        $c = combine($it);
        if (usable($c, in_array($id, ANY_DATE, true)))
          $sel[] = $c;
      }
    }
    $sel = choose($sel, $n, $key);
    if (!$sel) {
      fwrite(STDERR, "no usable iteration for $id\n");
      exit(1);
    }
    $lines[] = sprintf('  // setest %s: %s', $id, $descr[$id] ?? '');
    $lines[] = sprintf("  '%s' => [", $name);
    foreach ($sel as $it)
      $lines[] = '    ' . preg_replace('/\s+/', ' ', var_export($it, true)) . ',';
    $lines[] = '  ],';
    $ncases++;
    $nits += count($sel);
  }
  $lines[] = '];';
  file_put_contents($out, implode("\n", $lines) . "\n");
  printf("%s: %d test cases, %d iterations\n", $out, $ncases, $nits);
}

ini_set('serialize_precision', '-1');
main($argv);
