<?php
// Helpers for the tests with reference values of setest (setest_values.php).
// Same comparison and tolerances as the tests of pyswisseph3
// (tests/helpers.py there).
// 3e-8 is 0.1 milliarcsecond in degrees, the tolerance of setest for angles.
// The extension calls the same library, so the values agree much better;
// larger values (Julian days) are compared relative to their size.
const ABS_TOL = 3e-8;
const REL_TOL = 1e-12;
// Values the library computes at a maximum it has searched (local eclipses
// and occultations) change by up to 1.4e-6 (solar eclipse) and 3.1e-5
// (occultation) when the maximum moves by 1e-9 days (pyswisseph3).
const ATTR_AT_MAX_TOL = 5e-5;
// Speeds from numerical differences (osculating nodes and apsides).
const NUM_SPEED_TOL = 1e-7;

// the reference values of setest, by test case name
function setest_values()
{
  static $v = null;
  if ($v === null)
    $v = require __DIR__ . '/setest_values.php';
  return $v;
}

// Collects the failures of one test case and prints one line at the end.
class SetestCase
{
  public $name;
  public $n = 0;
  public $fails = [];
  public $label = '';

  function __construct($name)
  {
    $this->name = $name;
  }

  // begin an iteration; $label names its inputs in failure messages
  function begin($label)
  {
    $this->n++;
    $this->label = $label;
  }

  // numbers (or arrays of numbers) within tolerance, as math.isclose
  function close($what, $actual, $expected, $abs_tol = ABS_TOL)
  {
    if (is_array($expected)) {
      if (!is_array($actual)) {
        $this->fail($what, $actual, $expected);
        return;
      }
      foreach (array_values($expected) as $i => $e)
        $this->close($what . "[$i]", $actual[$i] ?? null, $e, $abs_tol);
      return;
    }
    if (!is_int($actual) && !is_float($actual)) {
      $this->fail($what, $actual, $expected);
      return;
    }
    $diff = abs($actual - $expected);
    if (!($diff <= max(REL_TOL * max(abs($actual), abs($expected)), $abs_tol)))
      $this->fail($what, $actual, $expected);
  }

  // exact equality (integers, strings)
  function equal($what, $actual, $expected)
  {
    if ($actual !== $expected)
      $this->fail($what, $actual, $expected);
  }

  function fail($what, $actual, $expected)
  {
    $this->fails[] = sprintf('%s %s: %s %s: got %s, expected %s', $this->name, $this->label, $what,
      is_numeric($actual) && is_numeric($expected) ? sprintf('(difference %.3g)', $actual - $expected) : '',
      var_export($actual, true), var_export($expected, true));
  }

  // one line "NAME: n ok", or the failures
  function report()
  {
    if (!$this->fails) {
      printf("%s: %d ok\n", $this->name, $this->n);
      return;
    }
    foreach ($this->fails as $f)
      echo "FAIL $f\n";
  }
}

// settings back to the defaults after each iteration (as tearDown of
// pyswisseph3)
function reset_settings()
{
  swe_set_sid_mode(SE_SIDM_FAGAN_BRADLEY, 0, 0);
  swe_set_tid_acc(SE_TIDAL_AUTOMATIC);
  swe_set_delta_t_userdef(SE_DELTAT_AUTOMATIC);
  swe_set_topo(0, 0, 0);
  swe_set_lapse_rate(0.0065);
}

// Runs $fn($case, $t) for every iteration of the test case $name.
function run_cases($name, $fn, $label_keys)
{
  $t = new SetestCase($name);
  foreach (setest_values()[$name] as $case) {
    $label = [];
    foreach ($label_keys as $k)
      $label[] = "$k=" . var_export($case[$k] ?? null, true);
    $t->begin(implode(' ', $label));
    $fn($case, $t);
    reset_settings();
  }
  $t->report();
}

// ephemeris path without files: the data built into the library
swe_set_ephe_path(__DIR__);
