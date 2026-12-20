--TEST--
Documentation example: a chart with planets and houses (tools/build-docs.php shows FILE and EXPECT)
--SKIPIF--
<?php
if (!extension_loaded('swisseph3')) {
    echo 'skip';
}
?>
--FILE--
<?php
// birth: 1 January 2000, 12:00 local time (UTC+1), Zurich 47.37 N, 8.54 E
$birth = ['year' => 2000, 'month' => 1, 'day' => 1, 'hour' => 12, 'min' => 0,
  'sec' => 0.0, 'tz' => 1.0, 'geolat' => 47.37, 'geolon' => 8.54, 'hsys' => 'P'];
// null = default path; no files are needed: built-in ephemeris 1200 - 2400 CE
swe_set_ephe_path(null);
// local time -> UTC -> Julian day (UT)
$u = swe_utc_time_zone($birth['year'], $birth['month'], $birth['day'],
  $birth['hour'], $birth['min'], $birth['sec'], $birth['tz']);
$jd = swe_utc_to_jd($u['year'], $u['month'], $u['day'], $u['hour'], $u['min'],
  $u['sec'], SE_GREG_CAL);
if ($jd['rc'] < 0)
  exit("swe_utc_to_jd: {$jd['serr']}\n");
$tjd_ut = $jd[1];
printf("Julian day (UT): %.6f\n", $tjd_ut);
$signs = ['Ari', 'Tau', 'Gem', 'Can', 'Leo', 'Vir', 'Lib', 'Sco', 'Sag', 'Cap', 'Aqu', 'Pis'];
// a longitude as degrees, sign and minutes
$fmt = function (float $lon) use ($signs): string {
  $s = swe_split_deg($lon, SE_SPLIT_DEG_ZODIACAL | SE_SPLIT_DEG_ROUND_MIN);
  return sprintf("%2d %s %02d'", $s['deg'], $signs[$s['sgn']], $s['min']);
};
// planets: geocentric, tropical (the defaults); SEFLG_SPEED for retrograde
$planets = [SE_SUN, SE_MOON, SE_MERCURY, SE_VENUS, SE_MARS, SE_JUPITER,
  SE_SATURN, SE_URANUS, SE_NEPTUNE, SE_PLUTO, SE_TRUE_NODE];
foreach ($planets as $ipl) {
  $r = swe_calc_ut($tjd_ut, $ipl, SEFLG_SPEED);
  if ($r['rc'] < 0)
    exit("swe_calc_ut: {$r['serr']}\n");
  $retro = $r[3] < 0 ? ' R' : '';
  printf("%-10s %10.6f  %s%s\n", swe_get_planet_name($ipl), $r[0], $fmt($r[0]), $retro);
}
// houses (Placidus): cusps[1] .. cusps[12] are houses 1 .. 12
$h = swe_houses($tjd_ut, $birth['geolat'], $birth['geolon'], $birth['hsys']);
printf("%-10s %10.6f  %s\n", 'Ascendant', $h['ascmc'][SE_ASC], $fmt($h['ascmc'][SE_ASC]));
printf("%-10s %10.6f  %s\n", 'MC', $h['ascmc'][SE_MC], $fmt($h['ascmc'][SE_MC]));
for ($i = 1; $i <= 12; $i++)
  printf("House %-4d %10.6f  %s\n", $i, $h['cusps'][$i], $fmt($h['cusps'][$i]));
?>
--EXPECT--
Julian day (UT): 2451544.958337
Sun        280.326446  10 Cap 20'
Moon       222.822783  12 Sco 49'
Mercury    271.824444   1 Cap 49'
Venus      241.515417   1 Sag 31'
Mars       327.930986  27 Aqu 56'
Jupiter     25.251392  25 Ari 15'
Saturn      40.396496  10 Tau 24' R
Uranus     314.807091  14 Aqu 48'
Neptune    303.191531   3 Aqu 11'
Pluto      251.453314  11 Sag 27'
true Node  123.956292   3 Leo 57' R
Ascendant    8.128532   8 Ari 08'
MC         273.631881   3 Cap 38'
House 1      8.128532   8 Ari 08'
House 2     49.948562  19 Tau 57'
House 3     74.213267  14 Gem 13'
House 4     93.631881   3 Can 38'
House 5    113.709134  23 Can 43'
House 6    140.576748  20 Leo 35'
House 7    188.128532   8 Lib 08'
House 8    229.948562  19 Sco 57'
House 9    254.213267  14 Sag 13'
House 10   273.631881   3 Cap 38'
House 11   293.709134  23 Cap 43'
House 12   320.576748  20 Aqu 35'
