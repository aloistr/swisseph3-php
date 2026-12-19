/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 76ed07aaa4efb87fd66f38cacbe8f2dd278b112f */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context___construct, 0, 0, 0)
	ZEND_ARG_INFO(0, ephe_path)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_calc, 0, 0, 3)
	ZEND_ARG_INFO(0, tjd_et)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_calc_ut arginfo_class_Swisseph3_Context_calc

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_calc_pctr, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_et)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, iplctr)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_solcross, 0, 0, 3)
	ZEND_ARG_INFO(0, x2cross)
	ZEND_ARG_INFO(0, jd_et)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_solcross_ut, 0, 0, 3)
	ZEND_ARG_INFO(0, x2cross)
	ZEND_ARG_INFO(0, jd_ut)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_mooncross arginfo_class_Swisseph3_Context_solcross

#define arginfo_class_Swisseph3_Context_mooncross_ut arginfo_class_Swisseph3_Context_solcross_ut

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_mooncross_node, 0, 0, 2)
	ZEND_ARG_INFO(0, jd_et)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_mooncross_node_ut, 0, 0, 2)
	ZEND_ARG_INFO(0, jd_ut)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_helio_cross, 0, 0, 5)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, x2cross)
	ZEND_ARG_INFO(0, jd_et)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, dir)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_helio_cross_ut, 0, 0, 5)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, x2cross)
	ZEND_ARG_INFO(0, jd_ut)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, dir)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_fixstar, 0, 0, 3)
	ZEND_ARG_INFO(0, star)
	ZEND_ARG_INFO(0, tjd_et)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_fixstar2 arginfo_class_Swisseph3_Context_fixstar

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_fixstar_ut, 0, 0, 3)
	ZEND_ARG_INFO(0, star)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_fixstar2_ut arginfo_class_Swisseph3_Context_fixstar_ut

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_fixstar_mag, 0, 0, 1)
	ZEND_ARG_INFO(0, star)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_fixstar2_mag arginfo_class_Swisseph3_Context_fixstar_mag

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_close, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_ephe_path, 0, 0, 0)
	ZEND_ARG_INFO(0, path)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_jpl_file, 0, 0, 1)
	ZEND_ARG_INFO(0, fname)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_get_planet_name, 0, 0, 1)
	ZEND_ARG_INFO(0, ipl)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_topo, 0, 0, 3)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_sid_mode, 0, 0, 3)
	ZEND_ARG_INFO(0, sid_mode)
	ZEND_ARG_INFO(0, t0)
	ZEND_ARG_INFO(0, ayan_t0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_get_ayanamsa, 0, 0, 1)
	ZEND_ARG_INFO(0, tjd_et)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_get_ayanamsa_ex, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd_et)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_get_ayanamsa_ut, 0, 0, 1)
	ZEND_ARG_INFO(0, tjd_ut)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_get_ayanamsa_ex_ut, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_get_current_file_data, 0, 0, 1)
	ZEND_ARG_INFO(0, ifno)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_jdet_to_utc, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd_et)
	ZEND_ARG_INFO(0, gregflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_jdut1_to_utc, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, gregflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_utc_to_jd, 0, 0, 7)
	ZEND_ARG_INFO(0, year)
	ZEND_ARG_INFO(0, month)
	ZEND_ARG_INFO(0, day)
	ZEND_ARG_INFO(0, hour)
	ZEND_ARG_INFO(0, min)
	ZEND_ARG_INFO(0, dsec)
	ZEND_ARG_INFO(0, gregflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_houses, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, hsys)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_houses_ex, 0, 0, 5)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, hsys)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_houses_ex2 arginfo_class_Swisseph3_Context_houses_ex

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_houses_armc, 0, 0, 4)
	ZEND_ARG_INFO(0, armc)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, eps)
	ZEND_ARG_INFO(0, hsys)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_houses_armc_ex2 arginfo_class_Swisseph3_Context_houses_armc

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_house_pos, 0, 0, 6)
	ZEND_ARG_INFO(0, armc)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, eps)
	ZEND_ARG_INFO(0, hsys)
	ZEND_ARG_INFO(0, xpin0)
	ZEND_ARG_INFO(0, xpin1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_gauquelin_sector, 0, 0, 10)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, starname)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, imeth)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, atpress)
	ZEND_ARG_INFO(0, attemp)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_sol_eclipse_where arginfo_class_Swisseph3_Context_get_ayanamsa_ex_ut

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_lun_occult_where, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, star)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_sol_eclipse_how, 0, 0, 5)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, geolng)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_sol_eclipse_when_loc, 0, 0, 6)
	ZEND_ARG_INFO(0, tjd_start)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, geolng)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, backw)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_lun_occult_when_loc, 0, 0, 8)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, star)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, geolng)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, backw)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_sol_eclipse_when_glob, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_start)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, ifltype)
	ZEND_ARG_INFO(0, backw)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_lun_occult_when_glob, 0, 0, 6)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, star)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, ifltype)
	ZEND_ARG_INFO(0, backw)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_lun_eclipse_how arginfo_class_Swisseph3_Context_sol_eclipse_how

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_lun_eclipse_when, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, ifltype)
	ZEND_ARG_INFO(0, backw)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_lun_eclipse_when_loc arginfo_class_Swisseph3_Context_sol_eclipse_when_loc

