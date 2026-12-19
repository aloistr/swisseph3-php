#!/bin/bash
# Copies the files of the Swiss Ephemeris 3 C library that the PHP
# extension needs into csrc/ (and two data files for the tests into
# tests/data/). The PHP build compiles the C files of csrc/ itself
# (config.m4: PHP_NEW_EXTENSION with the list of csrc/SOURCES); no libswe.a.
#
# Usage: tools/import_se.sh SE3-tree
#   e.g. /home/swe3home or a clone of github.com/aloistr/swisseph3: the base
#   is the latest state of main, not the last release tag (Alois 19-dec-2026).
# Reads the SE3 tree only. Files copied:
#   - the C files of the SWEOBJ line of its makefile (.o -> .c),
#   - the headers these include with #include "...", recursively,
#   - LICENSE -> LICENSE at the top of the tree (the license of the package),
#   - sefstars.txt and seorbel.txt -> tests/data/ (tests only); in
#     ephe/optional/ since v3.02.00 (before: ephe/).
# Written:
#   - csrc/SE_SOURCE: version, commit, tag (no local paths: it is public),
#   - csrc/SOURCES: the C file names of csrc/, sorted, on one line.
# Then tools/gen_constants.php writes swisseph3_constants.h anew (the PHP
# constants of csrc/swephexp.h).
set -e
[ $# -eq 1 ] || { echo "usage: $0 SE3-tree" >&2; exit 2; }
SRC=$1
TOP=$(cd "$(dirname "$0")/.." && pwd)
DST=$TOP/csrc
DATA=$TOP/tests/data
[ -f "$SRC/makefile" ] || { echo "no makefile in $SRC" >&2; exit 1; }
# C files from SWEOBJ
OBJS=$(sed -n 's/^SWEOBJ *= *//p' "$SRC/makefile")
[ -n "$OBJS" ] || { echo "no SWEOBJ line in $SRC/makefile" >&2; exit 1; }
CFILES=""
for o in $OBJS; do CFILES="$CFILES ${o%.o}.c"; done
# headers: local #include "x.h" of the C files, then of the headers found
HFILES=""
TODO=$CFILES
while [ -n "$TODO" ]; do
  NEXT=""
  for f in $TODO; do
    for h in $(sed -n 's/^[[:space:]]*#[[:space:]]*include[[:space:]]*"\([^"]*\)".*/\1/p' "$SRC/$f"); do
      [ -f "$SRC/$h" ] || continue
      case " $HFILES " in *" $h "*) ;; *) HFILES="$HFILES $h"; NEXT="$NEXT $h";; esac
    done
  done
  TODO=$NEXT
done
# copy; old C files and headers of csrc/ are removed first, so that a file
# dropped from SWEOBJ does not stay in the package
mkdir -p "$DST" "$DATA"
rm -f "$DST"/*.c "$DST"/*.h
for f in $CFILES $HFILES; do cp -p "$SRC/$f" "$DST/$f"; done
cp -p "$SRC/LICENSE" "$TOP/LICENSE"
for f in sefstars.txt seorbel.txt; do
  if [ -f "$SRC/ephe/optional/$f" ]; then cp -p "$SRC/ephe/optional/$f" "$DATA/$f"; else cp -p "$SRC/ephe/$f" "$DATA/$f"; fi
done
# list of the C files for config.m4
echo $(for f in $CFILES; do echo "$f"; done | sort) > "$DST/SOURCES"
# record version and commit
VER=$(sed -n 's/^#define SE_VERSION *"\([^"]*\)".*/\1/p' "$SRC/sweph.h")
COMMIT=$(git -C "$SRC" rev-parse HEAD 2>/dev/null || echo unknown)
TAG=$(git -C "$SRC" describe --tags --exact-match 2>/dev/null || echo none)
DIRTY=$(git -C "$SRC" status --porcelain --untracked-files=no 2>/dev/null | head -1)
{
  echo "SE_VERSION=$VER"
  echo "COMMIT=$COMMIT"
  echo "TAG=$TAG"
  [ -n "$DIRTY" ] && echo "DIRTY=yes (uncommitted changes in the SE3 tree)"
  echo "IMPORTED=$(date -u +%Y-%m-%dT%H:%M:%SZ)"
} > "$DST/SE_SOURCE"
echo "copied $(echo $CFILES | wc -w) C files, $(echo $HFILES | wc -w) headers to csrc/, LICENSE to the top"
cat "$DST/SE_SOURCE"
[ -z "$DIRTY" ] || echo "WARNING: the SE3 tree has uncommitted changes; not for a release" >&2
# the PHP constants of the new swephexp.h
php "$TOP/tools/gen_constants.php"
