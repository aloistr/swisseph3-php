--TEST--
Swisseph3\Context: a method for every function that uses the state of the library, with the parameters of the function
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// the 28 functions without state (manual swephprg3 20.2): no methods
$stateless = ['swe_julday', 'swe_revjul', 'swe_date_conversion', 'swe_utc_time_zone',
  'swe_day_of_week', 'swe_degnorm', 'swe_radnorm', 'swe_deg_midp', 'swe_rad_midp',
  'swe_difdegn', 'swe_difdeg2n', 'swe_difrad2n', 'swe_csnorm', 'swe_difcsn', 'swe_difcs2n',
  'swe_csroundsec', 'swe_d2l', 'swe_cs2timestr', 'swe_cs2lonlatstr', 'swe_cs2degstr',
  'swe_cotrans', 'swe_cotrans_sp', 'swe_refrac', 'swe_refrac_extended', 'swe_house_name',
  'swe_get_ayanamsa_name', 'swe_version', 'swe_get_library_path'];
$funcs = get_extension_funcs('swisseph3');
$rc = new ReflectionClass('Swisseph3\Context');
$methods = [];
foreach ($rc->getMethods() as $m)
  if ($m->name != '__construct')
    $methods[] = $m->name;
sort($methods);
$stateful = [];
foreach (array_diff($funcs, $stateless) as $f)
  $stateful[] = substr($f, 4);
sort($stateful);
var_dump(count($funcs), count(array_intersect($stateless, $funcs)), count($methods));
var_dump($methods === $stateful, $rc->isFinal());
// parameters (name, type, optional, default) and return type as the function
function signature($r)
{
  $s = [];
  foreach ($r->getParameters() as $p)
    $s[] = [$p->getName(), (string)$p->getType(), $p->isOptional(),
      $p->isDefaultValueAvailable() ? var_export($p->getDefaultValue(), true) : null];
  return [$s, (string)$r->getReturnType()];
}
$differ = [];
foreach ($methods as $m)
  if (signature(new ReflectionFunction("swe_$m")) !== signature($rc->getMethod($m)))
    $differ[] = $m;
echo $differ ? 'differ: ' . implode(' ', $differ) . "\n" : "same signatures\n";
?>
--EXPECT--
int(103)
int(28)
int(75)
bool(true)
bool(true)
same signatures
