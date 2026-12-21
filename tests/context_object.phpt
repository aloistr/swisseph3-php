--TEST--
Swisseph3\Context: constructor, close(), no clone, no serialization, no dynamic properties, errors as the functions
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--ENV--
SE_EPHE_PATH=
--FILE--
<?php
use Swisseph3\Context;
function show($what, $f)
{
  try {
    $f();
    echo "$what: no exception\n";
  } catch (Throwable $e) {
    echo "$what: ", get_class($e), ': ', $e->getMessage(), "\n";
  }
}
$ctx = new Context(__DIR__);
// the ephemeris path of the constructor: no file for 763 CE in it
$x = $ctx->calc_ut(2000000, SE_SUN, 0);
var_dump($x['rc'], strpos($x['serr'], __DIR__) !== false);
// without argument: the default path; the built-in data for 1200 - 2400 CE
$def = new Context();
var_dump(round($def->calc_ut(2451545.0, SE_SUN, 0)[0], 7));
show('clone', function () use ($ctx) { return clone $ctx; });
show('serialize', function () use ($ctx) { return serialize($ctx); });
show('dynamic property', function () use ($ctx) { $ctx->x = 1; });
show('second __construct', function () use ($ctx) { $ctx->__construct(); });
show('without constructor', function () {
  return (new ReflectionClass('Swisseph3\Context'))->newInstanceWithoutConstructor();
});
show('wrong argument count', function () use ($ctx) { return $ctx->calc_ut(2451545.0); });
show('wrong argument type', function () use ($ctx) { return $ctx->calc_ut('x', SE_SUN, 0); });
// close() frees the data of the context; after set_ephe_path() it is used again
var_dump($ctx->close());
$ctx->set_ephe_path(__DIR__);
var_dump(round($ctx->calc_ut(2451545.0, SE_SUN, 0)[0], 7));
?>
--EXPECT--
int(-1)
bool(true)
float(280.3689185)
clone: Error: Trying to clone an uncloneable object of class Swisseph3\Context
serialize: Exception: Serialization of 'Swisseph3\Context' is not allowed
dynamic property: Error: Cannot create dynamic property Swisseph3\Context::$x
second __construct: Error: Swisseph3\Context is already initialized
without constructor: ReflectionException: Class Swisseph3\Context is an internal class marked as final that cannot be instantiated without invoking its constructor
wrong argument count: ArgumentCountError: Wrong parameter count for Swisseph3\Context::calc_ut()
wrong argument type: TypeError: Swisseph3\Context::calc_ut(): Argument #1 ($tjd_et) must be of type float, string given
NULL
float(280.3689185)
