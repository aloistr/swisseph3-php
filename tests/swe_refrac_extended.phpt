--TEST--
swe_refrac_extended(): the return value is the converted altitude (a double)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// true altitude 0.5 deg -> apparent altitude: rc = retflag = dret[1]
$r = swe_refrac_extended(0.5, 0, 1013.25, 15, 0.0065, SE_TRUE_TO_APP);
var_dump(is_float($r['rc']), $r['rc'] === $r['retflag'], $r['rc'] === $r[1], round($r['rc'], 6));
// and back: apparent -> true altitude: rc = dret[0], about 0.5
$b = swe_refrac_extended($r[1], 0, 1013.25, 15, 0.0065, SE_APP_TO_TRUE);
var_dump($b['rc'] === $b[0], round($b['rc'], 6));
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
float(0.908647)
bool(true)
float(0.5)
