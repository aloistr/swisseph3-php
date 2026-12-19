dnl config.m4 for the PHP extension swisseph3 (Swiss Ephemeris 3)
dnl
dnl The SE3 C library is not built separately: its C files in csrc/
dnl (copied by tools/import_se.sh, listed in csrc/SOURCES) are compiled
dnl together with swisseph3.c into the extension. No libswe.a.
dnl
dnl Build: phpize && ./configure && make && make test
dnl (in a phpize build a plain ./configure enables the extension, as shared)

PHP_ARG_ENABLE([swisseph3],
  [whether to enable the Swiss Ephemeris 3 extension],
  [AS_HELP_STRING([--enable-swisseph3], [Enable Swiss Ephemeris 3 support])])

if test "$PHP_SWISSEPH3" != "no"; then
  swisseph3_srcdir=PHP_EXT_SRCDIR(swisseph3)
  swisseph3_builddir=PHP_EXT_BUILDDIR(swisseph3)
  dnl the C files of the SE3 library, as imported
  AC_MSG_CHECKING([for the Swiss Ephemeris 3 sources in csrc/])
  if test ! -r "$swisseph3_srcdir/csrc/SOURCES"; then
    AC_MSG_RESULT([no])
    AC_MSG_ERROR([csrc/SOURCES not found: run tools/import_se.sh SE3-tree])
  fi
  swisseph3_se_sources=""
  for f in `cat "$swisseph3_srcdir/csrc/SOURCES"`; do
    if test ! -r "$swisseph3_srcdir/csrc/$f"; then
      AC_MSG_RESULT([no])
      AC_MSG_ERROR([csrc/$f is listed in csrc/SOURCES but missing])
    fi
    swisseph3_se_sources="$swisseph3_se_sources csrc/$f"
  done
  swisseph3_se_version=`sed -n 's/^SE_VERSION=//p' "$swisseph3_srcdir/csrc/SE_SOURCE" 2>/dev/null`
  AC_MSG_RESULT([yes, SE $swisseph3_se_version])
  dnl headers of csrc/ (swephexp.h etc.)
  PHP_ADD_INCLUDE([$swisseph3_srcdir/csrc])
  dnl the SE3 library needs libm (makefile of SE3: libswe ... -lm)
  PHP_ADD_LIBRARY([m], 1, SWISSEPH3_SHARED_LIBADD)
  PHP_SUBST([SWISSEPH3_SHARED_LIBADD])
  PHP_NEW_EXTENSION([swisseph3], [swisseph3.c $swisseph3_se_sources], [$ext_shared])
  dnl object files of csrc/ go to csrc/ of the build directory
  PHP_ADD_BUILD_DIR([$swisseph3_builddir/csrc])
fi
