# swisseph3

PHP extension for the Swiss Ephemeris 3 C library of Astrodienst AG,
version 3.02.00.

Based on [php-sweph](https://github.com/kevindecapite/php-sweph), the PHP
extension for the earlier Swiss Ephemeris, written by Joel Chen and
maintained by Kevin DeCapite; the PHP functions and constants have the
same names.

The Swiss Ephemeris computes the positions of the planets and the houses
for astrological charts. Its ephemeris is based on the JPL ephemeris
DE441.

Documentation of this extension:
<https://www.astro.com/swisseph/bindings/php/>.
Documentation of the C library (programmer's manual):
<https://www.astro.com/swisseph/swephprg3.htm>.
All Swiss Ephemeris bindings: <https://www.astro.com/swisseph/bindings/>

## A chart: planets and houses

Geocentric, tropical positions and Placidus houses:

```php
<?php
$jd = swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL);   // 1 Jan 2000, 12:00 UT
$sun = swe_calc_ut($jd, SE_SUN, SEFLG_SWIEPH | SEFLG_SPEED);
printf("Sun %.7f\n", $sun[0]);                     // 280.3689185
$h = swe_houses($jd, 47.38, 8.55, 'P');            // Placidus, Zurich
printf("Ascendant %.7f\n", $h['ascmc'][SE_ASC]);   // 36.8082245
printf("house 2 %.7f\n", $h['cusps'][2]);          // 67.7823310
```

- `swe_calc_ut($jd, $body, $flags)` returns an array: `[0]` longitude,
  `[1]` latitude, `[2]` distance in AU, `[3]` speed in longitude in
  degrees per day (negative: retrograde), `[4]`, `[5]` the other speeds;
  `['rc']` the return flag of the C function (negative: error) and
  `['serr']` the error text. `SEFLG_SPEED` is needed for the speeds.
- `swe_houses($jd, $latitude, $longitude, $system)` returns `['cusps']`
  and `['ascmc']`. `cusps[1]` is house 1 .. `cusps[12]` house 12, as in
  the C library; `cusps[0]` is 0. `ascmc[SE_ASC]` is the Ascendant,
  `ascmc[SE_MC]` the MC. The house system is one letter: 'P' Placidus,
  'K' Koch, 'W' whole sign, 'E' equal, ...
- `swe_julday($year, $month, $day, $hour, SE_GREG_CAL)` takes the time
  in UT (Universal Time).

No ephemeris files are needed for this: the data for 1200 CE to 2400 CE
are built into the library.

## Planets and asteroids

Built into the library, no files needed (1200 CE to 2400 CE):

| Bodies | Constants |
|---|---|
| Sun, Moon, Mercury .. Pluto | `SE_SUN`, `SE_MOON`, `SE_MERCURY`, `SE_VENUS`, `SE_MARS`, `SE_JUPITER`, `SE_SATURN`, `SE_URANUS`, `SE_NEPTUNE`, `SE_PLUTO` |
| lunar nodes, lunar apogee | `SE_MEAN_NODE`, `SE_TRUE_NODE`, `SE_MEAN_APOG` |
| asteroids | `SE_CHIRON`, `SE_PHOLUS`, `SE_CERES`, `SE_PALLAS`, `SE_JUNO`, `SE_VESTA` |

All other asteroids need an ephemeris file per asteroid (e.g.
`se00433s.se1` for Eros, `SE_AST_OFFSET + 433`), which you download and
put into the ephemeris path:

- general documentation, chapter 2.3 Asteroids:
  <https://www.astro.com/swisseph/swisseph3.htm#asteroids>
- programmer's manual, chapter 3.2.1 Additional asteroids:
  <https://www.astro.com/swisseph/swephprg3.htm#additional-asteroids-comets-interstellar-objects>

## Installation

PHP 8.1 to 8.6, tested on Linux, Windows and macOS (Apple Silicon). The
Swiss Ephemeris C sources are included (`csrc/`) and compiled into the
extension; no other library is needed. On Linux the extension is built
from source with the PHP development tools (`phpize`, `php-config`; on
RHEL and Fedora the package `php-devel`) and a C compiler; for Windows
each release has ready-built DLLs.

With [PIE](https://github.com/php/pie), the PHP extension installer,
which builds and installs it (on Windows: downloads the DLL that fits the
PHP version):

```
pie install astrodienst/swisseph3
```

Tested with PIE 1.6.4 on PHP 8.3 (Linux x86-64, the official PHP Docker
image): PIE found version 3.2.0 on Packagist, built and installed the
extension, and reported "Extension astrodienst/swisseph3:v3.2.0 is
enabled and loaded"; `php -m` lists `swisseph3`. PIE noted that the build
tool `libtoolize` (package `libtool`) was missing; the build succeeded
without it. The same on PHP 8.6.1 ZTS with version 3.2.2. On Windows
(GitHub Actions, windows-2022, PIE 1.6.4,
`.github/workflows/pie-windows.yml`): PHP 8.3 NTS, 8.4 ZTS, 8.5 NTS,
8.6 NTS and 8.6 ZTS (x64) each reported "Extension
astrodienst/swisseph3:v3.2.2 is enabled and loaded", and the example
above gave the Sun and Ascendant shown.

On Windows by hand: each release on
<https://github.com/aloistr/swisseph3-php/releases> has one ZIP file per
PHP version (8.1 to 8.6), thread safety (nts, ts) and architecture (x86,
x86_64), e.g. `php_swisseph3-v3.2.2-8.3-nts-vs16-x86_64.zip`. `php -v`
shows which one fits ("NTS" or "ZTS", and x64 or x86). The ZIP holds the
DLL under the same name (e.g. `php_swisseph3-v3.2.2-8.3-nts-vs16-x86_64.dll`),
its debug symbols (`.pdb`) and `LICENSE`. Copy the DLL into the `ext`
folder of PHP as `php_swisseph3.dll` and add `extension=swisseph3` to
php.ini.

On Linux by hand: the source is on GitHub: <https://github.com/aloistr/swisseph3-php>, a
release archive from
<https://github.com/aloistr/swisseph3-php/releases>, or

```
git clone https://github.com/aloistr/swisseph3-php.git
cd swisseph3-php
```

Then, in the source directory:

```
phpize
./configure
make
make test
sudo make install
```

Then load the extension in php.ini (or in a file of the ini directory,
e.g. `/etc/php.d/`):

```
extension=swisseph3.so
```

`php -m` lists `swisseph3`; `phpinfo()` shows the extension version and
the Swiss Ephemeris version.

Tested with PHP 8.1, 8.2, 8.3, 8.4, 8.5 and 8.6 on Linux (x86-64), and on
Windows with each of these PHP versions, x64 and x86, normal (NTS) and
thread-safe (ZTS) PHP: the Windows DLLs are built and tested by
`.github/workflows/windows.yml` (PHP's php-windows-builder) for every
release. On macOS with Apple Silicon (ARM64) and PHP 8.6.1 a user built
commit 5a8052c (3.2.2) and reported that all tests passed, as did his own
regression tests against Swiss Ephemeris 3.02.00, with identical results.

The tests expect the library without ephemeris files (built-in data);
they set `SE_EPHE_PATH` to empty for the tests that depend on it, since
a set `SE_EPHE_PATH` environment variable takes precedence over the path
given to `swe_set_ephe_path()`.

## Migration from php-sweph

The functions, their parameters and the constants have the same names as
in php-sweph (extension `swephp`). To switch a program, load
`swisseph3.so` instead of `swephp.so` in php.ini. Code that checks for
the extension by name (`extension_loaded('swephp')`, `ext-swephp` in
composer.json) needs the new name.

php-sweph and swisseph3 can be installed side by side, each php.ini (or
PHP-FPM pool) loading one of them. They cannot be loaded into the same
PHP process: the function names are the same.

Check the following changes of Swiss Ephemeris 3 before switching
(programmer's manual, chapter 28.7 and the later chapters 28.6 .. 28.3):

- **Moshier ephemeris removed.** `SEFLG_MOSEPH` is equal to
  `SEFLG_SWIEPH` (manual 3.3.2). Without ephemeris files, calculations
  work for 1200 CE to 2400 CE (built-in data); outside this range the
  files `sepl*.se3` are needed.
- **New ephemeris files.** Swiss Ephemeris 3 reads the planetary files
  `sepl*.se3` and no longer reads `sepl*.se1`, `semo*.se1` or
  `seas*.se1`. Files for single asteroids and planetary moons keep the
  suffix `.se1`.
- **Removed constant.** `SE_TIDAL_MOSEPH` no longer exists.
- **`swe_get_current_file_data()`:** file numbers 1 and 2 (the former
  Moon and asteroid files) are unused; number 0 is the planetary file,
  or `sepl_18.se3` for the built-in data.
- **`swe_split_deg()`:** when rounding, the units below the rounding
  unit and `secfr` are 0.
- **Changed results**, e.g. precession, Delta T and house cusp speeds:
  see the manual.

Change of swisseph3 against php-sweph:

- **All constants of the C header.** php-sweph registered 211 constants;
  swisseph3 registers all 325 constants of `swephexp.h` (see Constants),
  e.g. `SE_DELTAT_AUTOMATIC`, `SEFLG_ASTROMETRIC`, `SEMOD_*`,
  `SE_FNAME_*`. The constants of php-sweph keep their values and types.

- **`swe_refrac_extended()`:** `['rc']` and `['retflag']` hold the return
  value of the C function, the converted altitude, as a float. In
  php-sweph the altitude was cut to an integer (e.g. 19 instead of
  19.976138).

- **New functions** `swe_set_lapse_rate()`, `swe_set_interpolate_nut()`
  and `swe_get_denum()`.

- **Contexts:** the class `Swisseph3\Context` (see Contexts).

- **`swe_set_ephe_path()`** without argument sets the default path, as
  `swe_set_ephe_path(null)`.

- **Parameter types** in reflection are `float` (php-sweph declared
  `double`, which PHP reads as a class name).

- **Star names:** every star name parameter accepts null, which means the
  same as `''` (no star). A name longer than 40 characters is cut on a
  copy; php-sweph wrote into the string of the caller, and a very long
  name made `swe_gauquelin_sector()` and `swe_lun_occult_where()` crash.

- **`swe_lun_occult_where()`** passes `$iflag` to the library; php-sweph
  read it as a double, and the flags had no effect.

- **Result arrays:** values that the library does not write are 0;
  php-sweph returned leftover memory there, e.g. `attr[11]` ..
  `attr[19]` of `swe_sol_eclipse_how()` or `tret[1]` .. `tret[9]` of
  `swe_rise_trans()`.

- **Windows:** ready-built DLLs (since 3.2.1). The integer parameters are
  read as PHP integers (`zend_long`, 64 bits). php-sweph read them into C
  `long`, which has 32 bits on Windows: with these declarations the first
  Windows test build of swisseph3 failed 36 of 108 tests.

- **PHP 8.6** (since 3.2.2): PHP 8.6 removed the macros
  `WRONG_PARAM_COUNT` (php-sweph used it in all 100 functions) and
  `XtOffsetOf`. swisseph3 uses their replacements and builds with PHP
  8.6.

## Settings and PHP processes

Settings such as `swe_set_ephe_path()`, `swe_set_sid_mode()` or
`swe_set_topo()` stay in effect in the PHP process until they are
changed. A PHP process (e.g. a PHP-FPM worker) serves many requests one
after the other, so a request inherits the settings of the previous
requests of the same process. Make all settings a script relies on in
that script, or use a context (next section), whose settings end with
the object.

In a thread-safe PHP (ZTS), the Swiss Ephemeris keeps its settings per
thread.

## Contexts

An object of the class `Swisseph3\Context` holds a state of the library
of its own (programmer's manual, chapter 20): its own ephemeris path,
sidereal mode, observer position, Delta T and tidal acceleration, lapse
rate and open files. Its methods are the 75 functions that use such
settings, without the prefix `swe_`, with the same parameters and
results: `$ctx->calc_ut()` is `swe_calc_ut()` with the settings of
`$ctx`.

```php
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
```

- `new Context($ephe_path)`: a new context has the settings of a new
  thread and the ephemeris path `$ephe_path`; without argument (or null)
  the default path, as `swe_set_ephe_path(null)`.
- The functions `swe_*()` and the contexts do not change each other's
  settings. The functions without state (e.g. `swe_julday()`,
  `swe_degnorm()`, `swe_house_name()`; manual 20.2) are not methods.
- The settings of a context end with the object: when the last reference
  to it goes (at the latest at the end of the request), the context is
  freed and its files are closed. They do not pass on to the next request
  of the same PHP process, unlike the settings made with `swe_set_*()`.
- `close()` closes the files of the context and resets its settings, as
  `swe_close()`; call `set_ephe_path()` before further calculations with
  it.
- A context cannot be cloned or serialized.
- A context must not be used by two threads at the same time (manual 20).
- Memory (manual 20, Linux x86-64): 34464 bytes per context, plus 17 KB
  for the planets Sun to Pluto from ephemeris files, 0.4 MB for the fixed
  stars, 0.6 MB for a JPL file.

## Ephemeris files

The built-in data cover 1200 CE to 2400 CE, together with built-in
copies of the fixed star file `sefstars.txt` and of `seorbel.txt`
(fictitious bodies). For other dates, or for other asteroids, put the
ephemeris files into a directory and call `swe_set_ephe_path()` with it.
A file of the same name in the ephemeris path overrides the built-in
data. If the environment variable `SE_EPHE_PATH` is set, the C library
uses it instead (manual 2.2).

The planetary files `sepl*.se3` cover 13000 BCE to 17000 CE; download:
[folder `ephe` of the Swiss Ephemeris 3 repository](https://github.com/aloistr/swisseph3/tree/main/ephe).

## Functions

The extension offers 103 functions of the C library; their signatures
are in `swisseph3.stub.php`, those of the 75 methods of
`Swisseph3\Context` in `swisseph3_context.stub.php` (generated from it by
`tools/gen_context_stub.php`). Every function is described in the
programmer's manual: <https://www.astro.com/swisseph/swephprg3.htm>

## Constants

Every constant of the C header `swephexp.h` whose name begins with `SE_`,
`SEFLG_` or `SEMOD_` is a PHP constant with the same name, value and type
(integer, float or string), e.g. `SE_SUN`, `SEFLG_SPEED`,
`SE_DELTAT_AUTOMATIC` (-1E-10), `SE_FNAME_DE441` ('de441.eph'). The list is
generated from the header (`tools/gen_constants.php`, `swisseph3_constants.h`).
`SE_EPHE_PATH` is the default ephemeris path the extension was built with.

## Versions

The extension version is the version of the Swiss Ephemeris it contains:
swisseph3 3.2.2 contains Swiss Ephemeris 3.02.00. The exact state of the
included C sources is recorded in `csrc/SE_SOURCE`. A fix of the
extension alone takes the next patch number: 3.2.1 added the Windows
DLLs to 3.2.0, 3.2.2 adds PHP 8.6.

## License

As the Swiss Ephemeris: dual license, either the GNU Affero General
Public License (AGPL) or the Swiss Ephemeris Professional License. To
use it under the Swiss Ephemeris Professional License, you must own such
a license from Astrodienst AG. See the file `LICENSE`.

## Copyright

PHP extension php-sweph: Copyright (c) 2007-2025 Joel Chen and Kevin
DeCapite, with contributions by Alois Treindl and others.
Modified by Astrodienst AG for Swiss Ephemeris 3, 2026.

Swiss Ephemeris: Copyright (C) 2026 Astrodienst AG, Switzerland.

## Credits

swisseph3 is built on [php-sweph](https://github.com/kevindecapite/php-sweph),
release [4.0.12](https://github.com/kevindecapite/php-sweph/releases/tag/4.0.12)
(the port was made from commit 6579b1f, which differs from 4.0.12 only in
the README and the documentation). We thank Joel Chen, who wrote
php-sweph, and Kevin DeCapite, who maintains it.
