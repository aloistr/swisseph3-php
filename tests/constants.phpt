--TEST--
Constants: every macro of swephexp.h (SE_*, SEFLG_*, SEMOD_*) is a PHP constant with its C type
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// the names and types of the generated registration (tools/gen_constants.php)
$h = file_get_contents(__DIR__ . '/../swisseph3_constants.h');
preg_match_all('/SWISSEPH3_REGISTER_CONSTANT\(zend_register_(long|double|string)_constant, ([A-Z0-9_]+)\);/', $h, $m);
$names = $m[2];
$missing = array_filter($names, function ($n) { return !defined($n); });
echo count($names) > 300 ? "more than 300 names\n" : "too few names\n";
echo $missing ? 'missing: ' . implode(' ', $missing) . "\n" : "all defined\n";
// the extension registers no other constants
$all = array_keys(get_defined_constants(true)['swisseph3']);
echo count($all) == count($names) ? "no others\n" : "others: " . implode(' ', array_diff($all, $names)) . "\n";
// the PHP type of each constant is the type of its registration function
$want = ['long' => 'integer', 'double' => 'double', 'string' => 'string'];
$wrong = [];
foreach ($names as $i => $n)
  if (defined($n) && gettype(constant($n)) !== $want[$m[1][$i]])
    $wrong[] = $n;
echo $wrong ? 'wrong type: ' . implode(' ', $wrong) . "\n" : "types as registered\n";
// integer, double, string and expression macros, with their C values
var_dump(SE_SUN, SEFLG_SPEED, SEFLG_ASTROMETRIC === (SEFLG_NOABERR | SEFLG_NOGDEFL));
var_dump(SE_DELTAT_AUTOMATIC, SE_TIDAL_DE441, SE_TIDAL_AUTOMATIC, SE_AUNIT_TO_KM);
var_dump(SE_FNAME_DE441, SE_STARFILE, SEMOD_PREC_VONDRAK_OWEN, SE_ECL_ALLTYPES_SOLAR);
var_dump(is_string(SE_EPHE_PATH));
?>
--EXPECT--
more than 300 names
all defined
no others
types as registered
int(0)
int(256)
bool(true)
float(-1.0E-10)
float(-25.936)
int(999999)
float(149597870.7)
string(9) "de441.eph"
string(12) "sefstars.txt"
int(12)
int(63)
bool(true)
