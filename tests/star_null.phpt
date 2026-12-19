--TEST--
Star names: null is accepted in every star parameter (?string), with the result of ''; also in the methods of Swisseph3\Context
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// '' and null mean no star (a planet, or for swe_fixstar*() the error
// "star name empty"). Until 19 Dec 2026 null gave "Deprecated: Passing null
// to parameter" (PHP 8.1 and later).
error_reporting(E_ALL);
swe_set_ephe_path(__DIR__);
$ctx = new Swisseph3\Context(__DIR__);
$jd = 2451545.0;
// name => arguments, with the star name as STAR
$calls = [
  'fixstar' => ['STAR', $jd, 0],
  'fixstar2' => ['STAR', $jd, 0],
  'fixstar_ut' => ['STAR', $jd, 0],
  'fixstar2_ut' => ['STAR', $jd, 0],
  'fixstar_mag' => ['STAR'],
  'fixstar2_mag' => ['STAR'],
  'gauquelin_sector' => [$jd, SE_MARS, 'STAR', 0, 0, 8.55, 47.38, 400, 1013.25, 15],
  'lun_occult_where' => [2454531.296, SE_VENUS, 'STAR', 0],
  'lun_occult_when_loc' => [2454466.5, SE_VENUS, 'STAR', 0, 12.1, 49.0, 330, 0],
  'lun_occult_when_glob' => [2454466.5, SE_VENUS, 'STAR', 0, 0, 0],
  'rise_trans' => [$jd, SE_SUN, 'STAR', 0, SE_CALC_RISE, 8.55, 47.38, 400, 1013.25, 15],
  'rise_trans_true_hor' => [$jd, SE_SUN, 'STAR', 0, SE_CALC_SET, 8.55, 47.38, 400, 1013.25, 15, 0.5],
];
function with_star($args, $star)
{
  return array_map(function ($a) use ($star) { return $a === 'STAR' ? $star : $a; }, $args);
}
foreach ($calls as $m => $args) {
  $empty = var_export(("swe_$m")(...with_star($args, '')), true);
  $null = var_export(("swe_$m")(...with_star($args, null)), true);
  $method = var_export($ctx->$m(...with_star($args, null)), true);
  echo $m, ': ', $null === $empty && $method === $empty ? 'null = empty' : 'differ', "\n";
}
// the parameters are declared nullable
foreach (array_keys($calls) as $m) {
  $p = (new ReflectionFunction("swe_$m"))->getParameters();
  foreach ($p as $q)
    if (strpos($q->getName(), 'star') === 0 && !$q->allowsNull())
      echo "swe_$m: \${$q->getName()} not nullable\n";
}
echo "done\n";
?>
--EXPECT--
fixstar: null = empty
fixstar2: null = empty
fixstar_ut: null = empty
fixstar2_ut: null = empty
fixstar_mag: null = empty
fixstar2_mag: null = empty
gauquelin_sector: null = empty
lun_occult_where: null = empty
lun_occult_when_loc: null = empty
lun_occult_when_glob: null = empty
rise_trans: null = empty
rise_trans_true_hor: null = empty
done