#define arginfo_class_Swisseph3_Context_pheno arginfo_class_Swisseph3_Context_calc

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_pheno_ut, 0, 0, 3)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, iflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_heliacal_ut, 0, 0, 17)
	ZEND_ARG_INFO(0, tjdstart)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, atpress)
	ZEND_ARG_INFO(0, attemp)
	ZEND_ARG_INFO(0, athum)
	ZEND_ARG_INFO(0, atuom)
	ZEND_ARG_INFO(0, oage)
	ZEND_ARG_INFO(0, oeyes)
	ZEND_ARG_INFO(0, omono)
	ZEND_ARG_INFO(0, ozoom)
	ZEND_ARG_INFO(0, odia)
	ZEND_ARG_INFO(0, otrans)
	ZEND_ARG_INFO(0, objectname)
	ZEND_ARG_INFO(0, event_type)
	ZEND_ARG_INFO(0, helflag)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_heliacal_pheno_ut arginfo_class_Swisseph3_Context_heliacal_ut

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_vis_limit_mag, 0, 0, 16)
	ZEND_ARG_INFO(0, tjdstart)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, atpress)
	ZEND_ARG_INFO(0, attemp)
	ZEND_ARG_INFO(0, athum)
	ZEND_ARG_INFO(0, atuom)
	ZEND_ARG_INFO(0, oage)
	ZEND_ARG_INFO(0, oeyes)
	ZEND_ARG_INFO(0, omono)
	ZEND_ARG_INFO(0, ozoom)
	ZEND_ARG_INFO(0, odia)
	ZEND_ARG_INFO(0, otrans)
	ZEND_ARG_INFO(0, objectname)
	ZEND_ARG_INFO(0, helflag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_azalt, 0, 0, 9)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, calc_flag)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, atpress)
	ZEND_ARG_INFO(0, attemp)
	ZEND_ARG_INFO(0, xin0)
	ZEND_ARG_INFO(0, xin1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_azalt_rev, 0, 0, 7)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, calc_flag)
	ZEND_ARG_INFO(0, lng)
	ZEND_ARG_INFO(0, lat)
	ZEND_ARG_INFO(0, alt)
	ZEND_ARG_INFO(0, xin0)
	ZEND_ARG_INFO(0, xin1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_rise_trans, 0, 0, 10)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, starname)
	ZEND_ARG_INFO(0, epheflag)
	ZEND_ARG_INFO(0, rsmi)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, atpress)
	ZEND_ARG_INFO(0, attemp)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_rise_trans_true_hor, 0, 0, 11)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, starname)
	ZEND_ARG_INFO(0, epheflag)
	ZEND_ARG_INFO(0, rsmi)
	ZEND_ARG_INFO(0, geolon)
	ZEND_ARG_INFO(0, geolat)
	ZEND_ARG_INFO(0, geoalt)
	ZEND_ARG_INFO(0, atpress)
	ZEND_ARG_INFO(0, attemp)
	ZEND_ARG_INFO(0, horhgt)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_nod_aps, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_et)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, method)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_nod_aps_ut, 0, 0, 4)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, ipl)
	ZEND_ARG_INFO(0, iflag)
	ZEND_ARG_INFO(0, method)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_get_orbital_elements arginfo_class_Swisseph3_Context_calc

#define arginfo_class_Swisseph3_Context_orbit_max_min_true_distance arginfo_class_Swisseph3_Context_calc

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_deltat, 0, 0, 1)
	ZEND_ARG_INFO(0, tjd)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_deltat_ex, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd)
	ZEND_ARG_INFO(0, ephe_flat)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_time_equ arginfo_class_Swisseph3_Context_get_ayanamsa

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_lmt_to_lat, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd_lmt)
	ZEND_ARG_INFO(0, geolon)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_lat_to_lmt, 0, 0, 2)
	ZEND_ARG_INFO(0, tjd_lat)
	ZEND_ARG_INFO(0, geolon)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_sidtime0, 0, 0, 3)
	ZEND_ARG_INFO(0, tjd_ut)
	ZEND_ARG_INFO(0, eps)
	ZEND_ARG_INFO(0, nut)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_sidtime arginfo_class_Swisseph3_Context_get_ayanamsa_ut

#define arginfo_class_Swisseph3_Context_get_tid_acc arginfo_class_Swisseph3_Context_close

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_tid_acc, 0, 0, 1)
	ZEND_ARG_INFO(0, t_acc)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_set_delta_t_userdef arginfo_class_Swisseph3_Context_set_tid_acc

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_lapse_rate, 0, 0, 1)
	ZEND_ARG_INFO(0, lapse_rate)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_set_interpolate_nut, 0, 0, 1)
	ZEND_ARG_INFO(0, do_interpolate)
ZEND_END_ARG_INFO()

#define arginfo_class_Swisseph3_Context_get_denum arginfo_class_Swisseph3_Context_close

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Swisseph3_Context_split_deg, 0, 0, 2)
	ZEND_ARG_INFO(0, ddeg)
	ZEND_ARG_INFO(0, roundflag)
ZEND_END_ARG_INFO()


ZEND_METHOD(Swisseph3_Context, __construct);
ZEND_METHOD(Swisseph3_Context, calc);
ZEND_METHOD(Swisseph3_Context, calc_ut);
ZEND_METHOD(Swisseph3_Context, calc_pctr);
ZEND_METHOD(Swisseph3_Context, solcross);
ZEND_METHOD(Swisseph3_Context, solcross_ut);
ZEND_METHOD(Swisseph3_Context, mooncross);
ZEND_METHOD(Swisseph3_Context, mooncross_ut);
ZEND_METHOD(Swisseph3_Context, mooncross_node);
ZEND_METHOD(Swisseph3_Context, mooncross_node_ut);
ZEND_METHOD(Swisseph3_Context, helio_cross);
ZEND_METHOD(Swisseph3_Context, helio_cross_ut);
ZEND_METHOD(Swisseph3_Context, fixstar);
ZEND_METHOD(Swisseph3_Context, fixstar2);
ZEND_METHOD(Swisseph3_Context, fixstar_ut);
ZEND_METHOD(Swisseph3_Context, fixstar2_ut);
ZEND_METHOD(Swisseph3_Context, fixstar_mag);
ZEND_METHOD(Swisseph3_Context, fixstar2_mag);
ZEND_METHOD(Swisseph3_Context, close);
ZEND_METHOD(Swisseph3_Context, set_ephe_path);
ZEND_METHOD(Swisseph3_Context, set_jpl_file);
ZEND_METHOD(Swisseph3_Context, get_planet_name);
ZEND_METHOD(Swisseph3_Context, set_topo);
ZEND_METHOD(Swisseph3_Context, set_sid_mode);
ZEND_METHOD(Swisseph3_Context, get_ayanamsa);
ZEND_METHOD(Swisseph3_Context, get_ayanamsa_ex);
ZEND_METHOD(Swisseph3_Context, get_ayanamsa_ut);
ZEND_METHOD(Swisseph3_Context, get_ayanamsa_ex_ut);
ZEND_METHOD(Swisseph3_Context, get_current_file_data);
ZEND_METHOD(Swisseph3_Context, jdet_to_utc);
ZEND_METHOD(Swisseph3_Context, jdut1_to_utc);
ZEND_METHOD(Swisseph3_Context, utc_to_jd);
ZEND_METHOD(Swisseph3_Context, houses);
ZEND_METHOD(Swisseph3_Context, houses_ex);
ZEND_METHOD(Swisseph3_Context, houses_ex2);
ZEND_METHOD(Swisseph3_Context, houses_armc);
ZEND_METHOD(Swisseph3_Context, houses_armc_ex2);
ZEND_METHOD(Swisseph3_Context, house_pos);
ZEND_METHOD(Swisseph3_Context, gauquelin_sector);
ZEND_METHOD(Swisseph3_Context, sol_eclipse_where);
ZEND_METHOD(Swisseph3_Context, lun_occult_where);
ZEND_METHOD(Swisseph3_Context, sol_eclipse_how);
ZEND_METHOD(Swisseph3_Context, sol_eclipse_when_loc);
ZEND_METHOD(Swisseph3_Context, lun_occult_when_loc);
ZEND_METHOD(Swisseph3_Context, sol_eclipse_when_glob);
ZEND_METHOD(Swisseph3_Context, lun_occult_when_glob);
ZEND_METHOD(Swisseph3_Context, lun_eclipse_how);
ZEND_METHOD(Swisseph3_Context, lun_eclipse_when);
ZEND_METHOD(Swisseph3_Context, lun_eclipse_when_loc);
ZEND_METHOD(Swisseph3_Context, pheno);
ZEND_METHOD(Swisseph3_Context, pheno_ut);
ZEND_METHOD(Swisseph3_Context, heliacal_ut);
ZEND_METHOD(Swisseph3_Context, heliacal_pheno_ut);
ZEND_METHOD(Swisseph3_Context, vis_limit_mag);
ZEND_METHOD(Swisseph3_Context, azalt);
ZEND_METHOD(Swisseph3_Context, azalt_rev);
ZEND_METHOD(Swisseph3_Context, rise_trans);
ZEND_METHOD(Swisseph3_Context, rise_trans_true_hor);
ZEND_METHOD(Swisseph3_Context, nod_aps);
ZEND_METHOD(Swisseph3_Context, nod_aps_ut);
ZEND_METHOD(Swisseph3_Context, get_orbital_elements);
ZEND_METHOD(Swisseph3_Context, orbit_max_min_true_distance);
ZEND_METHOD(Swisseph3_Context, deltat);
ZEND_METHOD(Swisseph3_Context, deltat_ex);
ZEND_METHOD(Swisseph3_Context, time_equ);
ZEND_METHOD(Swisseph3_Context, lmt_to_lat);
ZEND_METHOD(Swisseph3_Context, lat_to_lmt);
ZEND_METHOD(Swisseph3_Context, sidtime0);
ZEND_METHOD(Swisseph3_Context, sidtime);
ZEND_METHOD(Swisseph3_Context, get_tid_acc);
ZEND_METHOD(Swisseph3_Context, set_tid_acc);
ZEND_METHOD(Swisseph3_Context, set_delta_t_userdef);
ZEND_METHOD(Swisseph3_Context, set_lapse_rate);
ZEND_METHOD(Swisseph3_Context, set_interpolate_nut);
ZEND_METHOD(Swisseph3_Context, get_denum);
ZEND_METHOD(Swisseph3_Context, split_deg);


static const zend_function_entry class_Swisseph3_Context_methods[] = {
	ZEND_ME(Swisseph3_Context, __construct, arginfo_class_Swisseph3_Context___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, calc, arginfo_class_Swisseph3_Context_calc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, calc_ut, arginfo_class_Swisseph3_Context_calc_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, calc_pctr, arginfo_class_Swisseph3_Context_calc_pctr, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, solcross, arginfo_class_Swisseph3_Context_solcross, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, solcross_ut, arginfo_class_Swisseph3_Context_solcross_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, mooncross, arginfo_class_Swisseph3_Context_mooncross, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, mooncross_ut, arginfo_class_Swisseph3_Context_mooncross_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, mooncross_node, arginfo_class_Swisseph3_Context_mooncross_node, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, mooncross_node_ut, arginfo_class_Swisseph3_Context_mooncross_node_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, helio_cross, arginfo_class_Swisseph3_Context_helio_cross, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, helio_cross_ut, arginfo_class_Swisseph3_Context_helio_cross_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, fixstar, arginfo_class_Swisseph3_Context_fixstar, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, fixstar2, arginfo_class_Swisseph3_Context_fixstar2, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, fixstar_ut, arginfo_class_Swisseph3_Context_fixstar_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, fixstar2_ut, arginfo_class_Swisseph3_Context_fixstar2_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, fixstar_mag, arginfo_class_Swisseph3_Context_fixstar_mag, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, fixstar2_mag, arginfo_class_Swisseph3_Context_fixstar2_mag, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, close, arginfo_class_Swisseph3_Context_close, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_ephe_path, arginfo_class_Swisseph3_Context_set_ephe_path, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_jpl_file, arginfo_class_Swisseph3_Context_set_jpl_file, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_planet_name, arginfo_class_Swisseph3_Context_get_planet_name, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_topo, arginfo_class_Swisseph3_Context_set_topo, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_sid_mode, arginfo_class_Swisseph3_Context_set_sid_mode, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_ayanamsa, arginfo_class_Swisseph3_Context_get_ayanamsa, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_ayanamsa_ex, arginfo_class_Swisseph3_Context_get_ayanamsa_ex, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_ayanamsa_ut, arginfo_class_Swisseph3_Context_get_ayanamsa_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_ayanamsa_ex_ut, arginfo_class_Swisseph3_Context_get_ayanamsa_ex_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_current_file_data, arginfo_class_Swisseph3_Context_get_current_file_data, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, jdet_to_utc, arginfo_class_Swisseph3_Context_jdet_to_utc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, jdut1_to_utc, arginfo_class_Swisseph3_Context_jdut1_to_utc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, utc_to_jd, arginfo_class_Swisseph3_Context_utc_to_jd, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, houses, arginfo_class_Swisseph3_Context_houses, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, houses_ex, arginfo_class_Swisseph3_Context_houses_ex, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, houses_ex2, arginfo_class_Swisseph3_Context_houses_ex2, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, houses_armc, arginfo_class_Swisseph3_Context_houses_armc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, houses_armc_ex2, arginfo_class_Swisseph3_Context_houses_armc_ex2, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, house_pos, arginfo_class_Swisseph3_Context_house_pos, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, gauquelin_sector, arginfo_class_Swisseph3_Context_gauquelin_sector, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, sol_eclipse_where, arginfo_class_Swisseph3_Context_sol_eclipse_where, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lun_occult_where, arginfo_class_Swisseph3_Context_lun_occult_where, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, sol_eclipse_how, arginfo_class_Swisseph3_Context_sol_eclipse_how, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, sol_eclipse_when_loc, arginfo_class_Swisseph3_Context_sol_eclipse_when_loc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lun_occult_when_loc, arginfo_class_Swisseph3_Context_lun_occult_when_loc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, sol_eclipse_when_glob, arginfo_class_Swisseph3_Context_sol_eclipse_when_glob, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lun_occult_when_glob, arginfo_class_Swisseph3_Context_lun_occult_when_glob, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lun_eclipse_how, arginfo_class_Swisseph3_Context_lun_eclipse_how, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lun_eclipse_when, arginfo_class_Swisseph3_Context_lun_eclipse_when, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lun_eclipse_when_loc, arginfo_class_Swisseph3_Context_lun_eclipse_when_loc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, pheno, arginfo_class_Swisseph3_Context_pheno, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, pheno_ut, arginfo_class_Swisseph3_Context_pheno_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, heliacal_ut, arginfo_class_Swisseph3_Context_heliacal_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, heliacal_pheno_ut, arginfo_class_Swisseph3_Context_heliacal_pheno_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, vis_limit_mag, arginfo_class_Swisseph3_Context_vis_limit_mag, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, azalt, arginfo_class_Swisseph3_Context_azalt, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, azalt_rev, arginfo_class_Swisseph3_Context_azalt_rev, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, rise_trans, arginfo_class_Swisseph3_Context_rise_trans, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, rise_trans_true_hor, arginfo_class_Swisseph3_Context_rise_trans_true_hor, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, nod_aps, arginfo_class_Swisseph3_Context_nod_aps, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, nod_aps_ut, arginfo_class_Swisseph3_Context_nod_aps_ut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_orbital_elements, arginfo_class_Swisseph3_Context_get_orbital_elements, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, orbit_max_min_true_distance, arginfo_class_Swisseph3_Context_orbit_max_min_true_distance, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, deltat, arginfo_class_Swisseph3_Context_deltat, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, deltat_ex, arginfo_class_Swisseph3_Context_deltat_ex, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, time_equ, arginfo_class_Swisseph3_Context_time_equ, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lmt_to_lat, arginfo_class_Swisseph3_Context_lmt_to_lat, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, lat_to_lmt, arginfo_class_Swisseph3_Context_lat_to_lmt, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, sidtime0, arginfo_class_Swisseph3_Context_sidtime0, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, sidtime, arginfo_class_Swisseph3_Context_sidtime, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_tid_acc, arginfo_class_Swisseph3_Context_get_tid_acc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_tid_acc, arginfo_class_Swisseph3_Context_set_tid_acc, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_delta_t_userdef, arginfo_class_Swisseph3_Context_set_delta_t_userdef, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_lapse_rate, arginfo_class_Swisseph3_Context_set_lapse_rate, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, set_interpolate_nut, arginfo_class_Swisseph3_Context_set_interpolate_nut, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, get_denum, arginfo_class_Swisseph3_Context_get_denum, ZEND_ACC_PUBLIC)
	ZEND_ME(Swisseph3_Context, split_deg, arginfo_class_Swisseph3_Context_split_deg, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_Swisseph3_Context(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Swisseph3", "Context", class_Swisseph3_Context_methods);
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#if (PHP_VERSION_ID >= 80100)
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#elif (PHP_VERSION_ID >= 80000)
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#elif (PHP_VERSION_ID >= 70000)
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}
