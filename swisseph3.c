/*
  +----------------------------------------------------------------------+
  | PHP extension swisseph3 for Swiss Ephemeris 3                        |
  +----------------------------------------------------------------------+
  | Copyright (c) 2007-2021                                              |
  +----------------------------------------------------------------------+
  | Author: Joel Chen (cyjoelchen@gmail.com)                             |
  | Maintainer of php-sweph: Kevin DeCapite                              |
  | Contributor: Alois Treindl                                           |
  | SE3 port: Astrodienst AG, 2026                                       |
  +----------------------------------------------------------------------+
*/

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"
#include "php_swisseph3.h"

#include "swephexp.h"

#define SWISSEPH3_EXTENSION_VERSION "3.2.2"

/* PHP 8.1 or later: tested with 8.1 .. 8.5; PHP 8.0 lacks
 * ZEND_ACC_NOT_SERIALIZABLE (@not-serializable of Swisseph3\Context) */
#if PHP_VERSION_ID < 80100
#error "swisseph3 needs PHP 8.1 or later"
#endif

#include "swisseph3_arginfo.h"
#include "swisseph3_context_arginfo.h"

#include "swisseph3_constants.h"

/* Calls of the library with or without a context (manual swephprg3,
 * chapter 20), as in pyswisseph3. The body swisseph3_X() of a function
 * that uses the state of the library has a parameter ctx: NULL for the PHP
 * function swe_X(), which uses the state of the calling thread (swe_X()),
 * or the context of a Swisseph3\Context object (swe_ctx_X()).
 * SWE(X, ...) calls swe_X(...) or swe_ctx_X(ctx, ...); SWE0(X) the same
 * for a function without arguments. */
#define SWE(f, ...) (ctx ? swe_ctx_##f(ctx, __VA_ARGS__) : swe_##f(__VA_ARGS__))
#define SWE0(f) (ctx ? swe_ctx_##f(ctx) : swe_##f())
/* SWISSEPH3_CTX_FUNCTION(X) { body } defines the body swisseph3_X() and
 * from it the PHP function swe_X() (ctx NULL) and the method
 * Swisseph3\Context::X() (the context of the object). */
#define SWISSEPH3_CTX_FUNCTION(name) \
  static void swisseph3_##name(INTERNAL_FUNCTION_PARAMETERS, swe_ctx *ctx); \
  PHP_FUNCTION(swe_##name) \
  { \
    swisseph3_##name(INTERNAL_FUNCTION_PARAM_PASSTHRU, NULL); \
  } \
  PHP_METHOD(Swisseph3_Context, name) \
  { \
    swe_ctx *ctx = swisseph3_this_ctx(ZEND_THIS); \
    if (ctx == NULL) \
      return; \
    swisseph3_##name(INTERNAL_FUNCTION_PARAM_PASSTHRU, ctx); \
  } \
  static void swisseph3_##name(INTERNAL_FUNCTION_PARAMETERS, swe_ctx *ctx)

/* The class Swisseph3\Context: an object owns one context of the library
 * (swe_ctx_new(), manual swephprg3 20), with settings of its own. Its
 * methods are the functions that use the state of the library
 * (SWISSEPH3_CTX_FUNCTION). The library has no copy of a context: the
 * objects cannot be cloned (and not serialized, stub). */
typedef struct {
  swe_ctx *ctx;		/* NULL until __construct() */
  zend_object std;	/* last member (zend_object_alloc()) */
} swisseph3_context;
static zend_class_entry *swisseph3_context_ce;
static zend_object_handlers swisseph3_context_handlers;

static inline swisseph3_context *swisseph3_context_from_obj(zend_object *obj)
{
  return (swisseph3_context *)((char *)obj - offsetof(swisseph3_context, std));
}

/* the context of the object $this; NULL, with an Error thrown, if it has
 * none (object made without its constructor) */
static swe_ctx *swisseph3_this_ctx(zval *this_zv)
{
  swe_ctx *ctx = swisseph3_context_from_obj(Z_OBJ_P(this_zv))->ctx;
  if (ctx == NULL)
    zend_throw_error(NULL, "Swisseph3\\Context is not initialized");
  return ctx;
}

static zend_object *swisseph3_context_create(zend_class_entry *ce)
{
  swisseph3_context *c = zend_object_alloc(sizeof(swisseph3_context), ce);
  c->ctx = NULL;
  zend_object_std_init(&c->std, ce);
  object_properties_init(&c->std, ce);
  c->std.handlers = &swisseph3_context_handlers;
  return &c->std;
}

/* the object is freed: swe_ctx_free() closes the files of the context and
 * frees it */
static void swisseph3_context_free(zend_object *obj)
{
  swisseph3_context *c = swisseph3_context_from_obj(obj);
  swe_ctx_free(c->ctx);
  c->ctx = NULL;
  zend_object_std_dtor(obj);
}

/* {{{ pod
=pod

=head1 method Swisseph3\Context::__construct(ephe_path = null)

A new context of the library, with the settings of a new thread, and the
ephemeris path ephe_path (null: the default path, manual 2.2).

=head3 C declaration

  swe_ctx *swe_ctx_new(void);
  void swe_ctx_set_ephe_path(swe_ctx *ctx, const char *path);

=cut
 }}} */
PHP_METHOD(Swisseph3_Context, __construct)
{
  char *path = NULL;
  size_t path_len;
  swisseph3_context *c = swisseph3_context_from_obj(Z_OBJ_P(ZEND_THIS));
  if (zend_parse_parameters(ZEND_NUM_ARGS(), "|s!", &path, &path_len) == FAILURE)
    return;
  if (c->ctx != NULL) {
    zend_throw_error(NULL, "Swisseph3\\Context is already initialized");
    return;
  }
  c->ctx = swe_ctx_new();
  if (c->ctx == NULL) {
    zend_throw_error(NULL, "Swisseph3\\Context: swe_ctx_new() failed (out of memory)");
    return;
  }
  swe_ctx_set_ephe_path(c->ctx, path);
}

/* If you declare any globals in php_swisseph3.h uncomment this:
ZEND_DECLARE_MODULE_GLOBALS(swisseph3)
*/

/* True global resources - no need for thread safety here */

/* {{{ swisseph3_functions[]
 *
 * Every user visible function must have an entry in swisseph3_functions[].
 */
zend_function_entry swisseph3_functions[] = {
	/**************************** 
	 * exports from sweph.c 
	 ****************************/
	PHP_FE(swe_calc, arginfo_swe_calc)
	PHP_FE(swe_calc_ut, arginfo_swe_calc_ut)
	PHP_FE(swe_calc_pctr, arginfo_swe_calc_pctr)
	PHP_FE(swe_solcross, arginfo_swe_solcross)
	PHP_FE(swe_solcross_ut, arginfo_swe_solcross_ut)
	PHP_FE(swe_mooncross, arginfo_swe_mooncross)
	PHP_FE(swe_mooncross_ut, arginfo_swe_mooncross_ut)
	PHP_FE(swe_mooncross_node, arginfo_swe_mooncross_node)
	PHP_FE(swe_mooncross_node_ut, arginfo_swe_mooncross_node_ut)
	PHP_FE(swe_helio_cross, arginfo_swe_helio_cross)
	PHP_FE(swe_helio_cross_ut, arginfo_swe_helio_cross_ut)
	PHP_FE(swe_fixstar, arginfo_swe_fixstar)
	PHP_FE(swe_fixstar_ut, arginfo_swe_fixstar_ut)
	PHP_FE(swe_fixstar_mag, arginfo_swe_fixstar_mag)
	PHP_FE(swe_fixstar2, arginfo_swe_fixstar2)
	PHP_FE(swe_fixstar2_ut, arginfo_swe_fixstar2_ut)
	PHP_FE(swe_fixstar2_mag, arginfo_swe_fixstar2_mag)
	PHP_FE(swe_close, arginfo_swe_close)
	PHP_FE(swe_set_ephe_path, arginfo_swe_set_ephe_path)
	PHP_FE(swe_set_jpl_file, arginfo_swe_set_jpl_file)
	PHP_FE(swe_get_planet_name, arginfo_swe_get_planet_name)
	PHP_FE(swe_set_topo, arginfo_swe_set_topo)
	PHP_FE(swe_set_sid_mode, arginfo_swe_set_sid_mode)
	PHP_FE(swe_get_ayanamsa, arginfo_swe_get_ayanamsa)
	PHP_FE(swe_get_ayanamsa_ut, arginfo_swe_get_ayanamsa_ut)
	PHP_FE(swe_get_ayanamsa_ex, arginfo_swe_get_ayanamsa_ex)
	PHP_FE(swe_get_ayanamsa_ex_ut, arginfo_swe_get_ayanamsa_ex_ut)
	PHP_FE(swe_get_ayanamsa_name, arginfo_swe_get_ayanamsa_name)
	PHP_FE(swe_version, arginfo_swe_version)
	PHP_FE(swe_get_library_path, arginfo_swe_get_library_path)
	PHP_FE(swe_get_current_file_data, arginfo_swe_get_current_file_data)

	/**************************** 
	 * exports from swedate.c 
	 ****************************/
	PHP_FE(swe_date_conversion, arginfo_swe_date_conversion)
	PHP_FE(swe_julday, arginfo_swe_julday)
	PHP_FE(swe_revjul, arginfo_swe_revjul)
	PHP_FE(swe_jdet_to_utc, arginfo_swe_jdet_to_utc)
	PHP_FE(swe_jdut1_to_utc, arginfo_swe_jdut1_to_utc)
	PHP_FE(swe_utc_to_jd, arginfo_swe_utc_to_jd)
	PHP_FE(swe_utc_time_zone, arginfo_swe_utc_time_zone)
	
	/**************************** 
	 * exports from swehouse.c 
	 ****************************/
	PHP_FE(swe_houses, arginfo_swe_houses)
	PHP_FE(swe_houses_ex, arginfo_swe_houses_ex)
	PHP_FE(swe_houses_ex2, arginfo_swe_houses_ex2)
	PHP_FE(swe_houses_armc, arginfo_swe_houses_armc)
	PHP_FE(swe_houses_armc_ex2, arginfo_swe_houses_armc_ex2)
	PHP_FE(swe_house_pos, arginfo_swe_house_pos)
	PHP_FE(swe_house_name, arginfo_swe_house_name)
	
	/**************************** 
	 * exports from swecl.c 
	 ****************************/
	PHP_FE(swe_gauquelin_sector, arginfo_swe_gauquelin_sector)
	PHP_FE(swe_sol_eclipse_where, arginfo_swe_sol_eclipse_where)
	PHP_FE(swe_sol_eclipse_how, arginfo_swe_sol_eclipse_how)
	PHP_FE(swe_sol_eclipse_when_loc, arginfo_swe_sol_eclipse_when_loc)
	PHP_FE(swe_sol_eclipse_when_glob, arginfo_swe_sol_eclipse_when_glob)
	PHP_FE(swe_lun_occult_where, arginfo_swe_lun_occult_where)
	PHP_FE(swe_lun_occult_when_loc, arginfo_swe_lun_occult_when_loc)
	PHP_FE(swe_lun_occult_when_glob, arginfo_swe_lun_occult_when_glob)
	PHP_FE(swe_lun_eclipse_how, arginfo_swe_lun_eclipse_how)
	PHP_FE(swe_lun_eclipse_when, arginfo_swe_lun_eclipse_when)
	PHP_FE(swe_lun_eclipse_when_loc, arginfo_swe_lun_eclipse_when_loc)
	PHP_FE(swe_pheno, arginfo_swe_pheno)
	PHP_FE(swe_pheno_ut, arginfo_swe_pheno_ut)
	PHP_FE(swe_refrac, arginfo_swe_refrac)
	PHP_FE(swe_refrac_extended, arginfo_swe_refrac_extended)
	PHP_FE(swe_azalt, arginfo_swe_azalt)
	PHP_FE(swe_azalt_rev, arginfo_swe_azalt_rev)
	PHP_FE(swe_rise_trans, arginfo_swe_rise_trans)
	PHP_FE(swe_rise_trans_true_hor, arginfo_swe_rise_trans_true_hor)
	PHP_FE(swe_nod_aps, arginfo_swe_nod_aps)
	PHP_FE(swe_nod_aps_ut, arginfo_swe_nod_aps_ut)
	PHP_FE(swe_get_orbital_elements, arginfo_swe_get_orbital_elements)
	PHP_FE(swe_orbit_max_min_true_distance, arginfo_swe_orbit_max_min_true_distance)
	PHP_FE(swe_heliacal_ut, arginfo_swe_heliacal_ut)
	PHP_FE(swe_heliacal_pheno_ut, arginfo_swe_heliacal_pheno_ut)
	PHP_FE(swe_vis_limit_mag, arginfo_swe_vis_limit_mag)
		
	/**************************** 
	 * exports from swephlib.c 
	 ****************************/
	PHP_FE(swe_deltat, arginfo_swe_deltat)
	PHP_FE(swe_deltat_ex, arginfo_swe_deltat_ex)
	PHP_FE(swe_time_equ, arginfo_swe_time_equ)
	PHP_FE(swe_lmt_to_lat, arginfo_swe_lmt_to_lat)
	PHP_FE(swe_lat_to_lmt, arginfo_swe_lat_to_lmt)
	PHP_FE(swe_sidtime0, arginfo_swe_sidtime0)
	PHP_FE(swe_sidtime, arginfo_swe_sidtime)
	PHP_FE(swe_cotrans, arginfo_swe_cotrans)
	PHP_FE(swe_cotrans_sp, arginfo_swe_cotrans_sp)
	PHP_FE(swe_get_tid_acc, arginfo_swe_get_tid_acc)
	PHP_FE(swe_set_tid_acc, arginfo_swe_set_tid_acc)
	PHP_FE(swe_set_delta_t_userdef, arginfo_swe_set_delta_t_userdef)
	PHP_FE(swe_set_lapse_rate, arginfo_swe_set_lapse_rate)
	PHP_FE(swe_set_interpolate_nut, arginfo_swe_set_interpolate_nut)
	PHP_FE(swe_get_denum, arginfo_swe_get_denum)
	PHP_FE(swe_degnorm, arginfo_swe_degnorm)
	PHP_FE(swe_radnorm, arginfo_swe_radnorm)
	PHP_FE(swe_rad_midp, arginfo_swe_rad_midp)
	PHP_FE(swe_deg_midp, arginfo_swe_deg_midp)
	PHP_FE(swe_split_deg, arginfo_swe_split_deg)

	/******************************************************* 
	 * other functions from swephlib.c;
	 * they are not needed for Swiss Ephemeris,
	 * but may be useful to former Placalc users.
	 ********************************************************/
	PHP_FE(swe_csnorm, arginfo_swe_csnorm)
	PHP_FE(swe_difcsn, arginfo_swe_difcsn)
	PHP_FE(swe_difdegn, arginfo_swe_difdegn)
	PHP_FE(swe_difcs2n, arginfo_swe_difcs2n)
	PHP_FE(swe_difdeg2n, arginfo_swe_difdeg2n)
	PHP_FE(swe_difrad2n, arginfo_swe_difrad2n)
	PHP_FE(swe_csroundsec, arginfo_swe_csroundsec)
	PHP_FE(swe_d2l, arginfo_swe_d2l)
	PHP_FE(swe_day_of_week, arginfo_swe_day_of_week)
	PHP_FE(swe_cs2timestr, arginfo_swe_cs2timestr)
	PHP_FE(swe_cs2lonlatstr, arginfo_swe_cs2lonlatstr)
	PHP_FE(swe_cs2degstr, arginfo_swe_cs2degstr)

//	PHP_FE(confirm_sweph_compiled,	NULL)		/* For testing, remove later. */
	{NULL, NULL, NULL}	/* Must be the last line in swisseph3_functions[] */
};
/* }}} */

/* {{{ swisseph3_module_entry
 */
zend_module_entry swisseph3_module_entry = {
#if ZEND_MODULE_API_NO >= 20010901
	STANDARD_MODULE_HEADER,
#endif
	"swisseph3",
	swisseph3_functions,
	PHP_MINIT(swisseph3),
	NULL, //PHP_MSHUTDOWN(swisseph3),
	NULL, //PHP_RINIT(swisseph3),		/* Replace with NULL if there's nothing to do at request start */
	NULL, //PHP_RSHUTDOWN(swisseph3),	/* Replace with NULL if there's nothing to do at request end */
	PHP_MINFO(swisseph3),
#if ZEND_MODULE_API_NO >= 20010901
	SWISSEPH3_EXTENSION_VERSION, 
#endif
	STANDARD_MODULE_PROPERTIES
};
/* }}} */

#ifdef COMPILE_DL_SWISSEPH3
ZEND_GET_MODULE(swisseph3)
#endif

/* {{{ PHP_INI
 */
/* Remove comments and fill if you need to have entries in php.ini
PHP_INI_BEGIN()
    STD_PHP_INI_ENTRY("swisseph3.global_value",      "42", PHP_INI_ALL, OnUpdateInt, global_value, zend_swisseph3_globals, swisseph3_globals)
    STD_PHP_INI_ENTRY("swisseph3.global_string", "foobar", PHP_INI_ALL, OnUpdateString, global_string, zend_swisseph3_globals, swisseph3_globals)
PHP_INI_END()
*/
/* }}} */

/* {{{ php_swisseph3_init_globals
 */
/* Uncomment this function if you have INI entries
static void php_swisseph3_init_globals(zend_swisseph3_globals *swisseph3_globals)
{
	swisseph3_globals->global_value = 0;
	swisseph3_globals->global_string = NULL;
}
*/
/* }}} */

/* {{{ PHP_MINIT_FUNCTION
 */
PHP_MINIT_FUNCTION(swisseph3)
{
	/* If you have INI entries, uncomment these lines 
	ZEND_INIT_MODULE_GLOBALS(swisseph3, php_swisseph3_init_globals, NULL);
	REGISTER_INI_ENTRIES();
	*/

	/* all constants of swephexp.h (SE_*, SEFLG_*, SEMOD_*), generated by
	 * tools/gen_constants.php into swisseph3_constants.h */
	swisseph3_register_constants(module_number);
	/* the class Swisseph3\Context */
	swisseph3_context_ce = register_class_Swisseph3_Context();
	swisseph3_context_ce->create_object = swisseph3_context_create;
	memcpy(&swisseph3_context_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	swisseph3_context_handlers.offset = offsetof(swisseph3_context, std);
	swisseph3_context_handlers.free_obj = swisseph3_context_free;
	swisseph3_context_handlers.clone_obj = NULL;

	return SUCCESS;
}
/* }}} */

/* {{{ PHP_MSHUTDOWN_FUNCTION
 */
PHP_MSHUTDOWN_FUNCTION(swisseph3)
{
	/* uncomment this line if you have INI entries
	UNREGISTER_INI_ENTRIES();
	*/
	return SUCCESS;
}
/* }}} */

/* Remove if there's nothing to do at request start */
/* {{{ PHP_RINIT_FUNCTION
 */
PHP_RINIT_FUNCTION(swisseph3)
{
	return SUCCESS;
}
/* }}} */

/* Remove if there's nothing to do at request end */
/* {{{ PHP_RSHUTDOWN_FUNCTION
 */
PHP_RSHUTDOWN_FUNCTION(swisseph3)
{
	return SUCCESS;
}
/* }}} */

/* {{{ PHP_MINFO_FUNCTION
 */
PHP_MINFO_FUNCTION(swisseph3)
{
	char version[255];

	swe_version(version);
	php_info_print_table_start();
	php_info_print_table_header(2, "swisseph3 support", "enabled");
	php_info_print_table_row(2, "extension version", SWISSEPH3_EXTENSION_VERSION);
	php_info_print_table_row(2, "Swiss Ephemeris version", version);
	php_info_print_table_row(2, "default ephemeris file path", SE_EPHE_PATH);
	php_info_print_table_end();

	/* Remove comments if you have entries in php.ini
	DISPLAY_INI_ENTRIES();
	*/
}
/* }}} */

/* Joel - Real sweph port goes here */
#ifndef SWI_STAR_LENGTH
# define SWI_STAR_LENGTH 40
#endif
#define MAX_FIXSTAR_NAME (SWI_STAR_LENGTH)

/* Star names. The library reads at most SWI_STAR_LENGTH (40) characters of
 * a star name (swefixstar.c:78) and may write the full name
 * "name,nomenclature" back into the buffer, which must hold twice
 * SE_MAX_STNAME (swephexp.h:300). swisseph3_star() copies the name given
 * by PHP (NULL: none, a planet) into such a buffer, cut to
 * MAX_FIXSTAR_NAME characters. The string of PHP is not changed (until
 * 19 Dec 2026 a long name was cut by writing into it, and two functions
 * copied it with strcpy() into 256 bytes of the stack). */
#define SWISSEPH3_STARBUF (2 * SE_MAX_STNAME + 1)

static char *swisseph3_star(char *star, const char *name, size_t len)
{
  if (name == NULL)
    len = 0;
  if (len > MAX_FIXSTAR_NAME)
    len = MAX_FIXSTAR_NAME;
  if (len > 0)
    memcpy(star, name, len);
  star[len] = '\0';
  return star;
}

/**************************** 
 * exports from sweph.c 
 ****************************/
/* {{{ about pod documentation comments
=pod

=head1 About pod documentation comments

Pod means Plain Old Documentation and comes from the world of Perl, a programming language similar to PHP.
To extract the documentation from this file, type

perldoc sweph.c

see also https://perldoc.perl.org/perlpod
=cut
 }}} */
/* {{{ pod
=pod

=head1 function swe_calc(tjd_et, ipl, iflag)

calculate position of planet ipl with time in Ephemeris Time (TDT)

=head3 Parameters

  double        tjd_et      Julian day in Ephemeris Time.
  int          ipl         Planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]        double	position and speed vector xx
  ['serr']      string	optional error message
  ['rc']        int		return flag, < 0 in case of error

=head3 C declaration

  int swe_calc ( double tjd_et, int ipl, int iflag, double* xx, char* serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(calc)
{
	int rc;
	zend_long ipl, iflag;
	double tjd_et, xx[6] = {0};
	char serr[AS_MAXCH]; 
	int i;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dll",
			&tjd_et, &ipl, &iflag) == FAILURE) {
		return;
	}
	rc = SWE(calc, tjd_et, (int)ipl, (int)iflag, xx, serr);

		/* create an array */
	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_calc_ut(tjd_ut, ipl, iflag)

calculate position of planet ipl with time in Universal Time UT

=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.
  int           ipl         Planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]		position and speed vector xx
  ['serr']		optional error message
  ['rc']		return flag, < 0 in case of error

=head3 C declaration

  int swe_calc_ut ( double tjd_ut, int ipl, int iflag, double* xx, char* serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(calc_ut)
{
	int rc;
	zend_long ipl, iflag;
	double tjd_ut, xx[6] = {0};
	char serr[AS_MAXCH]; 
	int i;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dll",
			&tjd_ut, &ipl, &iflag) == FAILURE) {
		return;
	}
	rc = SWE(calc_ut, tjd_ut, (int)ipl, (int)iflag, xx, serr);

	/* create an array */
	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_calc_pctr(tjd_et, ipl, iplctr, iflag)

calculate position of planet ipl relative to a center object iplctr

=head3 Parameters

  double        tjd_et      Julian day in Ephemeris Time.
  int           ipl         Target planet/body/object number or constant.
  int           iplctr      Center planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]		double	position and speed vector xx
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_calc_pctr ( double tjd_et, int ipl, int iplctr, int iflag, double* xx, char* serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(calc_pctr)
{
	int rc;
	zend_long ipl, iflag, iplctr;
	double tjd_et, xx[6] = {0};
	char serr[AS_MAXCH]; 
	int i;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlll",
			&tjd_et, &ipl, &iplctr, &iflag) == FAILURE) {
		return;
	}
	rc = SWE(calc_pctr, tjd_et, (int)ipl, (int)iplctr, (int)iflag, xx, serr);

		/* create an array */
	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_solcross(x2cross, jd_et, iflag)

computes moment of Sun's crossing over some longitude

=head3 Parameters

  double		x2cross	    zodiac position to be crossed
  double        jd_et      start date in Ephemeris Time.
  int           iflag       Flag bits for computation requirements, e.g.
  		               SEFLG_HELCTR (crossing of Earth instead of Sun)
					   SEFLG_TRUEPOS
					   SEFLG_NONUT
					   SEFLG_EQUATORIAL

=head3 return array

  ['jx']		double	crossing date/time
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  double swe_solcross(double x2cross, double jd_et, int flag, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(solcross)
{
	int rc = 0;
	zend_long iflag;
	double jd_et, jx, x2cross;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddl",
			&x2cross, &jd_et, &iflag) == FAILURE) {
		return;
	}
	jx = SWE(solcross, x2cross, jd_et, iflag,serr);
	if (*serr != '\0' || jx < jd_et) {
	  rc = ERR;
    }
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
}

/* {{{ pod
=pod

=head1 function swe_solcross_ut(x2cross, jd_ut, iflag)

computes moment of Sun's crossing over some longitude

=head3 Parameters

  double		x2cross	    zodiac position to be crossed
  double        jd_ut      start date in Universal Time
  int           iflag       Flag bits for computation requirements, e.g.
  		               SEFLG_HELCTR (crossing of Earth instead of Sun)
					   SEFLG_TRUEPOS
					   SEFLG_NONUT
					   SEFLG_EQUATORIAL

=head3 return array

  ['jx']		double	crossing date/time
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  double swe_solcross_ut(double x2cross, double jd_ut, int flag, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(solcross_ut)
{
	int rc = 0;
	zend_long iflag;
	double jd_ut, jx, x2cross;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddl",
			&x2cross, &jd_ut, &iflag) == FAILURE) {
		return;
	}
	jx = SWE(solcross_ut, x2cross, jd_ut, iflag,serr);
	if (*serr != '\0' || jx < jd_ut) {
	  rc = ERR;
    }
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
}

/* {{{ pod
=pod

=head1 function swe_mooncross(x2cross, jd_et, iflag)

computes moment of Moon's crossing over some longitude

=head3 Parameters

  double		x2cross	    zodiac position to be crossed
  double        jd_et      start date in Ephemeris Time.
  int           iflag       Flag bits for computation requirements, e.g.
  		               SEFLG_HELCTR (crossing of Earth instead of Sun)
					   SEFLG_TRUEPOS
					   SEFLG_NONUT
					   SEFLG_EQUATORIAL

=head3 return array

  ['jx']		double	crossing date/time
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  double swe_mooncross(double x2cross, double jd_et, int flag, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(mooncross)
{
	int rc = 0;
	zend_long iflag;
	double jd_et, jx, x2cross;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddl",
			&x2cross, &jd_et, &iflag) == FAILURE) {
		return;
	}
	jx = SWE(mooncross, x2cross, jd_et, iflag,serr);
	if (*serr != '\0' || jx < jd_et) {
	  rc = ERR;
    }
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
}

/* {{{ pod
=pod

=head1 function swe_mooncross_ut(x2cross, jd_ut, iflag)

computes moment of Moon's crossing over some longitude

=head3 Parameters

  double		x2cross	    zodiac position to be crossed
  double        jd_ut      start date in Universal Time
  int           iflag       Flag bits for computation requirements, e.g.
  		               SEFLG_HELCTR (crossing of Earth instead of Sun)
					   SEFLG_TRUEPOS
					   SEFLG_NONUT
					   SEFLG_EQUATORIAL

=head3 return array

  ['jx']		double	crossing date/time
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  double swe_mooncross_ut(double x2cross, double jd_ut, int flag, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(mooncross_ut)
{
	int rc = 0;
	zend_long iflag;
	double jd_ut, jx, x2cross;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddl",
			&x2cross, &jd_ut, &iflag) == FAILURE) {
		return;
	}
	jx = SWE(mooncross_ut, x2cross, jd_ut, iflag,serr);
	if (*serr != '\0' || jx < jd_ut) {
	  rc = ERR;
    }
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
}

/* {{{ pod
=pod

=head1 function swe_mooncross_node(jd_et, iflag)

computes Moon's crossing its true node, i.e. through zero latitude

=head3 Parameters

  double        jd_et      start date in Ephemeris Time.
  int           iflag       Flag bits for computation requirements, e.g.

=head3 return array

  ['jx']		double	crossing date/time
  ['xlon']		double	longitude at crossing time
  ['xlat']		double	latitude at crossing time (very near zero)
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  double swe_mooncross_node(double jd_et, int flag, double *xlon, double *xlat, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(mooncross_node)
{
	int rc = 0;
	zend_long iflag;
	double jd_et, jx, xlon, xlat;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&jd_et, &iflag) == FAILURE) {
		return;
	}
	jx = SWE(mooncross_node, jd_et, iflag, &xlon, &xlat, serr);
	if (*serr != '\0' || jx < jd_et) {
	  rc = ERR;
    }
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
	add_assoc_double(return_value, "xlon", xlon);
	add_assoc_double(return_value, "xlat", xlat);
}

/* {{{ pod
=pod

=head1 function swe_mooncross_node_ut(jd_ut, iflag)

computes Moon's crossing its true node, i.e. through zero latitude

=head3 Parameters

  double        jd_ut      start date in Universal Time
  int           iflag       Flag bits for computation requirements, e.g.

=head3 return array

  ['jx']		double	crossing date/time
  ['xlon']		double	longitude at crossing time
  ['xlat']		double	latitude at crossing time (very near zero)
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  double swe_mooncross_node_ut(double jd_ut, int flag, double *xlon, double *xlat, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(mooncross_node_ut)
{
	int rc = 0;
	zend_long iflag;
	double jd_ut, jx, xlon, xlat;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&jd_ut, &iflag) == FAILURE) {
		return;
	}
	jx = SWE(mooncross_node_ut, jd_ut, iflag, &xlon, &xlat, serr);
	if (*serr != '\0' || jx < jd_ut) {
	  rc = ERR;
    }
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
	add_assoc_double(return_value, "xlon", xlon);
	add_assoc_double(return_value, "xlat", xlat);
}

/* {{{ pod
=pod

=head1 function swe_helio_cross(ipl, x2cross, jd_et, iflag, dir)

computes a planet's heliocentric  crossing over some longitude

=head3 Parameters

  int			ipl			planet number
  double		x2cross	    zodiac position to be crossed
  double        jd_et      start date in Ephemeris Time.
  int           iflag       Flag bits for computation requirements, e.g.
					   SEFLG_TRUEPOS
					   SEFLG_NONUT
					   SEFLG_EQUATORIAL
  dir    		int			direction of search
							   >= 0    forward in time
							   -1      backward in time

=head3 return array

  ['jx']		double	crossing date/time
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_helio_cross(int ipl, double x2cross, double jd_et, int iflag, int dir, double *jd_cross, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(helio_cross)
{
	int rc = 0;
	zend_long ipl;
	zend_long iflag;
	zend_long dir;
	double jd_et, jx, x2cross;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "lddll",
			&ipl, &x2cross, &jd_et, &iflag, &dir) == FAILURE) {
		return;
	}
	rc = SWE(helio_cross, ipl,x2cross, jd_et, iflag, dir, &jx, serr);
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
}

/* {{{ pod
=pod

=head1 function swe_helio_cross_ut(ipl, x2cross, jd_ut, iflag, dir)

computes a planet's heliocentric  crossing over some longitude

=head3 Parameters

  int			ipl			planet number
  double		x2cross	    zodiac position to be crossed
  double        jd_ut      start date in Universal Time.
  int           iflag       Flag bits for computation requirements, e.g.
					   SEFLG_TRUEPOS
					   SEFLG_NONUT
					   SEFLG_EQUATORIAL
  dir    		int			direction of search
							   >= 0    forward in time
							   -1      backward in time

=head3 return array

  ['jx']		double	crossing date/time
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_helio_cross_ut(int ipl, double x2cross, double jd_ut, int iflag, int dir, double *jd_cross, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(helio_cross_ut)
{
	int rc = 0;
	zend_long ipl;
	zend_long iflag;
	zend_long dir;
	double jd_ut, jx, x2cross;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	jx = 0;
	
	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "lddll",
			&ipl, &x2cross, &jd_ut, &iflag, &dir) == FAILURE) {
		return;
	}
	rc = SWE(helio_cross_ut, ipl,x2cross, jd_ut, iflag, dir, &jx, serr);
	array_init(return_value);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "jx", jx);
}



/* {{{ pod
=pod

=head1 function swe_fixstar(star, tjd_et, iflag)

calculate position of a star with time in Ephemeris Time (TDT)

=head3 Parameters

  string        star        Name of fixed star to be searched, returned name of found star.
  double        tjd_et      Julian day in Ephemeris Time.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]		double	position and speed vector xx
  ['star']		string	returned star name, usually different from input
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_fixstar(char *star, double tjd_et, int32 iflag, double *xx, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(fixstar)
{
	int rc;
	zend_long iflag;
	double tjd_et, xx[6] = {0};
	char *star_ptr = NULL;
	size_t star_len;
	char star[SWISSEPH3_STARBUF], serr[AS_MAXCH];
	int i;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s!dl",
			&star_ptr, &star_len, &tjd_et, &iflag) == FAILURE) {
		return;
	}
	swisseph3_star(star, star_ptr, star_len);
	// php_printf("%s", star);
	rc = SWE(fixstar, star, tjd_et, (int)iflag, xx, serr);
	if (! (iflag & SEFLG_SPEED)) {
		for (i =3; i < 6; i++) xx[i] = 0; 
	}  
	// php_printf("%s %s %d\n", star, serr, rc);

	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "star", star);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_fixstar2(star, tjd_et, iflag)

calculate position of a star with time in Ephemeris Time (TDT)

=head3 Parameters

  string        star        Name of fixed star, or string with line number in star file
  double        tjd_et      Julian day in Ephemeris Time.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]		double	position and speed vector xx
  ['star']		string	returned star name, usually different from input
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_fixstar2(char *star, double tjd_et, int32 iflag, double *xx, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(fixstar2)
{
	int rc;
	zend_long iflag;
	double tjd_et, xx[6] = {0};
	char *star_ptr = NULL;
	size_t star_len;
	char star[SWISSEPH3_STARBUF], serr[AS_MAXCH];
	int i;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s!dl",
			&star_ptr, &star_len, &tjd_et, &iflag) == FAILURE) {
		return;
	}
	swisseph3_star(star, star_ptr, star_len);
	// php_printf("%s", star);
	rc = SWE(fixstar2, star, tjd_et, (int)iflag, xx, serr);
	// php_printf("%s %s %d\n", star, serr, rc);

	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "star", star);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_fixstar_ut(star, tjd_ut, iflag)

calculate position of a star with time in Universal Time (UT)

=head3 Parameters

  string        star        Name of fixed star to be searched, returned name of found star.
  double        tjd_ut      Julian day in Universal Time.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]		double	position and speed vector xx
  ['star']		string	returned star name, usually different from input
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_fixstar_ut(char *star, double tjd_ut, int32 iflag, double *xx, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(fixstar_ut)
{
	int rc;
	zend_long iflag;
	double tjd_ut, xx[6] = {0};
	char *star_ptr = NULL;
	size_t star_len;
	char star[SWISSEPH3_STARBUF], serr[AS_MAXCH];
	int i;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s!dl",
			&star_ptr, &star_len, &tjd_ut, &iflag) == FAILURE) {
		return;
	}
	swisseph3_star(star, star_ptr, star_len);
	rc = SWE(fixstar_ut, star, tjd_ut, (int)iflag, xx, serr);
	if (! (iflag & SEFLG_SPEED)) {
		for (i =3; i < 6; i++) xx[i] = 0; 
	}  

	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "star", star);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_fixstar2_ut(star, tjd_ut, iflag)

calculate position of a star with time in Universal Time (UT)

=head3 Parameters

  string        star        Name of fixed star, or string with line number in star file
  double        tjd_ut      Julian day in Universal Time.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..5]		double	position and speed vector xx
  ['star']		string	returned star name, usually different from input
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

  int swe_fixstar2_ut(char *star, double tjd_ut, int32 iflag, double *xx, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(fixstar2_ut)
{
	int rc;
	zend_long iflag;
	double tjd_ut, xx[6] = {0};
	char *star_ptr = NULL;
	size_t star_len;
	char star[SWISSEPH3_STARBUF], serr[AS_MAXCH];
	int i;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s!dl",
			&star_ptr, &star_len, &tjd_ut, &iflag) == FAILURE) {
		return;
	}
	swisseph3_star(star, star_ptr, star_len);
	rc = SWE(fixstar2_ut, star, tjd_ut, (int)iflag, xx, serr);

  
  
	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xx[i]);
	add_assoc_string(return_value, "star", star);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_fixstar_mag(star)

deliver magnitude of star

=head3 Parameters

  string        star        Name of fixed star to be searched

=head3 return array

  ['mag']		double  star magnitude, in case of success
  ['star']		string	returned star name, usually different from input
  ['rc']		int		return flag, < 0 in case of error
  ['serr']		string	optional error message

=head3 C declaration

  int swe_fixstar_mag(char *star, double *mag, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(fixstar_mag)
{
	int rc;
	double dmag;
	char *star_ptr = NULL;
	size_t  star_len;
	char star[SWISSEPH3_STARBUF], serr[AS_MAXCH];
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s!",
			&star_ptr, &star_len) == FAILURE) {
		return;
	}
	swisseph3_star(star, star_ptr, star_len);
	rc = SWE(fixstar_mag, star, &dmag, serr);

	array_init(return_value);
	if (rc >= 0) 
		add_assoc_double(return_value, "mag", dmag);
	add_assoc_string(return_value, "star", star);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_fixstar2_mag(star)

deliver magnitude of star

=head3 Parameters

  string        star        Name of fixed star to be searched

=head3 return array

  ['mag']		double  star magnitude, in case of success
  ['star']		string	returned star name, usually different from input
  ['rc']		int		return flag, < 0 in case of error
  ['serr']		string	optional error message

=head3 C declaration

  int swe_fixstar2_mag(char *star, double *mag, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(fixstar2_mag)
{
	int rc;
	double dmag;
	char *star_ptr = NULL;
	size_t  star_len;
	char star[SWISSEPH3_STARBUF], serr[AS_MAXCH];
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s!",
			&star_ptr, &star_len) == FAILURE) {
		return;
	}
	swisseph3_star(star, star_ptr, star_len);
	rc = SWE(fixstar2_mag, star, &dmag, serr);

	array_init(return_value);
	if (rc >= 0) 
		add_assoc_double(return_value, "mag", dmag);
	add_assoc_string(return_value, "star", star);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_close()

close SE and release resources

=head3 Parameters (none)

=head3 return (none)

=head3 C declaration

void swe_close()

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(close)
{
	if(ZEND_NUM_ARGS() != 0) { zend_wrong_param_count(); RETURN_THROWS(); }

	SWE0(close);
	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_set_ephe_path(path)

Define the path where SE ephemeris files reside

=head3 Parameters

    string      path        Single directory name or a list of directories, searched in sequence.
                            Null or no argument: the default path (manual 2.2).

=head3 return (none)

=head3 C declaration

void swe_set_ephe_path(char *path);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_ephe_path)
{
	char *arg = NULL;	/* no argument or null: the default path */
	size_t arg_len;

	if(ZEND_NUM_ARGS() > 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "|s!", &arg, &arg_len) == FAILURE) {
		return;
	}
	
	SWE(set_ephe_path, arg);
	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_set_jpl_file(fname)

Define the file name for a JPL ephemeris file, used with flag SEFLG_JPLEPH

=head3 Parameters

    string      fname       File name of JPL ephemeris (must be sibling of ephemeris files).

=head3 return (none)

=head3 C declaration

void swe_set_jpl_file(char *fname);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_jpl_file)
{
	char *arg = NULL;
	size_t arg_len;

	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s", &arg, &arg_len) == FAILURE) {
		return;
	}

	SWE(set_jpl_file, arg);
	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_get_planet_name(ipl)

get the name of a planet, asteroid or fictitious object

=head3 Parameters

    int         ipl         Planet/body/object number or constant.

=head3 return string

In case of error, an error message is returned instead of a planet name.

=head3 C declaration

(char *) swe_get_planet_name(int ipl, char *spname);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(get_planet_name)
{
	zend_long ipl;
	char name[AS_MAXCH];
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &ipl) == FAILURE) {
		return;
	}

	SWE(get_planet_name, (int)ipl, name);

	RETURN_STRING(name);
}

/* {{{ pod
=pod

=head1 function swe_set_topo(geolon, geolat, geoalt)

Set topocentric reference places, used with flag SEFLG_TOPOCTR and some function

=head3 Parameters

    double       geolon      Longitude of location in degrees.
    double       geolat      Latitude of location in degrees.
    double       geoalt      Altitude of location in meters.

=head3 return (none)

=head3 C declaration

void swe_set_topo(double geolon, double geolat, double geoalt)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_topo)
{
	double geo_lon, geo_lat, geo_alt;

	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddd",
		&geo_lon, &geo_lat, &geo_alt) == FAILURE) {
		return;
	}
	SWE(set_topo, geo_lon, geo_lat, geo_alt);
	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_set_sid_mode(sid_mode, t0, ayan_t0)

Set one of the numerous sidereal modes, used with flag SEFLG_SIDEREAL and some functions

=head3 Parameters

    int         sid_mode      Number of constant of ayanamsa to use.
    double      t0            Reference date if using SE_SIDM_USER flag, 0 otherwise.
    double      ayan_t0       Initial value of ayanamsa if using SE_SIDM_USER flag, 0 otherwise.

=head3 return (none)

=head3 C declaration

void swe_set_sid_mode(int32 sid_mode, double t0, double ayan_t0)

=cut
}}} */
SWISSEPH3_CTX_FUNCTION(set_sid_mode)
{
	zend_long sid_mode;
	double t0, ayan_t0;
		
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ldd",
		&sid_mode, &t0, &ayan_t0) == FAILURE) {
		return;
	}
	SWE(set_sid_mode, (int)sid_mode, t0, ayan_t0);
	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_get_ayanamsa (tjd_et)

Compute the ayanamsa without nutation.

=head3 Parameters

    double         tjd_et      Julian day in Ephemeris Time.

=head3 return double

=head3 C declaration

double swe_get_ayanamsa(double tjd_et);

=cut
}}} */
SWISSEPH3_CTX_FUNCTION(get_ayanamsa)
{
	double tjd_et;
		
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
		&tjd_et) == FAILURE) {
		return;
	}
	
	RETURN_DOUBLE(SWE(get_ayanamsa, tjd_et));
}

/* {{{ pod
=pod

=head1 function swe_get_ayanamsa_ex(tjd_et, iflag)

Compute the ayanamsa with or without nutation, depending on flag.

=head3 Parameters

    double      tjd_et      Julian day in Ephemeris Time.
    int         iflag       Flag bits for computation requirements.

=head3 return array

    [
        'daya' => (double) Value of ayanamsa.
        'serr' => (string) Error message or empty string.
    ]

=head3 C declaration

int32 swe_get_ayanamsa_ex(double tjd_et, int32 iflag, double *daya, char *serr);

=cut
}}} */
SWISSEPH3_CTX_FUNCTION(get_ayanamsa_ex)
{
	double tjd_et, daya;
	zend_long iflag;
	int rc;
	char serr[AS_MAXCH];
	*serr = '\0';

	if (ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
		&tjd_et, &iflag) == FAILURE) {
		return;
	}

	rc = SWE(get_ayanamsa_ex, tjd_et, iflag, &daya, serr);

    array_init(return_value);

    add_assoc_double(return_value, "daya", daya);
    add_assoc_long(return_value, "rc", rc);
	if (rc < 0)
		add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_get_ayanamsa_ut(tjd_ut)

Compute the ayanamsa without nutation.

=head3 Parameters

    double         tjd_ut      Julian day in Universal Time.

=head3 return
	
	double

=head3 C declaration

double swe_get_ayanamsa_ut(double tjd_ut);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(get_ayanamsa_ut)
{
	double tjd_ut;
		
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
		&tjd_ut) == FAILURE) {
		return;
	}
	
	RETURN_DOUBLE(SWE(get_ayanamsa_ut, tjd_ut));
}

/* {{{ pod
=pod

=head1 function swe_get_ayanamsa_ex_ut (tjd_ut, iflag)

Get ayanamsa value in current sidereal mode, time in UT

=head3 Parameters

    double      tjd_ut      Julian day in Universal Time.
    int         iflag       Flag bits for computation requirements.

=head3 return array

  ['daya']		double	ayanamsa value
  ['serr']		string	optional error message
  ['rc']		int		return flag, < 0 in case of error

=head3 C declaration

int32 swe_get_ayanamsa_ex_ut(double tjd_ut, int32 iflag, double *daya, char *serr);                 


=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(get_ayanamsa_ex_ut)
{
	double tjd_ut, daya;
	zend_long iflag;
	int rc;
	char serr[AS_MAXCH];
	*serr = '\0';

	if (ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
		&tjd_ut, &iflag) == FAILURE) {
		return;
	}

	rc = SWE(get_ayanamsa_ex_ut, tjd_ut, iflag, &daya, serr);

    array_init(return_value);

    add_assoc_double(return_value, "daya", daya);
    add_assoc_long(return_value, "rc", rc);
	if (rc < 0)
		add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_get_ayanamsa_name (isidmode)

Get ayanamsa name for this  sidereal mode

=head3 Parameters

    int         isidmode      Number or constant of sidereal mode.

=head3 return string

=head3 C declaration

const char *swe_get_ayanamsa_name(int32 isidmode);


=cut
 }}} */
PHP_FUNCTION(swe_get_ayanamsa_name)
{
	zend_long isidmode;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &isidmode) == FAILURE) {
		return;
	}

	RETURN_STRING(swe_get_ayanamsa_name((int)isidmode));
}

/* {{{ pod
=pod

=head1 function swe_version()

find out version number of your Swiss Ephemeris version

=head3 Parameters (none)

=head3 return string

Version information of the Swiss Ephemeris library,
different from the version of this PHP extension.

=head3 C declaration

char *swe_version(char* svers);

=cut
}}} */
PHP_FUNCTION(swe_version)
{
	char name[AS_MAXCH];
	
	if(ZEND_NUM_ARGS() != 0) { zend_wrong_param_count(); RETURN_THROWS(); }

	RETURN_STRING(swe_version(name));
}

/* {{{ pod
=pod

=head1 function swe_get_library_path()

Path to the SE PHP extension library file

=head3 Parameters (none)

=head3 return 

	string	path to currently used library

=head3 C declaration

char *swe_get_library_path(char *spath);

=cut
}}} */
PHP_FUNCTION(swe_get_library_path)
{
    char path[AS_MAXCH];

    if (ZEND_NUM_ARGS() != 0) { zend_wrong_param_count(); RETURN_THROWS(); }

    RETURN_STRING(swe_get_library_path(path));
}

/* {{{ pod
=pod

=head1 function swe_get_current_file_data (ifno)

This is a function mostly for debug purposes. It is also useful to find out the time range offered by
an asteroid file. The function should only be used directly AFTER a successful call to swe_calc() or
swe_fixstar.

It delivers information about the last used file, depending on parameter ifno:

  ifno = 0     planet file sepl_xxx, used for Sun .. Pluto, or jpl file
  ifno = 1     moon file semo_xxx
  ifno = 2     main asteroid file seas_xxx  if such an object was computed
  ifno = 3     other asteroid or planetary moon file, if such object was computed
  ifno = 4     star file

=head3 Parameters 
  
    int		ifno

=head3 return array

  ['path']		string
  ['tfstart']	double
  ['tfend']		double
  ['denum']		int

  In case of error, NULL is returned.

=head3 C declaration

 char * swe_get_current_file_data(int ifno, double *tfstart, double *tfend, int *denum);

=cut
}}} */
SWISSEPH3_CTX_FUNCTION(get_current_file_data)
{
	zend_long ifno;
	int denum;
	double tfstart, tfend;
	char *a = NULL;

	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "l",
			&ifno) == FAILURE) {
		return;
	}

	a = (char *)SWE(get_current_file_data, ifno, &tfstart, &tfend, &denum);
	if (a == NULL) {
		RETURN_NULL();
	} else {
		array_init(return_value);
		add_assoc_string(return_value, "path", a);
		add_assoc_double(return_value, "tfstart", tfstart);
		add_assoc_double(return_value, "tfend", tfend);
		add_assoc_long(return_value, "denum", denum);
    }
}

/**************************** 
 * exports from swedate.c 
 ****************************/

/* {{{ pod
=pod

=head1 function swe_date_conversion (year, month, day, hour, cal_flag)

Converts a calendar date to julian day number tjd, with validity check for date.
Parameter cal_flag is a character, j or g, and not the same as the constants SE_GREG_CAL and
SE_JUL_CAL used in swe_juldate() and swe_revjul()

=head3 Parameters

  int		year
  int		month		(1..12)
  int		day			(1..31)
  double	hour		UT (0.0 .. 23.99999) clock time as double
  string	'j' or 'g' or string beginning with one of these letters

=head3 return value
  
  double|null    converted tjd, or in case of illegal input date, NULL.

=head3 C declaration

  int swe_date_conversion( int y , int m , int d , double utime, char c, double *tjd);


=cut
 }}} */
PHP_FUNCTION(swe_date_conversion)
{
	size_t arg_len;
	int rc;
	zend_long year, month, day;
	double hour, tjd;
	char *gregflag = NULL;

	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "lllds",
			&year, &month, &day, &hour, &gregflag, &arg_len) == FAILURE) {
		return;
	}
	if (arg_len < 1)
		RETURN_NULL();

	rc = swe_date_conversion((int)year, (int)month, (int)day, hour, gregflag[0], &tjd);
	if (rc == OK)
	{
		RETURN_DOUBLE(tjd);
	}
	else
		RETURN_NULL();
}


/* {{{ pod
=pod

=head1 function swe_julday (y, m, d, hour, gregflag)

Converts a calendar date to julian day number tjd, no validity check for date.

=head3 Parameters

  int		year		
  int		month		(1..12)
  int		day			(1..31)
  double	hour		UT (0.0 .. 23.99999) clock time as double
  int		gregflag	SE_GREG_CAL (==1, default) or SE_JUL_CAL (==0)

=head3 return value
  
  double    converted tjd

=head3 C declaration

  double swe_julday(int year, int month, int day, double hour, int gregflag); 


=cut
 }}} */
PHP_FUNCTION(swe_julday)
{
	zend_long year, month, day, gregflag = 1;
	double hour;

	if (ZEND_NUM_ARGS() < 4 || ZEND_NUM_ARGS() > 5) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "llld|l",
			&year, &month, &day, &hour, &gregflag) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(swe_julday((int)year, (int)month, (int)day, hour, (int)gregflag));
}

/* {{{ pod
=pod

=head1 function swe_revjul (jd, gregflag)

Converts julian day number to calendar date

=head3 Parameters

  double	jd		julian day number
  int		gregflag	SE_GREG_CAL (==1, default) or SE_JUL_CAL (==0)

=head3 return array

  ['year']		int
  ['month']		int
  ['day']		int
  ['hour']		double
  ['ihour']		int
  ['imin']		int
  ['isec']		int
  ['dsec']		double

=head3 C declaration

  void swe_revjul ( double jd, int gregflag, int *jyear, int *jmon, int *jday, double *jut);

=cut
 }}} */
PHP_FUNCTION(swe_revjul)
{
	int year, month, day, ihour, imin, isec;
	zend_long gregflag = 1;
	double hour, jd, dmin, dsec;
	
	if (ZEND_NUM_ARGS() < 1 || ZEND_NUM_ARGS() > 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d|l",
			&jd, &gregflag) == FAILURE) {
		return;
	}

	swe_revjul(jd, gregflag, &year, &month, &day, &hour);

    dsec = (hour * 3600) + 0.00005;
    ihour = floor(dsec / 3600);
    dsec -= ihour * 3600;
    imin = floor(dsec / 60);
    dsec -= imin * 60;
    isec = floor(dsec);

	array_init(return_value);

	add_assoc_long(return_value, "year", year);
	add_assoc_long(return_value, "month", month);
	add_assoc_long(return_value, "day", day);
	add_assoc_double(return_value, "hour", hour);
	add_assoc_long(return_value, "ihour", ihour);
	add_assoc_long(return_value, "imin", imin);
	add_assoc_long(return_value, "isec", isec);
	add_assoc_double(return_value, "dsec", dsec);
}

/* {{{ pod
=pod

=head1 function swe_jdet_to_utc (tjd_et, gregflag)

Converts julian day number / time in Ephemeris time to date and time in UTC 

=head3 Parameters

  double	tjd_et		julian day number
  int		gregflag	SE_GREG_CAL (==1) or SE_JUL_CAL (==0)

=head3 return array

  ['year']	int
  ['month']	int
  ['day']	int
  ['hour']	int
  ['min']	int
  ['sec']	double

=head3 C declaration

  void swe_jdet_to_utc (double tjd_et, int32 gregflag, int32 *iyear, int32 *imonth, int32 *iday, int32 *ihour, int32 *imin, double *dsec);


=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(jdet_to_utc)
{
	double tjd_et;
	zend_long gregflag;
	int32 iyear, imonth, iday;
	int32 ihour, imin;
	double dsec;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&tjd_et, &gregflag) == FAILURE) {
		return;
	}
	SWE(jdet_to_utc, tjd_et, (int32)gregflag, &iyear, &imonth, &iday, &ihour, &imin, &dsec);
	
	array_init(return_value);
	add_assoc_long(return_value, "year", iyear);
	add_assoc_long(return_value, "month", imonth);
	add_assoc_long(return_value, "day", iday);
	add_assoc_long(return_value, "hour", ihour);
	add_assoc_long(return_value, "min", imin);
	add_assoc_double(return_value, "sec", dsec);
}

/* {{{ pod
=pod

=head1 function swe_jdut1_to_utc(tjd_ut, gregflag)

Converts julian day number / time in UT to date and time in UTC 

=head3 Parameters

  double    tjd_ut		julian day number and time in UT
  int       gregflag	SE_GREG_CAL (==1) or SE_JUL_CAL (==0)

=head3 return array

  ['year']  int
  ['month'] int
  ['day']   int
  ['hour']  int
  ['min']   int
  ['sec']	double

=head3 C declaration

  void swe_jdut1_to_utc (double tjd_ut, int32 gregflag, int32 *iyear, int32 *imonth, int32 *iday, int32 *ihour, int32 *imin, double *dsec);


=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(jdut1_to_utc)
{
	double tjd_ut;
	zend_long gregflag;
	int32 iyear, imonth, iday;
	int32 ihour, imin;
	double dsec;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&tjd_ut, &gregflag) == FAILURE) {
		return;
	}
	SWE(jdut1_to_utc, tjd_ut, (int32)gregflag, &iyear, &imonth, &iday, &ihour, &imin, &dsec);
	
	array_init(return_value);
	add_assoc_long(return_value, "year", iyear);
	add_assoc_long(return_value, "month", imonth);
	add_assoc_long(return_value, "day", iday);
	add_assoc_long(return_value, "hour", ihour);
	add_assoc_long(return_value, "min", imin);
	add_assoc_double(return_value, "sec", dsec);
}

/* {{{ pod
=pod

=head1 function swe_utc_to_jd(year, month, day, hour, min, dsec, gregflag)

Converts a calendar date to julian day number tjd, no validity check for date.

=head3 Parameters

  int		year
  int		month	(1..12)
  int		day		(1..31)
  int		hour	(0..23)
  int		min		(0..59)
  double	dsec	(0.0 .. 59.99999)
  int		gregflag	SE_GREG_CAL (==1) or SE_JUL_CAL (==0)

=head3 return array

  In case of success

  [0]		double	jd_et	jd in ET (TDT)
  [1]		double	jd_ut	jd in UT (UT1)
  ['rc']	int		0

  In case of error

  ['serr']	string
  ['rc']	int		-1


=head3 C declaration

  int swe_utc_to_jd( int32 iyear, int32 imonth, int32 iday, int32 ihour, int32 imin, double dsec, int32 gregflag, double *dret, char *serr);


=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(utc_to_jd)
{
	zend_long gregflag;
	zend_long iyear, imonth, iday;
	zend_long ihour, imin;
	double dsec, dret[2] = {0};
	char serr[AS_MAXCH];
	int32 rc;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 7) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "llllldl",
			&iyear, &imonth, &iday, &ihour, &imin, &dsec, &gregflag) == FAILURE) {
		return;
	}
	rc = SWE(utc_to_jd, (int32)iyear, (int32)imonth, (int32)iday, (int32)ihour, (int32)imin,
			dsec, (int32)gregflag, dret, serr);
			
	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);
	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);
	} else {
		add_index_double(return_value, 0, dret[0]);
		add_index_double(return_value, 1, dret[1]);
    }
}

/* {{{ pod
=pod

=head1 function swe_utc_time_zone(iyear, imonth, iday, ihour, imin, dsec, d_timezone)

Converts a calendar date in a zone with time offset d_timezone into a calendar date in UT (UT1).

=head3 Parameters

  int		year
  int		month	(1..12)
  int		day		(1..31)
  int		hour	(0..23)
  int		min		(0..59)
  double	dsec	(0.0 .. 59.99999)
  double	d_timezone	offset of time zone to UT, in hours as double

=head3 return array

  ['year']	int
  ['month']	int
  ['day']	int
  ['hour']	int
  ['min']	int
  ['sec']	double

=head3 C declaration

  void swe_utc_time_zone( int32 iyear, int32 imonth, int32 iday, int32 ihour, int32 imin, double dsec, double d_timezone, int32 *iyear_out, int32 *imonth_out, int32 *iday_out, int32 *ihour_out, int32 *imin_out, double *dsec_out); 


=cut
 }}} */
PHP_FUNCTION(swe_utc_time_zone)
{
	zend_long iyear, imonth, iday;
	zend_long ihour, imin;
	double dsec, d_timezone;
	int32 iyear_out, imonth_out, iday_out, ihour_out, imin_out;
	double dsec_out;
	
	if(ZEND_NUM_ARGS() != 7) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "llllldd",
			&iyear, &imonth, &iday, &ihour, &imin, &dsec, &d_timezone) == FAILURE) {
		return;
	}
	swe_utc_time_zone((int32)iyear, (int32)imonth, (int32)iday, (int32)ihour, (int32)imin,
			dsec, d_timezone, &iyear_out, &imonth_out, &iday_out, &ihour_out,
			&imin_out, &dsec_out);
			
			
	array_init(return_value);
	add_assoc_long(return_value, "year", iyear_out);
	add_assoc_long(return_value, "month", imonth_out);
	add_assoc_long(return_value, "day", iday_out);
	add_assoc_long(return_value, "hour", ihour_out);
	add_assoc_long(return_value, "min", imin_out);
	add_assoc_double(return_value, "sec", dsec_out);
}


/**************************** 
 * exports from swehouse.c 
 ****************************/

/* {{{ pod
=pod

=head1 function swe_houses(tjd_ut, geolat, geolon, hsys)

calculates house cusps for given date/time, location and house system

=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.
  double		geolat		latitude -90.00 .. 90.00 (north positive, south negative)
  double		geolon		longitude -180.00 .. 180.00 (east positive, west negative)
  string		hsys		first letter indicates house system, default 'P' for Placidus

=head3 return array

  ['cusps']	array of 13 or 37 doubles
  ['ascmc']	array of 10 doubles
  ['rc']	int	return flag, < 0 in case of error

=head3 C declaration

  int swe_houses( double tjd_ut, double geolat, double geolon, int hsys, double *cusps, double *ascmc);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(houses)
{
	size_t hsys_len;
	int rc;

	char *hsys = NULL;
	double tjd_ut, geolat, geolon;
	double cusps[37] = {0}, ascmc[10] = {0}; 
	int i, houses;
	zval cusps_arr, ascmc_arr;
	
	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddds",
			&tjd_ut, &geolat, &geolon, &hsys, &hsys_len) == FAILURE) {
		return;
	}
	if (hsys_len < 1)
		return;

	rc = SWE(houses, tjd_ut, geolat, geolon, hsys[0], cusps, ascmc);

	/* create 2 index array, and 1 assoc array */
	array_init(return_value);
	array_init(&cusps_arr);
	
	if (hsys[0] == 'G')
		houses = 37;
	else
		houses = 13;
		
	for(i = 0; i < houses; i++)
		add_index_double(&cusps_arr, i, cusps[i]);

	array_init(&ascmc_arr);
	for(i = 0; i < 10; i++)
		add_index_double(&ascmc_arr, i, ascmc[i]);
		
	add_assoc_zval(return_value, "cusps", &cusps_arr);
	add_assoc_zval(return_value, "ascmc", &ascmc_arr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_houses_ex(tjd_ut, iflag, geolat, geolon, hsys)

calculates house cusps for given date/time, location and house system

=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.
  int			iflag
  double		geolat		latitude -90.00 .. 90.00 (north positive, south negative)
  double		geolon		longitude -180.00 .. 180.00 (east positive, west negative)
  string		hsys		first letter indicates house system, default 'P' for Placidus

=head3 return array

  ['cusps']	array of 13 or 37 doubles
  ['ascmc']	array of 10 doubles
  ['rc']	int	return flag, < 0 in case of error

=head3 C declaration

  int swe_houses_ex( double tjd_ut, int iflag, double geolat, double geolon, int hsys, double *cusps, double *ascmc);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(houses_ex)
{
	size_t hsys_len;
	int rc;
	char *hsys = NULL;
	double tjd_ut, geolat, geolon;
	double cusps[37] = {0}, ascmc[10] = {0}; 
	int i, houses;
	zend_long iflag;
	zval cusps_arr, ascmc_arr;
	
	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dldds",
			&tjd_ut, &iflag, &geolat, &geolon, &hsys, &hsys_len) == FAILURE) {
		return;
	}
	if (hsys_len < 1)
		return;

	rc = SWE(houses_ex, tjd_ut, (int)iflag, geolat, geolon, hsys[0], cusps, ascmc);

	/* create 2 index array, and 1 assoc array */
	array_init(return_value);
	array_init(&cusps_arr);
	
	if (hsys[0] == 'G')
		houses = 37;
	else
		houses = 13;
		
	for(i = 0; i < houses; i++)
		add_index_double(&cusps_arr, i, cusps[i]);

	array_init(&ascmc_arr);
	for(i = 0; i < 10; i++)
		add_index_double(&ascmc_arr, i, ascmc[i]);
		
	add_assoc_zval(return_value, "cusps", &cusps_arr);
	add_assoc_zval(return_value, "ascmc", &ascmc_arr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_houses_ex2(tjd_ut, iflag, geolat, geolon, hsys)

calculates house cusps for given date/time, location and house system

=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.
  int			iflag
  double		geolat		latitude -90.00 .. 90.00 (north positive, south negative)
  double		geolon		longitude -180.00 .. 180.00 (east positive, west negative)
  string		hsys		first letter indicates house system, default 'P' for Placidus

=head3 return array

  ['cusps']			array of 13 or 37 doubles
  ['ascmc']			array of 10 doubles
  ['cusp_speed']	array of 13 or 37 doubles
  ['ascmc_speed']	array of 10 doubles
  ['rc']			int	return flag, < 0 in case of error
  ['serr']			string

=head3 C declaration

  int swe_houses_ex2( double tjd_ut, int iflag, double geolat, double geolon, int hsys, double *cusps, double *ascmc, double *cusp_speed, double *ascmc_speed, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(houses_ex2)
{
	size_t hsys_len;
	int rc;
	char *hsys = NULL;
	double tjd_ut, geolat, geolon;
	double cusps[37] = {0}, ascmc[10] = {0}, cusp_speed[37] = {0}, ascmc_speed[10] = {0};
	int i, houses;
	zend_long iflag;
	zval cusps_arr, ascmc_arr, cusp_speed_arr, ascmc_speed_arr;
	char serr[AS_MAXCH];
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dldds",
			&tjd_ut, &iflag, &geolat, &geolon, &hsys, &hsys_len) == FAILURE) {
		return;
	}
	if (hsys_len < 1)
		return;

	rc = SWE(houses_ex2, tjd_ut, (int)iflag, geolat, geolon, hsys[0], cusps, ascmc, cusp_speed, ascmc_speed, serr);

	array_init(return_value);

	array_init(&cusps_arr);
	array_init(&cusp_speed_arr);

	if (hsys[0] == 'G')
		houses = 37;
	else
		houses = 13;

	for (i = 0; i < houses; i++) {
	    add_index_double(&cusps_arr, i, cusps[i]);
	    add_index_double(&cusp_speed_arr, i, cusp_speed[i]);
	}

	array_init(&ascmc_arr);
	array_init(&ascmc_speed_arr);

	for(i = 0; i < 10; i++) {
	    add_index_double(&ascmc_arr, i, ascmc[i]);
	    add_index_double(&ascmc_speed_arr, i, ascmc_speed[i]);
	}

	add_assoc_zval(return_value, "cusps", &cusps_arr);
	add_assoc_zval(return_value, "ascmc", &ascmc_arr);
	add_assoc_zval(return_value, "cusp_speed", &cusp_speed_arr);
	add_assoc_zval(return_value, "ascmc_speed", &ascmc_speed_arr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_houses_armc(armc, geolat, eps, hsys)

calculates house cusps for given armc, latitude, obliquity and house system

=head3 Parameters

  double        armc      	0.00 .. 360.00
  double		geolat		latitude -90.00 .. 90.00 (north positive, south negative)
  double		eps			obliquity of the ecliptic
  string		hsys		first letter indicates house system, default 'P' for Placidus

=head3 return array

  ['cusps']	array of 13 or 37 doubles
  ['ascmc']	array of 10 doubles
  ['rc']	int	return flag, < 0 in case of error

=head3 C declaration

  int swe_houses_armc( double armc, double geolat, double eps, int hsys, double *cusps, double *ascmc);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(houses_armc)
{
	size_t hsys_len;
	int rc;
	char *hsys = NULL;
	double armc, geolat, eps;
	double cusps[37] = {0}, ascmc[10] = {0}; 
	int i, houses;
	zval cusps_arr, ascmc_arr;
	
	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddds",
			&armc, &geolat, &eps, &hsys, &hsys_len) == FAILURE) {
		return;
	}
	if (hsys_len < 1)
		return;

	rc = SWE(houses_armc, armc, geolat, eps, hsys[0], cusps, ascmc);

	/* create 2 index array, and 1 assoc array */
	array_init(return_value);
	array_init(&cusps_arr);
	
	if (hsys[0] == 'G')
		houses = 37;
	else
		houses = 13;
		
	for(i = 0; i < houses; i++)
		add_index_double(&cusps_arr, i, cusps[i]);

	array_init(&ascmc_arr);
	for(i = 0; i < 10; i++)
		add_index_double(&ascmc_arr, i, ascmc[i]);
		
	add_assoc_zval(return_value, "cusps", &cusps_arr);
	add_assoc_zval(return_value, "ascmc", &ascmc_arr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_houses_armc_ex2(armc, geolat, eps, hsys)

calculates house cusps for given armc, latitude, obliquity and house system

=head3 Parameters

  double        armc      	0.00 .. 360.00
  double		geolat		latitude -90.00 .. 90.00 (north positive, south negative)
  double		eps			obliquity of the ecliptic
  string		hsys		first letter indicates house system, default 'P' for Placidus

=head3 return array

  ['cusps']			array of 13 or 37 doubles
  ['ascmc']			array of 10 doubles
  ['cusp_speed']	array of 13 or 37 doubles
  ['ascmc_speed']	array of 10 doubles
  ['rc']			int	return flag, < 0 in case of error
  ['serr']			string

=head3 C declaration

  int swe_houses_armc_ex2( double armc, double geolat, double eps, int hsys, double *cusps, double *ascmc, double *cusp_speed, double *ascmc_speed, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(houses_armc_ex2)
{
	size_t hsys_len;
	int rc;
	char *hsys = NULL;
	double armc, geolat, eps;
	double cusps[37] = {0}, ascmc[10] = {0}, cusp_speed[37] = {0}, ascmc_speed[10] = {0};
	int i, houses;
	zval cusps_arr, ascmc_arr, cusp_speed_arr, ascmc_speed_arr;
	char serr[AS_MAXCH];
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddds",
			&armc, &geolat, &eps, &hsys, &hsys_len) == FAILURE) {
		return;
	}
	if (hsys_len < 1)
		return;

	rc = SWE(houses_armc_ex2, armc, geolat, eps, hsys[0], cusps, ascmc, cusp_speed, ascmc_speed, serr);

	array_init(return_value);

	array_init(&cusps_arr);
	array_init(&cusp_speed_arr);

	if (hsys[0] == 'G')
		houses = 37;
	else
		houses = 13;

	for (i = 0; i < houses; i++) {
	    add_index_double(&cusps_arr, i, cusps[i]);
	    add_index_double(&cusp_speed_arr, i, cusp_speed[i]);
	}

	array_init(&ascmc_arr);
	array_init(&ascmc_speed_arr);

	for (i = 0; i < 10; i++) {
	    add_index_double(&ascmc_arr, i, ascmc[i]);
	    add_index_double(&ascmc_speed_arr, i, ascmc_speed[i]);
	}

	add_assoc_zval(return_value, "cusps", &cusps_arr);
	add_assoc_zval(return_value, "ascmc", &ascmc_arr);
	add_assoc_zval(return_value, "cusp_speed", &cusp_speed_arr);
	add_assoc_zval(return_value, "ascmc_speed", &ascmc_speed_arr);
	add_assoc_long(return_value, "rc", rc);
	add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_house_pos(armc, geolat, eps, hsys, xpin0, xpin1)

calculated house position of object for given armc, latitude, obliquity and house system

=head3 Parameters

  double        armc      	0.00 .. 360.00
  double		geolat		latitude -90.00 .. 90.00 (north positive, south negative)
  double		eps			obliquity of the ecliptic
  string		hsys		first letter indicates house system, default 'P' for Placidus
  double		xpin0		longitude of object
  double		xpin1		latitude of object

=head3 return value

	double		house position

	or, in case of error

	string		error message

=head3 C declaration

  double swe_house_pos(double armc, double geolat, double eps, int hsys, double *xpin, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(house_pos)
{
	size_t hsys_len;
	char *hsys = NULL;
	double armc, geolat, eps, xpin[2], rc;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 6) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dddsdd",
			&armc, &geolat, &eps, &hsys, &hsys_len, &xpin[0], &xpin[1]) == FAILURE) {
		return;
	}
	if (hsys_len < 1)
		return;

	rc = SWE(house_pos, armc, geolat, eps, hsys[0], xpin, serr);

	array_init(return_value);

	if ((rc >= 1.0) && (rc < 13.0))
	{
		RETURN_DOUBLE(rc);
	}
	else
	{
		RETURN_STRING(serr);
	}	
}

/* {{{ pod
=pod

=head1 function swe_house_name(hsys)

Get the name of a house system

=head3 Parameters

  string		hsys		first letter indicates house system, default 'P' for Placidus

=head3 return value

	string		name of house system

	or fail if system unknown.

=head3 C declaration

  char *swe_house_name(int hsys)

=cut
 }}} */
PHP_FUNCTION(swe_house_name)
{
	size_t hsys_len;
	char *hsys = NULL;
	char *name;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s", &hsys, &hsys_len) == FAILURE) {
		return;
	}

	if (hsys_len < 1)
		return;
	name = (char*)swe_house_name(hsys[0]);

	RETURN_STRING(name);
}

/**************************** 
 * exports from swecl.c 
 ****************************/

/* {{{ pod
=pod

=head1 function swe_gauquelin_sector(tjd_ut, ipl, starname, iflag, imeth, geolon, geolat, geoalt, atpress, attemp)

finds the gauquelin sector position of a planet or fixed star at given date/time (UT)

=head3 Parameters

  tjd_ut	double		Julian day number, Universal Time.
  ipl    	int		 Planet 
  star		string   Star name, if a star placement is searched
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))
  imeth   	int      method: 0 = with lat., 1 = without lat., 
					 2 = from rise/set, 3 = from rise/set with refraction 
  double		geolon		longitude
  double		geolat		latitude
  double		geoalt		altitude above sea
  double		atpress		atmospheric pressure
  double		attemp		atmospheric temperature

=head3 return array
      rc => (int)            ERR or OK 
      serr    => (string)         Error string, on error only

	in case of success;
      star    => (string)         Corrected star name, if input starname was given
      gsect    => (double) 


=head3 C declaration

   int swe_gauquelin_sector(double t_ut, int32 ipl, char *starname, int32 iflag, int32 imeth, double *geopos, double atpress, double attemp, double *dgsect, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(gauquelin_sector)
{
	size_t s_len;
	zend_long ipl, iflag, imeth;
	int rc;
	char *starname = NULL;
	double t_ut, geopos[3], atpress, attemp, dgsect;
	char serr[AS_MAXCH]; 
	char star[SWISSEPH3_STARBUF];
	*serr = '\0';
	*star = '\0';
	
	if(ZEND_NUM_ARGS() != 10) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dls!llddddd",
			&t_ut, &ipl, &starname, &s_len, &iflag, &imeth, &geopos[0],
			&geopos[1], &geopos[2], &atpress, &attemp) == FAILURE) {
		return;
	}
	swisseph3_star(star, starname, s_len);
	rc = SWE(gauquelin_sector, t_ut, ipl, star, iflag, imeth, geopos,
			atpress, attemp, &dgsect, serr);

	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);
	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		add_assoc_double(return_value, "gsect", dgsect);
		if (starname != NULL && s_len > 0)
			add_assoc_string(return_value, "star", star);
	}	
}

/* {{{ pod
=pod

=head1 function swe_sol_eclipse_where(tjd_ut, iflag);

Finds the place on earth where the solar eclipse is maximal at a given
time. 

Algorithm for the central line is taken from Montenbruck, pp. 179ff.,
with the exception, that we consider refraction for the maxima of
partial and noncentral eclipses.
Geographical positions are referred to sea level / the mean ellipsoid.

Errors:

 - from uncertainty of JPL-ephemerides (0.01 arcsec): 
      about 40 meters
 - from displacement of shadow points by atmospheric refraction:
      a few meters 
 - from deviation of the geoid from the ellipsoid 
      a few meters
 - from polar motion
      a few meters

 For geographical locations that are interesting for observation, the error is always < 100 m.
 However, if the sun is close to the horizon, all of these errors can grow up to a km or more. 

=head3 Parameters

  tjd_ut	double   Julian day number, Universal Time
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))

=head3 return array

      retflag => (int)            ERR or eclipse type
		 
		 Function returns as 'retflag':
		 -1 (ERR)     on error (e.g. if swe_calc() for sun or moon fails)
		 0            if there is no solar eclipse at tjd
		 SE_ECL_TOTAL
		 SE_ECL_ANNULAR
		 SE_ECL_TOTAL | SE_ECL_CENTRAL
		 SE_ECL_TOTAL | SE_ECL_NONCENTRAL
		 SE_ECL_ANNULAR | SE_ECL_CENTRAL
		 SE_ECL_ANNULAR | SE_ECL_NONCENTRAL
		 SE_ECL_PARTIAL

      serr    => (string)         Error string, on error only
      geopos  => array of 2 doubles, geogr. position where eclipse is maximal
      attr    => array of 11 double:
		 attr[0]        fraction of solar diameter covered by moon (magnitude)
		 attr[1]        ratio of lunar diameter to solar one
		 attr[2]        fraction of solar disc covered by moon (obscuration)
		 attr[3]      diameter of core shadow in km
		 attr[4]        azimuth of sun at tjd
		 attr[5]        true altitude of sun above horizon at tjd
		 attr[6]        apparent altitude of sun above horizon at tjd
		 attr[7]        angular distance of moon from sun in degrees
		 attr[8]        magnitude acc. to NASA;
					  = attr[0] for partial and attr[1] for annular and total eclipses
		 attr[9]        saros series number
		 attr[10]       saros series member number


=head3 C declaration

	int  swe_sol_eclipse_where( double tjd_ut, int32 ifl, double *geopos, double *attr, char *serr) 


=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(sol_eclipse_where)
{
	size_t arg_len;
	zend_long ifl;
	int rc;
	double tjd_ut, geopos[10] = {0}, attr[20] = {0};	/* the library writes attr[0..10] */
	char serr[AS_MAXCH]; 
	int i;
	zval geopos_arr, attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&tjd_ut, &ifl, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(sol_eclipse_where, tjd_ut, ifl, geopos,	attr, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);
	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&geopos_arr);
		for(i = 0; i < 2; i++)
			add_index_double(&geopos_arr, i, geopos[i]);
		array_init(&attr_arr);
		for(i = 0; i < 20; i++)
			add_index_double(&attr_arr, i, attr[i]);
		add_assoc_zval(return_value, "geopos", &geopos_arr);
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}


/* {{{ pod
=pod

=head1 function swe_lun_occult_where(tjd_ut, ipl, star, iflag);

Finds the place on earth where the occultation is maximal at a given
time. 

=head3 Parameters

  tjd_ut	double   Julian day number, Universal Time
  ipl    	int		 Planet occulted
  star		string   Star name, if a star occultation is searched
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))

=head3 return array

      retflag => (int)            ERR or eclipse type
		  There are the following eclipse types for lunar eclipses:
		  SE_ECL_TOTAL, SE_ECL_PARTIAL, SE_ECL_PENUMBRAL
      serr    => (string)         Error string, on error only
      star    => (string)         Corrected star name
      geopos  => array of 2 doubles, geogr. position where eclipse is maximal
      attr    => array of 8 double:
		attr[0] fraction of object's diameter covered by moon (magnitude)
		attr[1] ratio of lunar diameter to object's diameter
		attr[2] fraction of object's disc covered by moon (obscuration)
		attr[3] diameter of core shadow in km
		attr[4] azimuth of object at tjd
		attr[5] true altitude of object above horizon at tjd
		attr[6] apparent altitude of object above horizon at tjd
		attr[7] angular distance of moon from object in degrees


=head3 C declaration

  int swe_lun_occult_where(double tjd, int32 ipl, char *starname, int32 ifl, double *geopos, double *attr, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lun_occult_where)
{
	zend_long ipl, ifl;
	size_t arg_len, s_len;
	double tjd_ut, geopos[10] = {0}, attr[20] = {0};
	char serr[AS_MAXCH], *starname = NULL; 
	char star[SWISSEPH3_STARBUF];
	int i, rc;
	zval geopos_arr, attr_arr;
	*serr = '\0';
	*star = '\0';

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dls!l",
			&tjd_ut, &ipl, &starname, &s_len, &ifl) == FAILURE) {
		return;
	}
	swisseph3_star(star, starname, s_len);
	rc = SWE(lun_occult_where, tjd_ut, ipl, star, ifl, geopos, attr, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc == ERR) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&geopos_arr);
		for(i = 0; i < 2; i++)
			add_index_double(&geopos_arr, i, geopos[i]);
		array_init(&attr_arr);
		for(i = 0; i < 8; i++)
			add_index_double(&attr_arr, i, attr[i]);
		add_assoc_zval(return_value, "geopos", &geopos_arr);
		add_assoc_zval(return_value, "attr", &attr_arr);
		if (starname != NULL && s_len > 0)
			add_assoc_string(return_value, "star", star);
	}
}

/* {{{ pod
=pod

=head1 function swe_sol_eclipse_how(tjd_ut, iflag, geolng, geolat, geoalt);

Computes attributes of a solar eclipse for given tjd, geo. longitude, geo. latitude, and geo. height.

=head3 Parameters

  tjd_ut	double   Julian day number, Universal Time
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))
  geolng    double	 geographic longitude
  geolat    double	 geographic latitude
  geoalt    double	 altitude above sea level, in meters

=head3 return array

      retflag => (int)            ERR or eclipse type
		 SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL
         SE_ECL_NONCENTRAL, 
	     if 0, no eclipse is visible at geogr. position.

      serr    => (string)         Error string, on error only
	  attr   => array of 11 double,
		 attr[0]        fraction of solar diameter covered by moon;
					    with total/annular eclipses, it results in magnitude acc. to IMCCE.
		 attr[1]        ratio of lunar diameter to solar one
		 attr[2]        fraction of solar disc covered by moon (obscuration)
		 attr[3]        diameter of core shadow in km
		 attr[4]        azimuth of sun at tjd
		 attr[5]        true altitude of sun above horizon at tjd
		 attr[6]        apparent altitude of sun above horizon at tjd
		 attr[7]        elongation of moon in degrees
		 attr[8]        magnitude acc. to NASA;
					    = attr[0] for partial and attr[1] for annular and total eclipses
		 attr[9]        saros series number
		 attr[10]       saros series member number

=head3 C declaration

	int swe_sol_eclipse_how( double tjd_ut, int32 ifl, double *geopos, double *attr, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(sol_eclipse_how)
{
	size_t arg_len;
	zend_long ifl; 
	int rc;
	double tjd_ut, geopos[3], attr[20] = {0};	/* the library writes attr[0..10] */
	char serr[AS_MAXCH]; 
	int i;
	zval attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlddd",
			&tjd_ut, &ifl, &geopos[0], &geopos[1], &geopos[2], &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(sol_eclipse_how, tjd_ut, ifl, geopos, attr, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc == ERR)
	{
		add_assoc_string(return_value, "serr", serr);			
	}
	else
	{
		array_init(&attr_arr);
		for(i = 0; i < 20; i++)
			add_index_double(&attr_arr, i, attr[i]);
		
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_sol_eclipse_when_loc(tjd_start, iflag, geopos[0], geopos[1], geopos[2], backw);

When and how is the next solar eclipse at a given geographical position?

=head3 Parameters

  tjd_start	double   Julian day number, Universal Time
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))
  geopos[0] double	 geographic longitude
  geopos[1] double	 geographic latitude
  geopos[2] double	 altitude above sea level, in meters
  backw		int		 search backward in time

=head3 return array

      retflag => (int)            ERR or eclipse type
		 SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL
         SE_ECL_VISIBLE, 
		 SE_ECL_MAX_VISIBLE, 
		 SE_ECL_1ST_VISIBLE, SE_ECL_2ND_VISIBLE
		 SE_ECL_3ST_VISIBLE, SE_ECL_4ND_VISIBLE

      serr    => (string)         Error string, on error only
      tret    => array of 7 double:
		 tret[0]        time of maximum eclipse
		 tret[1]        time of first contact
		 tret[2]        time of second contact
		 tret[3]        time of third contact
		 tret[4]        time of fourth contact
		 tret[5]        time of sun rise between first and fourth contact
		 tret[6]        time of sun set between first and fourth contact
	  attr   => array of 11 double,
		 attr[0]        fraction of solar diameter covered by moon;
					    with total/annular eclipses, it results in magnitude acc. to IMCCE.
		 attr[1]        ratio of lunar diameter to solar one
		 attr[2]        fraction of solar disc covered by moon (obscuration)
		 attr[3]        diameter of core shadow in km
		 attr[4]        azimuth of sun at tjd
		 attr[5]        true altitude of sun above horizon at tjd
		 attr[6]        apparent altitude of sun above horizon at tjd
		 attr[7]        elongation of moon in degrees
		 attr[8]        magnitude acc. to NASA;
					    = attr[0] for partial and attr[1] for annular and total eclipses
		 attr[9]        saros series number
		 attr[10]       saros series member number

=head3 C declaration

	int swe_sol_eclipse_when_loc(double tjd_start, int32 ifl, double *geopos, double *tret, double *attr, int32 backward, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(sol_eclipse_when_loc)
{
	size_t  arg_len;
	zend_long ifl, backward;
	int rc;
	double tjd_start,  geopos[3], tret[10] = {0}, attr[20] = {0};
	char serr[AS_MAXCH]; 
	int i;
	zval tret_arr, attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 6) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dldddl",
			&tjd_start, &ifl, &geopos[0], &geopos[1], &geopos[2], &backward, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(sol_eclipse_when_loc, tjd_start, ifl, geopos, tret, attr, backward, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc == ERR) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&tret_arr);
		for(i = 0; i < 7; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);
		array_init(&attr_arr);
		for(i = 0; i < 11; i++)
			add_index_double(&attr_arr, i, attr[i]);
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_lun_occult_when_loc(tjd_ut, ipl, star, iflag, geopos[0], geopos[1], geopos[2], backw);

Finds the next occultation of a celestial body (ipl or star) by the moon,
for a given place on earth.  

There are the following eclipse types for lunar eclipses:
SE_ECL_TOTAL, SE_ECL_PARTIAL, SE_ECL_PENUMBRAL

=head3 Parameters

  tjd_ut        double          Julian day number, Universal Time
  ipl           int             Planet occulted
  star          string|null     Star name, if a star occultation is searched
  iflag         int             (specify ephemeris to be used, cf. swe_calc( ))
  geopos[0]     double          geographic longitude
  geopos[1]     double          geographic latitude
  geopos[2]     double          altitude above sea level, in meters
  backw         int             search backward in time

	If you want to have only one conjunction 
	of the moon with the body tested, add the following flag:
	backward |= SE_ECL_ONE_TRY. If this flag is not set, 
	the function will search for an occultation until it
	finds one. For bodies with ecliptical latitudes > 5,
	the function may search unsuccessfully until it reaches
	the end of the ephemeris.

=head3 return array

      retflag => (int)            ERR or eclipse type
      serr    => (string)         Error string, on error only
      star    => (string)         Corrected star name, if input parameter is not null.
      tret    => array of 10 double:
		  tret[0] time of maximum eclipse
		  tret[1]
		  tret[2] time of partial phase begin (indices consistent with solar eclipses)
		  tret[3] time of partial phase end
		  tret[4] time of totality begin
		  tret[5] time of totality end
		  tret[6] time of penumbral phase begin
		  tret[7] time of penumbral phase end
		  tret[8] time of moonrise, if it occurs during the eclipse
		  tret[9] time of moonset, if it occurs during the eclipse
	  attr   => array of 20 double, not all are used
	   attr[0] umbral magnitude at tjd
	   attr[1] penumbral magnitude
	   attr[4] azimuth of moon at tjd
	   attr[5] true altitude of moon above horizon at tjd
	   attr[6] apparent altitude of moon above horizon at tjd
	   attr[7] distance of moon from opposition in degrees
	   attr[8] umbral magnitude at tjd (= attr[0])
	   attr[9] saros series number (if available; otherwise -99999999)
	   attr[10] saros series member number (if available; otherwise -99999999) 

=head3 C declaration

  int swe_lun_occult_when_loc(double tjd_start, int32 ipl, char *starname, int32 ifl,
       double *geopos, double *tret, double *attr, int32 backward, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lun_occult_when_loc)
{
	zend_long backward, ipl, ifl;
	int rc;
	size_t arg_len, s_len;
	double tjd_start, geopos[3], tret[10] = {0}, attr[11] = {0};
	char serr[AS_MAXCH], star[SWISSEPH3_STARBUF], *starname = NULL; 
	int i;
	zval tret_arr, attr_arr;
	*serr = '\0';
	*star = '\0';

	if(ZEND_NUM_ARGS() != 8) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dls!ldddl",
			&tjd_start, &ipl, &starname, &s_len, &ifl, &geopos[0], &geopos[1],
			&geopos[2], &backward, &arg_len) == FAILURE) {
		return;
	}
	swisseph3_star(star, starname, s_len);
	rc = SWE(lun_occult_when_loc, tjd_start, ipl, star, ifl, geopos,
			tret, attr, backward, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);
	if (rc == ERR) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&tret_arr);
		for(i = 0; i < 8; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);
		array_init(&attr_arr);
		for(i = 0; i < 10; i++)
			add_index_double(&attr_arr, i, attr[i]);
		if (starname != NULL && s_len > 0)
			add_assoc_string(return_value, "star", star);
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_sol_eclipse_when_glob(tjd_start, iflag, ifltype, backw);

When is the next solar eclipse anywhere on earth?

=head3 Parameters

  tjd_start    double      Julian day number, Universal Time
  iflag     int         (specify ephemeris to be used, cf. swe_calc( ))
  ifltype   int         Eclipse type to be searched; 0 if any type of eclipse is wanted
  backw     int         search backward in time

=head3 return array

      retflag => (int)            ERR or eclipse type
		returns SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL or SE_ECL_ANNULAR_TOTAL
				SE_ECL_CENTRAL
				SE_ECL_NONCENTRAL
      serr    => (string)         Error string, on error only
      tret    => array of 8 double:
        tret[0]	time of maximum eclipse
        tret[1]	time, when eclipse takes place at local apparent noon
		tret[2] time of eclipse begin
		tret[3] time of eclipse end
		tret[4] time of totality begin
		tret[5] time of totality end
		tret[6] time of center line begin
		tret[7] time of center line end
		tret[8] Unused/not implemented.
		tret[9] Unused/not implemented.

=head3 C declaration

  int swe_sol_eclipse_when_glob(double tjd_start, int32 ifl, int32 ifltype, double *tret, int32 backward, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(sol_eclipse_when_glob)
{
	size_t  arg_len;
	zend_long ifl, ifltype, backward;
	double tjd_start, tret[10] = {0};
	char serr[AS_MAXCH]; 
	int rc, i;
	zval tret_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlll",
			&tjd_start, &ifl, &ifltype, &backward, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(sol_eclipse_when_glob, tjd_start, ifl, ifltype,	tret, backward, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc == ERR)
	{
		add_assoc_string(return_value, "serr", serr);			
	}
	else
	{
		array_init(&tret_arr);
		
		for(i = 0; i < 10; i++)
			add_index_double(&tret_arr, i, tret[i]);
			
		add_assoc_zval(return_value, "tret", &tret_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_lun_occult_when_glob(tjd_ut, ipl, star, iflag, ifltype, backw);

Finds the next occultation of a celestial body (ipl or star) by the moon,
no matter where on earth.

There are the following eclipse types for lunar eclipses:
SE_ECL_TOTAL, SE_ECL_PARTIAL, SE_ECL_PENUMBRAL

=head3 Parameters

  tjd_ut        double          Julian day number, Universal Time
  ipl           int             Planet occulted
  star          string|null     Star name, if a star occultation is searched
  iflag         int             (specify ephemeris to be used, cf. swe_calc( ))
  ifltype       int             Eclipse type to be searched; 0 if any type of eclipse is wanted
  backw         int             search backward in time

=head3 return array

      retflag => (int)            ERR or eclipse type
      serr    => (string)         Error string, on error only
      star    => (string)         Corrected star name, if input parameter is not null.
      geopos  => array of 2 doubles, geogr. position where eclipse is maximal
      tret    => array of 8 double:
		tret[0] Time of maximum occultation (UT)
		tret[1] time, when eclipse takes place at local apparent noon
		tret[2] time of eclipse begin
		tret[3] time of eclipse end
		tret[4] time of totality begin
		tret[5] time of totality end
		tret[6] time of center line begin
		tret[7] time of center line end


=head3 C declaration

  int swe_lun_occult_when_glob( double tjd_start, int32 ipl, char *starname, int32 ifl, int32 ifltype, double *tret, int32 backward, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lun_occult_when_glob)
{
	zend_long backward, ipl, ifl, ifltype;
	size_t arg_len, s_len = 0;
	double tjd_start, tret[10] = {0};
	char serr[AS_MAXCH], *starname = NULL; 
	char star[SWISSEPH3_STARBUF];
	int i, rc;
	zval tret_arr;
	*serr = '\0';
	*star = '\0';

	if(ZEND_NUM_ARGS() != 6) { zend_wrong_param_count(); RETURN_THROWS(); }
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dls!lll",
			&tjd_start, &ipl, &starname, &s_len, &ifl, &ifltype, 
			&backward, &arg_len) == FAILURE) {
		return;
	}
	swisseph3_star(star, starname, s_len);
	rc = SWE(lun_occult_when_glob, tjd_start, ipl, star, ifl, ifltype, tret, backward, serr);
	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&tret_arr);
		for(i = 0; i < 10; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);
		if (starname != NULL && s_len > 0)
			add_assoc_string(return_value, "star", star);
	}
}

/* {{{ pod
=pod

=head1 function swe_lun_eclipse_how(tjd_ut, iflag, geopos[0], geopos[1], geopos[2]);

Computes attributes of a lunar eclipse for given tjd and geopos

There are the following eclipse types for lunar eclipses:
SE_ECL_TOTAL, SE_ECL_PARTIAL, SE_ECL_PENUMBRAL

=head3 Parameters

  tjd_ut	double   Julian day number, Universal Time
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))
  geopos[0] double	 geographic longitude
  geopos[1] double	 geographic latitude
  geopos[2] double	 altitude above sea level, in meters

	If you want to have only one conjunction 
	of the moon with the body tested, add the following flag:
	backward |= SE_ECL_ONE_TRY. If this flag is not set, 
	the function will search for an occultation until it
	finds one. For bodies with ecliptical latitudes > 5,
	the function may search unsuccessfully until it reaches
	the end of the ephemeris.

=head3 return array

      retflag => (int)            ERR or eclipse type, 0 if no eclipse
	  serr   => (string)  in case of error
	  attr   => array of 20 double, not all are used
	   attr[0] umbral magnitude at tjd
	   attr[1] penumbral magnitude
	   attr[4] azimuth of moon at tjd
	   attr[5] true altitude of moon above horizon at tjd
	   attr[6] apparent altitude of moon above horizon at tjd
	   attr[7] distance of moon from opposition in degrees
	   attr[8] umbral magnitude at tjd (= attr[0])
	   attr[9] saros series number (if available; otherwise -99999999)
	   attr[10] saros series member number (if available; otherwise -99999999) 

=head3 C declaration

  int int32 CALL_CONV swe_lun_eclipse_how( double tjd_ut, int32 ifl, double *geopos, double *attr, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lun_eclipse_how)
{
	size_t arg_len;
	zend_long  ifl;
	double tjd_ut, geopos[3], attr[20] = {0};
	char serr[AS_MAXCH];
	int i, rc;
	zval attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 5) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlddd",
			&tjd_ut, &ifl, &geopos[0], &geopos[1], &geopos[2], &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(lun_eclipse_how, tjd_ut, ifl, geopos, attr, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&attr_arr);
		for(i = 0; i < 11; i++)
			add_index_double(&attr_arr, i, attr[i]);
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_lun_eclipse_when(tjd_ut, iflag, ifltype, backw);

When is the next lunar eclipse?  

There are the following eclipse types for lunar eclipses:
SE_ECL_TOTAL, SE_ECL_PARTIAL, SE_ECL_PENUMBRAL

=head3 Parameters

  tjd_ut    double      Julian day number, Universal Time
  iflag     int         (specify ephemeris to be used, cf. swe_calc( ))
  ifltype   int         Eclipse type to be searched; 0 if any type of eclipse is wanted
  backw     int         search backward in time

=head3 return array

      retflag => (int)            ERR or eclipse type
      serr    => (string)         Error string, on error only
      tret    => array of 8 double:
        tret[0]	time of maximum eclipse
        tret[1]	(unused ?)
        tret[2]	time of partial phase begin (indices consistent with solar eclipses)
        tret[3]	time of partial phase end
        tret[4]	time of totality begin
        tret[5]	time of totality end
        tret[6]	time of penumbral phase begin
        tret[7]	time of penumbral phase end


=head3 C declaration

  int swe_lun_eclipse_when(double tjd_start, int32 ifl, int32 ifltype, double *tret, int32 backward, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lun_eclipse_when)
{
	size_t arg_len;
	zend_long backward, ifl, ifltype;
	double tjd_start, tret[10] = {0};
	char serr[AS_MAXCH]; 
	int i, rc;
	zval tret_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlll",
			&tjd_start, &ifl, &ifltype, &backward, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(lun_eclipse_when, tjd_start, ifl, ifltype, tret, backward, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);
	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&tret_arr);
		for(i = 0; i < 8; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_lun_eclipse_when_loc(tjd_start, iflag, geopos[0], geopos[1], geopos[2], backw);

When is the next lunar eclipse, observable at a geographic position? 

There are the following eclipse types for lunar eclipses:
SE_ECL_TOTAL, SE_ECL_PARTIAL, SE_ECL_PENUMBRAL

=head3 Parameters

  tjd_start	double   Julian day number, Universal Time
  iflag   	int      (specify ephemeris to be used, cf. swe_calc( ))
  geopos[0] double	 geographic longitude
  geopos[1] double	 geographic latitude
  geopos[2] double	 altitude above sea level, in meters
  backw		int		 search backward in time

=head3 return array

      retflag => (int)            ERR or eclipse type
      serr    => (string)         Error string, on error only
      tret    => array of 10 double:
		  tret[0] time of maximum eclipse
		  tret[1] (unused ?)
		  tret[2] time of partial phase begin (indices consistent with solar eclipses)
		  tret[3] time of partial phase end
		  tret[4] time of totality begin
		  tret[5] time of totality end
		  tret[6] time of penumbral phase begin
		  tret[7] time of penumbral phase end
		  tret[8] time of moonrise, if it occurs during the eclipse
		  tret[9] time of moonset, if it occurs during the eclipse
	  attr   => array of 11 double, not all are used
	   attr[0] umbral magnitude at tjd
	   attr[1] penumbral magnitude
	   attr[4] azimuth of moon at tjd
	   attr[5] true altitude of moon above horizon at tjd
	   attr[6] apparent altitude of moon above horizon at tjd
	   attr[7] distance of moon from opposition in degrees
	   attr[8] umbral magnitude at tjd (= attr[0])
	   attr[9] saros series number (if available; otherwise -99999999)
	   attr[10] saros series member number (if available; otherwise -99999999) 

=head3 C declaration

  int swe_lun_eclipse_when_loc(double tjd_start, int32 ifl, double *geopos, double *tret, double *attr, int32 backward, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lun_eclipse_when_loc)
{
	size_t arg_len;
	zend_long backward, ifl;
	double tjd_start, geopos[3], tret[10] = {0}, attr[20] = {0};
	char serr[AS_MAXCH];
	int i, rc;
	zval tret_arr, attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 6) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dldddl",
			&tjd_start, &ifl, &geopos[0], &geopos[1], &geopos[2], &backward, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(lun_eclipse_when_loc, tjd_start, ifl, geopos, tret, attr, backward, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&tret_arr);

		for(i = 0; i < 10; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);	

		array_init(&attr_arr);

		for(i = 0; i < 11; i++)
			add_index_double(&attr_arr, i, attr[i]);			
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_pheno(tjd_et, ipl, iflag)

function calculates planetary phenomena

=head3 Parameters

  double       tjd_et      Julian day in Ephemeris Time.
  int           ipl         Planet/body/object number or constant.
  int          iflag       Flag bits for computation requirements.

=head3 return array

      retflag => (int)            ERR or used iflag bits

      serr    => (string)         Error string, on error only
	  attr   => array of 6 double,
		attr[0] = phase angle (earth-planet-sun)
		attr[1] = phase (illumined fraction of disc)
		attr[2] = elongation of planet
		attr[3] = apparent diameter of disc
		attr[4] = apparent magnitude
		attr[5] = geocentric horizontal parallax (Moon)

=head3 C declaration

  int swe_pheno(double tjd_et, int32 ipl, int32 iflag, double *attr, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(pheno)
{
	size_t arg_len;
	zend_long  ipl, iflag;
	double tjd_et, attr[20] = {0};
	char serr[AS_MAXCH]; 
	int i, rc;
	zval attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dll",
			&tjd_et, &ipl, &iflag, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(pheno, tjd_et, ipl, iflag, attr, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&attr_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&attr_arr, i, attr[i]);
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_pheno_ut(tjd_ut, ipl, iflag)

function calculates planetary phenomena

=head3 Parameters

  double       tjd_ut      Julian day in Universal Time.
  int           ipl         Planet/body/object number or constant.
  int          iflag       Flag bits for computation requirements.

=head3 return array

      retflag => (int)            ERR or used iflag bits

      serr    => (string)         Error string, on error only
	  attr   => array of 6 double,
		attr[0] = phase angle (earth-planet-sun)
		attr[1] = phase (illumined fraction of disc)
		attr[2] = elongation of planet
		attr[3] = apparent diameter of disc
		attr[4] = apparent magnitude
		attr[5] = geocentric horizontal parallax (Moon)

=head3 C declaration

  int swe_pheno_ut(double tjd_ut, int32 ipl, int32 iflag, double *attr, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(pheno_ut)
{
	size_t arg_len;
	int rc;
	zend_long ipl, iflag;
	double tjd_ut, attr[20] = {0};
	char serr[AS_MAXCH]; 
	int i;
	zval attr_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dll",
			&tjd_ut, &ipl, &iflag, &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(pheno_ut, tjd_ut, ipl, iflag, attr, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&attr_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&attr_arr, i, attr[i]);
		add_assoc_zval(return_value, "attr", &attr_arr);
	}
}

/* {{{ pod
=pod

=encoding utf-8

=head1 function swe_refrac(inalt, atpress, attemp, calc_flag)

Transforms apparent to true altitude and vice-versa.

=head3 Parameters

  double		inalt		altitude of object in degrees 
  double		atpress		atmospheric pressure (hectopascal)
  double		attemp		atmospheric temperature °C
  int           calc_flag   either SE_APP_TO_TRUE or  SE_TRUE_TO_APP

=head3 return value

  double	converted altitude

=head3 C declaration

  double swe_refrac(double inalt, double atpress, double attemp, int32 calc_flag)

=cut
 }}} */
PHP_FUNCTION(swe_refrac)
{
	size_t arg_len; 
	double outalt;
	zend_long calc_flag;
	double inalt, atpress, attemp;

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dddl",
			&inalt, &atpress, &attemp, &calc_flag, &arg_len) == FAILURE) {
		return;
	}
	outalt = swe_refrac(inalt, atpress, attemp, calc_flag);

	RETURN_DOUBLE(outalt);
}

/* {{{ pod
=pod

=head1 function swe_refrac_extended(inalt, geoalt, atpress, attemp, lapse_rate, calc_flag)

Transforms apparent to true altitude and vice-versa.

This function was created thanks to and with the help of the
archaeoastronomer Victor Reijs.

It is more correct and more skilled than the old function swe_refrac():
 - it allows correct calculation of refraction for altitudes above sea > 0,
   where the ideal horizon and planets that are visible may have a 
   negative height. (for swe_refrac(), negative apparent heights do not 
   exist!)
 - it allows to manipulate the refraction constant

=head3 Parameters

  double	inalt		altitude of object in degrees 
  double	geoalt      altitude of observer above sea level in meters 
  double	atpress		atmospheric pressure (hectopascal)
  double	attemp		atmospheric temperature °C
  double	lapse_rate  (dT/dh) [deg K/m]
  int       calc_flag   either SE_APP_TO_TRUE or  SE_TRUE_TO_APP

=head3 return array

  ['rc']	the return value of the C function, a double: for
		SE_TRUE_TO_APP the apparent altitude if the body is above the
		ideal horizon, otherwise the true altitude (the input value);
		for SE_APP_TO_TRUE the true altitude if the input is a
		plausible apparent altitude, otherwise the input altitude
  ['retflag']	the same value
  [0..3]	 array of 4 doubles:
	[0] true altitude, if possible; otherwise input value
	[1] apparent altitude, if possible; otherwise input value
	[2] refraction
	[3] dip of the horizon


=head3 C declaration

  double swe_refrac_extended(double inalt, double geoalt, double atpress, double attemp, double lapse_rate, int32 calc_flag, double *dret)

=cut
 }}} */
PHP_FUNCTION(swe_refrac_extended)
{
	size_t arg_len;
	int i;
	zend_long calc_flag;
	double inalt, geoalt, atpress, lapse_rate, attemp;
	double alt;	/* the return value is the converted altitude, a double */
	double dret[20] = {0};	/* 4 used; the manual says "declare 20 !" */

	if(ZEND_NUM_ARGS() != 6) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dddddl",
			&inalt, &geoalt, &atpress, &attemp, &lapse_rate, &calc_flag, &arg_len) == FAILURE) {
		return;
	}
	alt = swe_refrac_extended(inalt, geoalt, atpress, attemp, lapse_rate, calc_flag, dret);
	array_init(return_value);
	/* "rc" and "retflag" as in php-sweph; until the SE3 port "rc" was the
	 * altitude cut to an int */
	add_assoc_double(return_value, "rc", alt);
	for(i = 0; i < 4; i++)
		add_index_double(return_value, i, dret[i]);
	add_assoc_double(return_value, "retflag", alt);
}

/* {{{ pod
=pod

=head1 function swe_heliacal_ut(tjdstart, geolon, geolat, geoalt, atpress, attemp, athum, atuom, oage, oeyes, omono, ozoom, odia, otrans, objectname, event_type, helflag)

Compute heliacal risings etc. of a planet or star.

If this is too much for you, set all these values to 0.
The software will then set the following defaults:

- Pressure 1013.25, temperature 15, relative humidity 40.
- The values will be modified depending on the altitude of the observer above sea level.

=head3 Parameters

    double      tjdstart        Julian day number of start date for the search, Universal Time.

    double      geolon          Geographic longitude.
    double      geolat          Geographic latitude.
    double      geoalt          Geographic altitude (eye height), in meters.

    double      atpress         Atmospheric pressure in mbar (hPa).
    double      attemp          Atmospheric temperature in C.
    double      athum           Relative humidity in %.
    double      atuom           Unit of measure:
                                < 1 & > 0, then it is the total atmospheric coefficient (ktot)
                                0, then other atmospheric parameters determine the total atmospheric coefficient (ktot)
                                >= 1, then meteorological range (km)

    double      oage            Age of observer in years (default = 36).
    double      oeyes           Snellen ratio of observers eyes (default = 1 = normal).
    double      omono           0 = monocular, 1 = binocular.
    double      ozoom           Telescope magnification: 0 = default to naked eye (binocular), 1 = naked eye.
    double      odia            Optical aperture (telescope diameter) in mm.
    double      otrans          Optical transmission.

    string      objectname      Name string of fixed star or planet.

    int         event_type      Options:
                                SE_HELIACAL_RISING (1): morning first (exists for all visible planets and stars);
                                SE_HELIACAL_SETTING (2): evening last (exists for all visible planets and stars);
                                SE_EVENING_FIRST (3): evening first (exists for Mercury, Venus, and the Moon);
                                SE_MORNING_LAST (4): morning last (exists for Mercury, Venus, and the Moon).

    int         helflag         Ephemeris flag, like iflag in swe_calc(). In addition:
                                SE_HELFLAG_OPTICAL_PARAMS (512);
                                SE_HELFLAG_NO_DETAILS (1024);
                                SE_HELFLAG_VISLIM_DARK (4096);
                                SE_HELFLAG_VISLIM_NOMOON (8192);

=head3 return array

  array of 3 doubles
   [0]: beginning of visibility (Julian day number)
   [1]: optimum visibility (Julian day number; 0 if SE_HELFLAG_AV)
   [2]: end of visibility (Julian day number; 0 if SE_HELFLAG_AV)

=head3 C declaration

  int swe_heliacal_ut(double JDNDaysUTStart, double *dgeo, double *datm, double *dobs, char *ObjectNameIn, int32 TypeEvent, int32 helflag, double *dret, char *serr_ret)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(heliacal_ut)
{
	size_t arg_len;
	int rc;
	double tjdstart, dgeo[3], datm[4], dobs[6], dret[3] = {0};
	char serr[AS_MAXCH], *objectname = NULL; 
	int i;
	size_t olen;
	zend_long event_type, helflag;
	*serr = '\0';
	if(ZEND_NUM_ARGS() != 17) { zend_wrong_param_count(); RETURN_THROWS(); }
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddddddddddddddsll",
			&tjdstart, &dgeo[0], &dgeo[1], &dgeo[2], &datm[0], &datm[1], &datm[2], &datm[3],  &dobs[0], &dobs[1], &dobs[2], &dobs[3], &dobs[4], &dobs[5],  &objectname, &olen, &event_type, &helflag,  &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(heliacal_ut, tjdstart, dgeo, datm, dobs, objectname, event_type, helflag, dret, serr);
	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);
	if (rc == ERR) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		for(i = 0; i < 3 ; i++)
			add_index_double(return_value, i, dret[i]);
	}
}

/* {{{ pod
=pod

=head1 function swe_heliacal_pheno_ut(tjdstart, geolon, geolat, geoalt, atpress, attemp, athum, atuom, oage, oeyes, omono, ozoom, odia, otrans, objectname, event_type, helflag)

Provides data that are relevant for the calculation of heliacal risings and settings.

This function does not provide data of heliacal risings and settings,
just some additional data mostly used for test purposes

=head3 Parameters

	Identical to input parameters of swe_heliacal_ut().

=head3 return array

  array of 30 doubles
	see Programmer's manual and C source code in swehel.c

=head3 C declaration

  int swe_heliacal_pheno_ut(double JDNDaysUT, double *dgeo, double *datm, double *dobs, char *ObjectNameIn, int32 TypeEvent, int32 helflag, double *darr, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(heliacal_pheno_ut)
{
	size_t arg_len;
	int rc;
	double tjdstart, dgeo[3], datm[4], dobs[6], darr[50] = {0};	/* the library writes darr[0..27] */
	char serr[AS_MAXCH], *objectname = NULL; 
	int i;
	size_t olen;
	zend_long event_type, helflag;
	*serr = '\0';
	if(ZEND_NUM_ARGS() != 17) { zend_wrong_param_count(); RETURN_THROWS(); }
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddddddddddddddsll",
			&tjdstart, &dgeo[0], &dgeo[1], &dgeo[2], &datm[0], &datm[1], &datm[2], &datm[3],  &dobs[0], &dobs[1], &dobs[2], &dobs[3], &dobs[4], &dobs[5],  &objectname, &olen, &event_type, &helflag,  &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(heliacal_pheno_ut, tjdstart, dgeo, datm, dobs, objectname, event_type, helflag, darr, serr);
	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);
	if (rc == ERR) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		for(i = 0; i <= 29 ; i++)
			add_index_double(return_value, i, darr[i]);
	}
}

/* {{{ pod
=pod

=head1 function swe_vis_limit_mag(tjdstart, geolon, geolat, geoalt, atpress, attemp, athum, atuom, oage, oeyes, omono, ozoom, odia, otrans, objectname, helflag)

Limiting magnitude in dark skies

=head3 Parameters

    Identical to input parameters of swe_heliacal_ut(), except no `event_type`.

=head3 return array

    [
        0 => (double)   limiting visual magnitude (if dret[0] > magnitude of object, then the object is visible);
        1 => (double)   altitude of object;
        2 => (double)   azimuth of object;
        3 => (double)   altitude of sun;
        4 => (double)   azimuth of sun;
        5 => (double)   altitude of moon;
        6 => (double)   azimuth of moon;
        7 => (double)   magnitude of object;
    ]

=head3 C declaration

  int swe_vis_limit_mag(double tjdut, double *dgeo, double *datm, double *dobs, char *ObjectName, int32 helflag, double *dret, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(vis_limit_mag)
{
	size_t arg_len;
	int rc;
	double tjdstart, dgeo[3], datm[4], dobs[6], darr[8] = {0};
	char serr[AS_MAXCH], *objectname = NULL; 
	int i;
	size_t olen;
	zend_long helflag;
	*serr = '\0';
	if(ZEND_NUM_ARGS() != 16) { zend_wrong_param_count(); RETURN_THROWS(); }
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddddddddddddddsl",
			&tjdstart, &dgeo[0], &dgeo[1], &dgeo[2], &datm[0], &datm[1], &datm[2], &datm[3],  &dobs[0], &dobs[1], &dobs[2], &dobs[3], &dobs[4], &dobs[5],  &objectname, &olen, &helflag,  &arg_len) == FAILURE) {
		return;
	}
	rc = SWE(vis_limit_mag, tjdstart, dgeo, datm, dobs, objectname, helflag, darr, serr);
	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);
	if (rc == ERR) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		for(i = 0; i < 8 ; i++)
			add_index_double(return_value, i, darr[i]);
	}
}

/* {{{ pod
=pod

=head1 function swe_azalt(tjd_ut, calc_flag, geolon, geolat, geoalt, atpress, attemp, xin0, xin1)

Computes azimuth and height, from either ecliptic or equatorial coordinates

=head3 Parameters

  double        tjd_ut      
  int           calc_flag		either SE_ECL2HOR or SE_EQU2HOR
  double		geolon		longitude
  double		geolat		latitude
  double		geoalt		altitude above sea
  double		atpress		atmospheric pressure
  double		attemp		atmospheric temperature
  double		xin0		longitude of object
  double		xin1		latitude of object

=head3 return array

  [0..1]			array of 2 doubles: 
                     xaz[0] = azimuth
					 xaz[1] = true altitude
					 xaz[2] = apparent altitude


=head3 C declaration

  void  swe_azalt( double tjd_ut, int32  calc_flag, double *geopos, double atpress, double attemp, double *xin, double *xaz)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(azalt)
{
	size_t arg_len;
	zend_long calc_flag;
	double tjd_ut, geopos[3], atpress, attemp, xin[2], xaz[3] = {0};
	int i;

	if(ZEND_NUM_ARGS() != 9) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlddddddd",
			&tjd_ut, &calc_flag, 
			&geopos[0], &geopos[1], &geopos[2], 
			&atpress, &attemp,
			&xin[0], &xin[1], 
			&arg_len) == FAILURE) {
		return;
	}
	SWE(azalt, tjd_ut, calc_flag, geopos, atpress, attemp, xin, xaz);

	array_init(return_value);
	for(i = 0; i < 3; i++)
		add_index_double(return_value, i, xaz[i]);
}

/* {{{ pod
=pod

=head1 function swe_azalt_rev(tjd_ut, calc_flag, lng, lat, alt, xin0, xin1)

computes either ecliptical or equatorial coordinates from azimuth and true altitude in degrees.

=head3 Parameters

  double        tjd_ut      
  int           calc_flag   Either SE_HOR2ECL or SE_HOR2EQU
  double        lng         Longitude position of observer.
  double        lat         Latitude position of observer.
  double        alt         Altitude of observer.
  double        xin0        azimuth, in degrees
  double        xin1        true altitude, in degrees

=head3 return array

	array of 2 doubles: 
	 xout[0] = longitude
	 xout[1] = latitude


=head3 C declaration

  void  swe_azalt_rev( double tjd_ut, int32  calc_flag, double *geopos, double *xin, double *xout) 

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(azalt_rev)
{
	size_t arg_len;
	zend_long calc_flag;
	double tjd_ut, geopos[3], xin[2], xout[3] = {0};
	int i;

	if(ZEND_NUM_ARGS() != 7) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlddddd",
			&tjd_ut, &calc_flag, 
			&geopos[0], &geopos[1], &geopos[2], 
			&xin[0], &xin[1], 
			&arg_len) == FAILURE) {
		return;
	}
	SWE(azalt_rev, tjd_ut, calc_flag, geopos, xin, xout);

	array_init(return_value);
	for(i = 0; i < 2; i++)
		add_index_double(return_value, i, xout[i]);
}

/* {{{ pod
=pod

=head1 function swe_rise_trans(tjd_ut, ipl, starname, epheflag, rsmi, geolon, geolat, geoalt, atpress, attemp)

rise, set, and meridian transits of sun, moon, planets, and stars

=head3 Parameters

  double        tjd_ut      
  int           ipl	        planet number
  string        starname	(used instead of planet if not null or empty)
  int           epheflag
  int           rsmi        flag combination, defines what is computed
  double		geolon		longitude
  double		geolat		latitude
  double		geoalt		altitude above sea
  double		atpress		atmospheric pressure
  double		attemp		atmospheric temperature

=head3 return array

  [0..9]			array of 10 doubles
  ['star']	        string, present only if starname was used in call parameters
  ['rc']			int	return flag, < 0 in case of error
  
  in case of error
  ['rc']			int	< 0 in case of error
  ['serr']			string

=head3 C declaration

  int  swe_rise_trans( double tjd_ut, int32 ipl, char *starname, int32 epheflag, int32 rsmi, double *geopos, double atpress, double attemp, double *tret, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(rise_trans)
{
	size_t arg_len, s_len;
	int rc;
	zend_long ipl, epheflag, rsmi;
	double tjd_ut, geopos[3], tret[10] = {0}, atpress, attemp;
	char serr[AS_MAXCH], *starname = NULL; 
	char star[SWISSEPH3_STARBUF];
	int i;
	zval tret_arr;
	*serr = '\0';
	*star = '\0';

	if(ZEND_NUM_ARGS() != 10) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dls!llddddd",
			&tjd_ut, &ipl, &starname, &s_len, &epheflag, &rsmi,
			&(geopos[0]), &(geopos[1]), &(geopos[2]),
			&atpress, &attemp, 
			&arg_len) == FAILURE) {
		return;
	}

	swisseph3_star(star, starname, s_len);
	rc = SWE(rise_trans, tjd_ut, ipl, star, epheflag, rsmi,
			&(geopos[0]), atpress, attemp, tret, serr);

	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);

	if (rc == ERR)
	{
		add_assoc_string(return_value, "serr", serr);			
	}
	else
	{
		array_init(&tret_arr);
		for(i = 0; i < 10; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);
		if (starname != NULL && s_len > 0)
			add_assoc_string(return_value, "star", star);
	}
}

/* {{{ pod
=pod

=head1 function swe_rise_trans_true_hor(tjd_ut, ipl, starname, epheflag, rsmi, geolon, geolat, geoalt, atpress, attemp, horhgt)

rise, set, and meridian transits of sun, moon, planets, and stars

=head3 Parameters

  double        tjd_ut      
  int           ipl	        planet number
  string        starname	(used instead of planet if not null or empty)
  int           epheflag
  int           rsmi        flag combination, defines what is computed
  double		geolon		longitude
  double		geolat		latitude
  double		geoalt		altitude above sea
  double		atpress		atmospheric pressure
  double		attemp		atmospheric temperature
  double		horhgt		height of horizon

=head3 return array

  [0..9]			array of 10 doubles
  ['star']	        string, present only if starname was used in call parameters
  ['rc']			int	return flag, < 0 in case of error
  
  in case of error
  ['rc']			int	< 0 in case of error
  ['serr']			string

=head3 C declaration

  int  swe_rise_trans_true_hor( double tjd_ut, int32 ipl, char *starname, int32 epheflag, int32 rsmi, double *geopos, double atpress, double attemp, double horhgt, double *tret, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(rise_trans_true_hor)
{
	size_t arg_len, s_len;
	int rc;
	zend_long ipl, epheflag, rsmi;
	double tjd_ut, geopos[3], tret[10] = {0}, atpress, attemp, horhgt;
	char serr[AS_MAXCH], *starname = NULL; 
	char star[SWISSEPH3_STARBUF];
	int i;
	zval tret_arr;
	*serr = '\0';
	*star = '\0';

	if(ZEND_NUM_ARGS() != 11) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dls!lldddddd",
			&tjd_ut, &ipl, &starname, &s_len, &epheflag, &rsmi,
			&geopos[0], &geopos[1], &geopos[2],
			&atpress, &attemp, &horhgt,
			&arg_len) == FAILURE) {
		return;
	}
	swisseph3_star(star, starname, s_len);
	rc = SWE(rise_trans_true_hor, tjd_ut, ipl, star, epheflag, rsmi,
			geopos, atpress, attemp, horhgt, tret, serr);

	array_init(return_value);
	add_assoc_long(return_value, "rc", rc);

	if (rc == ERR)
	{
		add_assoc_string(return_value, "serr", serr);			
	}
	else
	{
		array_init(&tret_arr);
		for(i = 0; i < 10; i++)
			add_index_double(&tret_arr, i, tret[i]);
		add_assoc_zval(return_value, "tret", &tret_arr);
		if (starname != NULL && s_len > 0)
			add_assoc_string(return_value, "star", star);
	}
}

/* {{{ pod
=pod

=head1 function swe_nod_aps(tjd_et, ipl, iflag, method)

calculate nodes and apsides 

Detailed documentation in Programmer's manual and in comments in C source file swecl.


=head3 Parameters

  double        tjd_et      Julian day in Ephemeris Time.
  int           ipl         Planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.
  int		    method
  	combination of SE_NODBIT_MEAN, SE_NODBIT_OSCU, SE_NODBIT_OSCU_BAR, SE_NODBIT_FOCAL
	according to the manual (swephprg3 7.1)

=head3 return array

  ['retflag']   int		return flag, < 0 in case of error
  ['serr']      string	optional error message
  ['xnasc']     array of 6 doubles
  ['xndsc']     array of 6 doubles
  ['xperi']     array of 6 doubles
  ['xaphe']     array of 6 doubles

=head3 C declaration

  int swe_nod_aps(double tjd_et, int32 ipl, int32 iflag, int32  method, double *xnasc, double *xndsc, double *xperi, double *xaphe, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(nod_aps)
{
	size_t arg_len;
	int rc;
    zend_long ipl, iflag, method;
	double tjd_et, xnasc[6] = {0}, xndsc[6] = {0}, xperi[6] = {0}, xaphe[6] = {0};
	char serr[AS_MAXCH]; 
	int i;
	zval xnasc_arr, xndsc_arr, xperi_arr, xaphe_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlll",
			&tjd_et, &ipl, &iflag, &method,
			&arg_len) == FAILURE) {
		return;
	}
	rc = SWE(nod_aps, tjd_et, ipl, iflag, method, xnasc, xndsc, xperi, xaphe, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&xnasc_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xnasc_arr, i, xnasc[i]);
		array_init(&xndsc_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xndsc_arr, i, xndsc[i]);
		array_init(&xperi_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xperi_arr, i, xperi[i]);
		array_init(&xaphe_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xaphe_arr, i, xaphe[i]);
		add_assoc_zval(return_value, "xnasc", &xnasc_arr);
		add_assoc_zval(return_value, "xndsc", &xndsc_arr);
		add_assoc_zval(return_value, "xnperi", &xperi_arr);
		add_assoc_zval(return_value, "xnaphe", &xaphe_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_nod_aps_ut(tjd_ut, ipl, iflag, method)

calculate nodes and apsides 

Detailed documentation in Programmer's manual and in comments in C source file swecl.


=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.
  int           ipl         Planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.
  int		    method
  	combination of SE_NODBIT_MEAN, SE_NODBIT_OSCU, SE_NODBIT_OSCU_BAR, SE_NODBIT_FOCAL
	according to the manual (swephprg3 7.1)

=head3 return array

  ['retflag']   int		return flag, < 0 in case of error
  ['serr']      string	optional error message
  ['xnasc']     array of 6 doubles
  ['xndsc']     array of 6 doubles
  ['xperi']     array of 6 doubles
  ['xaphe']     array of 6 doubles

=head3 C declaration

  int swe_nod_aps_ut(double tjd_ut, int32 ipl, int32 iflag, int32  method, double *xnasc, double *xndsc, double *xperi, double *xaphe, char *serr)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(nod_aps_ut)
{
	size_t arg_len;
	int rc;
    zend_long ipl, iflag, method;
	double tjd_ut, xnasc[6] = {0}, xndsc[6] = {0}, xperi[6] = {0}, xaphe[6] = {0};
	char serr[AS_MAXCH]; 
	int i;
	zval xnasc_arr, xndsc_arr, xperi_arr, xaphe_arr;
	*serr = '\0';

	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dlll",
			&tjd_ut, &ipl, &iflag, &method,
			&arg_len) == FAILURE) {
		return;
	}
	rc = SWE(nod_aps_ut, tjd_ut, ipl, iflag, method, xnasc, xndsc, xperi, xaphe, serr);

	array_init(return_value);
	add_assoc_long(return_value, "retflag", rc);

	if (rc < 0) {
		add_assoc_string(return_value, "serr", serr);			
	} else {
		array_init(&xnasc_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xnasc_arr, i, xnasc[i]);
		array_init(&xndsc_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xndsc_arr, i, xndsc[i]);
		array_init(&xperi_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xperi_arr, i, xperi[i]);
		array_init(&xaphe_arr);
		for(i = 0; i < 6; i++)
			add_index_double(&xaphe_arr, i, xaphe[i]);
		add_assoc_zval(return_value, "xnasc", &xnasc_arr);
		add_assoc_zval(return_value, "xndsc", &xndsc_arr);
		add_assoc_zval(return_value, "xnperi", &xperi_arr);
		add_assoc_zval(return_value, "xnaphe", &xaphe_arr);
	}
}

/* {{{ pod
=pod

=head1 function swe_get_orbital_elements(tjd_et, ipl, iflag)

Calculates osculating orbital elements (Kepler elements) of a planet 
or asteroid or the Earth-Moon barycentre. 
The function returns error if called for the Sun, the lunar nodes, or the apsides.

=head3 Parameters

  double        tjd_et      Julian day in Ephemeris Time.
  int           ipl         Planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  [0..16]       array double, with elements
  ['serr']      string	optional error message
  ['rc']        int		return flag, < 0 in case of error

=head3 C declaration

  int swe_get_orbital_elements ( double tjd_et, int ipl, int iflag, double* xx, char* serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(get_orbital_elements)
{
	int rc;
	zend_long ipl, iflag;
	double tjd_et, dret[50] = {0};
	char serr[AS_MAXCH]; 
	int i;
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dll",
			&tjd_et, &ipl, &iflag) == FAILURE) {
		return;
	}
	rc = SWE(get_orbital_elements, tjd_et, (int)ipl, (int)iflag, dret, serr);

		/* create an array */
	array_init(return_value);
	for(i = 0; i < 17; i++)
		add_index_double(return_value, i, dret[i]);
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/* {{{ pod
=pod

=head1 function swe_orbit_max_min_true_distance(tjd_et, ipl, iflag)

This function calculates calculates the maximum possible distance, the
minimum possible distance, and the current true distance of planet, the EMB,
or an asteroid. The calculation can be done either heliocentrically or
geocentrically.

=head3 Parameters

  double        tjd_et      Julian day in Ephemeris Time.
  int           ipl         Planet/body/object number or constant.
  int           iflag       Flag bits for computation requirements.

=head3 return array

  ['dmax']      double
  ['dmin']      double
  ['dtrue']     double
  ['serr']      string	optional error message
  ['rc']        int		return flag, < 0 in case of error

=head3 C declaration

  int swe_orbit_max_min_true_distance ( double tjd_et, int ipl, int iflag, double* xx, char* serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(orbit_max_min_true_distance)
{
	int rc;
	zend_long ipl, iflag;
	double tjd_et, dmax, dmin, dtrue;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }
		
	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dll",
			&tjd_et, &ipl, &iflag) == FAILURE) {
		return;
	}
	rc = SWE(orbit_max_min_true_distance, tjd_et, (int)ipl, (int)iflag, &dmax, &dmin, &dtrue, serr);

		/* create an array */
	array_init(return_value);
	if (rc >= 0) {
		add_assoc_double(return_value, "dmax", dmax);
		add_assoc_double(return_value, "dmin", dmin);
		add_assoc_double(return_value, "dtrue", dtrue);
	}
	add_assoc_string(return_value, "serr", serr);
	add_assoc_long(return_value, "rc", rc);
}

/**************************** 
 * exports from swephlib.c 
 ****************************/

/* {{{ pod
=pod

=head1 function swe_deltat(tjd)

Calculate delta t (difference between UT & ET) from Julian day number.

=head3 Parameters

  double        tjd         Julian day in Universal Time.

=head3 return value

  double        Delta T.

=head3 C declaration

  double swe_deltat(double tjd);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(deltat)
{
	double tjd_ut;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&tjd_ut) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(SWE(deltat, tjd_ut));
}

/* {{{ pod
=pod

=head1 function swe_deltat_ex(tjd, ephe_flag)

Calculate delta t (difference between UT & ET) from Julian day number.

If the function is called with SEFLG_SWIEPH before calling swe_set_ephe_path(),
or with or SEFLG_JPLEPH before calling swe_set_jpl_file(),
then the function returns a warning.

=head3 Parameters

  double        tjd         Julian day in Universal Time.
  int           ephe_flag   Ephemeris flag (one of SEFLG_SWIEPH, SEFLG_JPLEPH, SEFLG_MOSEPH).

=head3 return array

    [
        'dt' => (double) Delta T.
        'serr' => (string) Error string.
    ]

=head3 C declaration

  double swe_deltat_ex(double tjd, int32 ephe_flag, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(deltat_ex)
{
	double tjd_ut, dt;
	zend_long ephe_flag;
	char serr[AS_MAXCH];
	*serr = '\0';

	if (ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&tjd_ut, &ephe_flag) == FAILURE) {
		return;
	}

	dt = SWE(deltat_ex, tjd_ut, ephe_flag, serr);

	array_init(return_value);
	add_assoc_double(return_value, "dt", dt);

	add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_time_equ(tjd_et)

Get the difference between local apparent and local mean time.

=head3 Parameters

  double        tjd_et      Julian day in Ephemeris Time.

=head3 return array

    [
        'rd' => (int) Return code.
        'td' => (double) Local Apparent Time - Local Mean Time.
        'serr' => (string) Error string.
    ]

=head3 C declaration

  int swe_time_equ(double tjd_et, double *e, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(time_equ)
{
	double tjd, te;
	int rc;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&tjd) == FAILURE) {
		return;
	}
	rc = SWE(time_equ, tjd, &te, serr);
	array_init(return_value);
	
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "te", te);
	add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_lmt_to_lat(tjd_lmt, geolon)

Converts Local Mean Time (LMT) to Local Apparent Time (LAT).

=head3 Parameters

  double        tjd_lmt     Julian day in Local Mean Time.
  double        geolon      Longitude of geographic location.

=head3 return array

    [
        'rd' => (int) Return code.
        'tjd_lat' => (double) Local Apparent Time.
        'serr' => (string) Error string.
    ]

=head3 C declaration

  int32 swe_lmt_to_lat(double tjd_lmt, double geolon, double *tjd_lat, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lmt_to_lat)
{
	double tjd_lmt, geolon;
	double tjd_lat;
	int rc;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&tjd_lmt, &geolon) == FAILURE) {
		return;
	}
	rc = SWE(lmt_to_lat, tjd_lmt, geolon, &tjd_lat, serr);
	array_init(return_value);
	
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "tjd_lat", tjd_lat);
	add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_lat_to_lmt(tjd_lat, geolon)

Converts Local Apparent Time (LAT) to Local Mean Time (LMT).

=head3 Parameters

  double        tjd_lat     Julian day in Local Apparent Time.
  double        geolon      Longitude of geographic location.

=head3 return array

    [
        'rd' => (int) Return code.
        'tjd_lmt' => (double) Local Mean Time.
        'serr' => (string) Error string.
    ]

=head3 C declaration

  int32 swe_lat_to_lmt(double tjd_lat, double geolon, double *tjd_lmt, char *serr);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(lat_to_lmt)
{
	double tjd_lmt, tjd_lat, geolon;
	int rc;
	char serr[AS_MAXCH]; 
	*serr = '\0';
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&tjd_lat, &geolon) == FAILURE) {
		return;
	}
	rc = SWE(lat_to_lmt, tjd_lat, geolon, &tjd_lmt, serr);
	array_init(return_value);
	
	add_assoc_long(return_value, "rc", rc);
	add_assoc_double(return_value, "tjd_lmt", tjd_lmt);
	add_assoc_string(return_value, "serr", serr);
}

/* {{{ pod
=pod

=head1 function swe_sidtime0(tjd_ut, eps, nut)

Get sidereal time with user-specified ecliptic obliquity and nutation.

=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.
  double        eps         Obliquity of ecliptic, in degrees.
  double        nut         Nutation in longitude, in degrees.

=head3 return value

    double      Sidereal time in degrees.

=head3 C declaration

  double swe_sidtime0(double tjd_ut, double eps, double nut);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(sidtime0)
{
	double tjd_ut, eps, nut;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddd",
			&tjd_ut, &eps, &nut) == FAILURE) {
		return;
	}
	RETURN_DOUBLE(SWE(sidtime0, tjd_ut, eps, nut));
}

/* {{{ pod
=pod

=head1 function swe_sidtime(tjd_ut)

Get sidereal time (ecliptic obliquity and nutation calculated internally).

=head3 Parameters

  double        tjd_ut      Julian day in Universal Time.

=head3 return value

    double      Sidereal time in degrees.

=head3 C declaration

  double swe_sidtime(double tjd_ut);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(sidtime)
{
	double tjd_ut;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&tjd_ut) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(SWE(sidtime, tjd_ut));
}

/* {{{ pod
=pod

=head1 function swe_cotrans(lng, lat, dist, eps)

Transform coordinates from ecliptic to equatorial, or vice-versa.
Convert equatorial to ecliptic if eps is positive.
Convert ecliptic to equatorial if eps is negative.

=head3 Parameters

  double        lng     Longitude/right ascension position.
  double        lat     Latitude/declination position.
  double        dist    Distance (ignored).
  double        eps     Obliquity of ecliptic, in degrees.

=head3 return array

    [
        0 => (double) Converted longitude/right ascension position.
        1 => (double) Converted latitude/declination position.
        2 => (double) distance (unchanged).
    ]

=head3 C declaration

  void swe_cotrans(double *xpo, double *xpn, double eps);

=cut
 }}} */
PHP_FUNCTION(swe_cotrans)
{
	int i;
	double xpo[3], xpn[3] = {0}, eps;
	
	if(ZEND_NUM_ARGS() != 4) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dddd",
			&xpo[0], &xpo[1], &xpo[2], &eps) == FAILURE) {
		return;
	}
	
	swe_cotrans(xpo, xpn, eps);

	/* create an array */
	array_init(return_value);
	for(i = 0; i < 3; i++)
		add_index_double(return_value, i, xpn[i]);
}

/* {{{ pod
=pod

=head1 function swe_cotrans_sp(lng, lat, dist, lngs, lats, dists, eps)

Transform position and speed coordinates from ecliptic to equatorial, or vice-versa.
Convert equatorial to ecliptic if eps is positive.
Convert ecliptic to equatorial if eps is negative.

=head3 Parameters

  double        lng     Longitude/right ascension.
  double        lat     Latitude/declination.
  double        dist    Distance (ignored).
  double        lngs    Longitude/right ascension velocity.
  double        lat     Latitude/declination velocity.
  double        dists   Distance velocity (ignored).
  double        eps     Obliquity of ecliptic, in degrees.

=head3 return array

    [
        0 => (double) Converted longitude/right ascension value.
        1 => (double) Converted latitude/declination value.
        2 => (double) distance (unchanged).
        3 => (double) Converted longitude/right ascension velocity.
        4 => (double) Converted latitude/declination velocity.
        5 => (double) distance velocity (unchanged).
    ]

=head3 C declaration

  void swe_cotrans_sp(double *xpo, double *xpn, double eps);

=cut
 }}} */
PHP_FUNCTION(swe_cotrans_sp)
{
	int i;
	double xpo[6], xpn[6] = {0}, eps;
	
	if(ZEND_NUM_ARGS() != 7) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ddddddd",
			&xpo[0], &xpo[1], &xpo[2], &xpo[3], &xpo[4], &xpo[5], &eps) == FAILURE) {
		return;
	}
	
	swe_cotrans_sp(xpo, xpn, eps);

	/* create an array */
	array_init(return_value);
	for(i = 0; i < 6; i++)
		add_index_double(return_value, i, xpn[i]);
}

/* {{{ pod
=pod

=head1 function swe_get_tid_acc()

Get tidal acceleration used in swe_deltat().

=head3 Parameters (none)

=head3 return value

    double      Tidal acceleration value.

=head3 C declaration

  double swe_get_tid_acc(void);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(get_tid_acc)
{
	if(ZEND_NUM_ARGS() != 0) { zend_wrong_param_count(); RETURN_THROWS(); }

	RETURN_DOUBLE(SWE0(get_tid_acc));
}

/* {{{ pod
=pod

=head1 function swe_set_tid_acc(t_acc)

Set tidal acceleration used in swe_deltat().

=head3 Parameters

    double      Tidal acceleration.

=head3 return (none)

=head3 C declaration

  void swe_set_tid_acc(double t_acc);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_tid_acc)
{
	double t_acc;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&t_acc) == FAILURE) {
		return;
	}
	SWE(set_tid_acc, t_acc);
	
	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_set_delta_t_userdef(t_acc)

Set fixed Delta T value to be returned by swe_deltat().

=head3 Parameters

    double      Delta T.

=head3 return (none)

=head3 C declaration

  void swe_set_delta_t_userdef(double t_acc);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_delta_t_userdef)
{
	double dt;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&dt) == FAILURE) {
		return;
	}
	SWE(set_delta_t_userdef, dt);

	RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_set_lapse_rate(lapse_rate)

Set the temperature lapse rate dT/dh in K/m (default 0.0065, manual 8.14).
The library uses it only for the dip of the horizon (calc_dip() in
swecl.c): in swe_azalt() when the refracted altitude lies below the dip of
an elevated observer, and in swe_rise_trans_true_hor() with horhgt -100
(the horizon at the dip, swecl.c:4618-4622).

=head3 Parameters

    double      lapse_rate  Lapse rate in K/m.

=head3 return (none)

=head3 C declaration

  void swe_set_lapse_rate(double lapse_rate);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_lapse_rate)
{
  double lapse_rate;
  if (zend_parse_parameters(ZEND_NUM_ARGS(), "d", &lapse_rate) == FAILURE)
    return;
  SWE(set_lapse_rate, lapse_rate);
  RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_set_interpolate_nut(do_interpolate)

Switch the interpolation of the nutation on (true) or off (false, the
default).

=head3 Parameters

    bool        do_interpolate

=head3 return (none)

=head3 C declaration

  void swe_set_interpolate_nut(AS_BOOL do_interpolate);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(set_interpolate_nut)
{
  zend_bool do_interpolate;
  if (zend_parse_parameters(ZEND_NUM_ARGS(), "b", &do_interpolate) == FAILURE)
    return;
  SWE(set_interpolate_nut, do_interpolate ? TRUE : FALSE);
  RETURN_NULL();
}

/* {{{ pod
=pod

=head1 function swe_get_denum()

Get the number of the JPL ephemeris (e.g. 441 for DE441) from which the
ephemeris of the Sun in use was derived.

=head3 Parameters (none)

=head3 return value

    int         DE number.

=head3 C declaration

  int32 swe_get_denum(void);

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(get_denum)
{
  if (zend_parse_parameters_none() == FAILURE)
    return;
  RETURN_LONG(SWE0(get_denum));
}

/* {{{ pod
=pod

=head1 function swe_degnorm(deg)

Normalize degrees to the range >= 0 & < 360.

=head3 Parameters

    double      Degree.

=head3 return value

    double      Normalized degree.

=head3 C declaration

  double swe_degnorm(double x);

=cut
 }}} */
PHP_FUNCTION(swe_degnorm)
{
	double x;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d", &x) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(swe_degnorm(x));
}

/* {{{ pod
=pod

=head1 function swe_radnorm(rad)

Normalize radians to the range >= 0 & < 2 PI.

=head3 Parameters

    double      Radians.

=head3 return value

    double      Normalized radians.

=head3 C declaration

  double swe_radnorm(double x);

=cut
 }}} */
PHP_FUNCTION(swe_radnorm)
{
	double x;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&x) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(swe_radnorm(x));
}

/* {{{ pod
=pod

=head1 function swe_rad_midp(x1, x2)

Calculate a directional midpoint between 2 radian values:

0, 3.14159 => 1.570795
3.14159, 0 => 1.570795

=head3 Parameters

    double      x1      Starting radian value.
    double      x2      Ending radian value.

=head3 return value

    double      Midpoint in radians.

=head3 C declaration

  double swe_rad_midp(double x1, x0);

=cut
 }}} */
PHP_FUNCTION(swe_rad_midp)
{
	double x1, x0;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&x1, &x0) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(swe_rad_midp(x1, x0));
}

/* {{{ pod
=pod

=head1 function swe_deg_midp(x1, x2)

Calculate a directional midpoint between 2 degree values:

0,180 => 90
180,0 => 270

=head3 Parameters

    double      x1      Starting degree value.
    double      x2      Ending degree value.

=head3 return value

    double      Midpoint in degrees.

=head3 C declaration

  double swe_deg_midp(double x1, x0);

=cut
 }}} */
PHP_FUNCTION(swe_deg_midp)
{
	double x1, x0;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&x1, &x0) == FAILURE) {
		return;
	}

	RETURN_DOUBLE(swe_deg_midp(x1, x0));
}

/* {{{ pod
=pod

=head1 function swe_split_deg(ddeg, roundflag)

This function takes a decimal degree number as input and provides sign or nakshatra,
degree, minutes, seconds and fraction of second.

It can also round to seconds, minutes, degrees.

=head3 Parameters

    double      ddeg            Decimal degree value to "split".
    int         roundflag       Default is no rounding; otherwise use flags:
                                SE_SPLIT_DEG_ROUND_SEC
                                SE_SPLIT_DEG_ROUND_MIN
                                SE_SPLIT_DEG_ROUND_DEG
                                SE_SPLIT_DEG_ZODIACAL
                                SE_SPLIT_DEG_NAKSHATRA
                                SE_SPLIT_DEG_KEEP_SIGN

=head3 return array

    [
        'deg' => (int) Integer portion of input value.
        'min' => (int) Minute portion of input value (>= 0 < 60).
        'sec' => (int) Seconds portion of input value (>= 0 < 60).
        'secfr' => (double) Fractional portion of seconds.
        'sgn' => (int) Zodiac sign number; or +/- 1.
    ]

=head3 C declaration

  double swe_split_deg(double ddeg, int32 roundflag, int32 *ideg, int32 *imin, int32 *isec, double *dsecfr, int32 *isgn)

=cut
 }}} */
SWISSEPH3_CTX_FUNCTION(split_deg)
{
	zend_long roundflag;
	double ddeg, dsecfr;
	int ideg, imin, isec, isgn;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dl",
			&ddeg, &roundflag) == FAILURE) {
		return;
	}
	SWE(split_deg, ddeg, (int)roundflag, &ideg, &imin, &isec, &dsecfr, &isgn);
	array_init(return_value);
	add_assoc_long(return_value, "deg", ideg);
	add_assoc_long(return_value, "min", imin);
	add_assoc_long(return_value, "sec", isec);
	add_assoc_double(return_value, "secfr", dsecfr);
	add_assoc_long(return_value, "sgn", isgn);
}

/* {{{ pod
=pod

=head1 function swe_csnorm(p)

Normalize argument into interval [0..DEG360].

=head3 Parameters

    int     p       Input value to normalize to >=0 & < 360.

=head3 return value

    zend_long    Normalized value.

=head3 C declaration

  centisec swe_csnorm(centisec p)

=cut
 }}} */
PHP_FUNCTION(swe_csnorm)
{
	zend_long p;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "l",
			&p) == FAILURE) {
		return;
	}
	RETURN_LONG(swe_csnorm(p));
}

/* {{{ pod
=pod

=head1 function swe_difcsn(p1, p2)

Distance in centisecs p1 - p2 normalized to [0..360].

=head3 Parameters

    int     p1      Starting position.
    int     p2      Ending position.

=head3 return value

    zend_long    Normalized distance.

=head3 C declaration

  centisec swe_difcsn(centisec p1, centisec p2)

=cut
 }}} */
PHP_FUNCTION(swe_difcsn)
{
	zend_long p1, p2;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll",
			&p1, &p2) == FAILURE) {
		return;
	}
	RETURN_LONG(swe_difcsn((int)p1, (int)p2));
}

/* {{{ pod
=pod

=head1 function swe_difdegn(p1, p2)

Distance in degrees.

=head3 Parameters

    double     p1      Starting position.
    double     p2      Ending position.

=head3 return value

    double    Normalized distance.

=head3 C declaration

  double swe_difdegn(double p1, double p2);

=cut
 }}} */
PHP_FUNCTION(swe_difdegn)
{
	double p1, p2;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&p1, &p2) == FAILURE) {
		return;
	}
	RETURN_DOUBLE(swe_difdegn(p1, p2));
}

/* {{{ pod
=pod

=head1 function swe_difcs2n(p1, p2)

Distance in centisecs p1 - p2 normalized to [-180..180].

=head3 Parameters

    int     p1      Starting position.
    int     p2      Ending position.

=head3 return value

    int    Normalized distance.

=head3 C declaration

  centisec swe_difcs2n(centisec p1, centisec p2);

=cut
 }}} */
PHP_FUNCTION(swe_difcs2n)
{
	zend_long p1, p2;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll",
			&p1, &p2) == FAILURE) {
		return;
	}
	RETURN_LONG(swe_difcs2n((int)p1, (int)p2));
}

/* {{{ pod
=pod

=head1 function swe_difdeg2n(p1, p2)

Distance in degrees p1 - p2 normalized to [-180..180].

=head3 Parameters

    double     p1      Starting position.
    double     p2      Ending position.

=head3 return value

    double    Normalized distance.

=head3 C declaration

  double swe_difdeg2n(double p1, double p2);

=cut
 }}} */
PHP_FUNCTION(swe_difdeg2n)
{
	double p1, p2;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&p1, &p2) == FAILURE) {
		return;
	}
	RETURN_DOUBLE(swe_difdeg2n(p1, p2));
}

/* {{{ pod
=pod

=head1 function swe_difrad2n(p1, p2)

Distance in radians p1 - p2 normalized to [-PI..PI].

=head3 Parameters

    double     p1      Starting position.
    double     p2      Ending position.

=head3 return value

    double    Normalized distance.

=head3 C declaration

  double swe_difrad2n(double p1, double p2);

=cut
 }}} */
PHP_FUNCTION(swe_difrad2n)
{
	double p1, p2;
	
	if(ZEND_NUM_ARGS() != 2) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "dd",
			&p1, &p2) == FAILURE) {
		return;
	}
	RETURN_DOUBLE(swe_difrad2n(p1, p2));
}

/* {{{ pod
=pod

=head1 function swe_csroundsec(x)

Round second, but at 29.5959 always down.

=head3 Parameters

    int     x      Second value.

=head3 return value

    int    Rounded value.

=head3 C declaration

  centisec swe_csroundsec(centisec x);

=cut
 }}} */
PHP_FUNCTION(swe_csroundsec)
{
	zend_long x;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "l",
			&x) == FAILURE) {
		return;
	}
	RETURN_LONG(swe_csroundsec((int)x));
}

/* {{{ pod
=pod

=head1 function swe_d2l(x)

Double to long with rounding, no overflow check.

=head3 Parameters

    double     x      Value to round.

=head3 return value

    int    Rounded value.

=head3 C declaration

  zend_long swe_d2l(double x);

=cut
 }}} */
PHP_FUNCTION(swe_d2l)
{
	double x;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&x) == FAILURE) {
		return;
	}
	RETURN_LONG(swe_d2l(x));
}

/* {{{ pod
=pod

=head1 function swe_day_of_week(jd)

Get day of week from Julian day, expressed as integer (0 = Monday, 6 = Sunday).

=head3 Parameters

    double     jd      Julian day number.

=head3 return value

    int    Day of week.

=head3 C declaration

  int swe_day_of_week(double jd);

=cut
 }}} */
PHP_FUNCTION(swe_day_of_week)
{
	double jd;
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "d",
			&jd) == FAILURE) {
		return;
	}
	RETURN_LONG(swe_day_of_week(jd));
}

/* {{{ pod
=pod

=head1 function swe_cs2timestr(t, sep, suppressZero)

Centiseconds -> time string.

=head3 Parameters

    int     t               Time in centiseconds.
    int     sep             ASCII code of character to use as separator.
    int     suppressZero    Remove trailing zeros (default is to show them).

=head3 return value

    string    Time as string.

=head3 C declaration

  char * swe_cs2timestr(CSEC t, int sep, AS_BOOL suppressZero, char *a);

=cut
 }}} */
PHP_FUNCTION(swe_cs2timestr)
{
	zend_long t, sep, suppressZero;
	char a[AS_MAXCH];
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "lll",
			&t, &sep, &suppressZero) == FAILURE) {
		return;
	}

	RETURN_STRING(swe_cs2timestr((int)t, (int)sep, (int)suppressZero, a));
}

/* {{{ pod
=pod

=head1 function swe_cs2lonlatstr(t, pchar, mchar)

Centiseconds -> longitude or latitude string.

	typical use for longitude: swe_cs2lonlatstr(cs, 'e', 'w')
	typical use for latitude: swe_cs2lonlatstr(cs, 'n', 's')

=head3 Parameters

    int     t       Longitude/latitude value in centiseconds.
    string  pchar   Spacing character after degree notation.
    string  mchar   Spacing character after degree notation, if value is negative.

=head3 return value

    string    Longitude/latitude value as string.

=head3 C declaration

  char * swe_cs2lonlatstr(CSEC t, char pchar, char mchar, char *s);

=cut
 }}} */
PHP_FUNCTION(swe_cs2lonlatstr)
{
	zend_long t;
	size_t pchar_len, mchar_len;
	char s[AS_MAXCH], *pchar = NULL, *mchar = NULL;
	
	if(ZEND_NUM_ARGS() != 3) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "lss",
			&t, &pchar, &pchar_len, &mchar, &mchar_len) == FAILURE) {
		return;
	}
	if ((pchar_len < 1) || (mchar_len < 1))
		return;

	RETURN_STRING(swe_cs2lonlatstr((int)t, pchar[0], mchar[0], s));
}

/* {{{ pod
=pod

=head1 function swe_cs2degstr(t)

Centiseconds -> degrees string.

=head3 Parameters

    int     t       Degree value in centiseconds.

=head3 return value

    string    Degree string.

=head3 C declaration

  char * swe_cs2degstr(CSEC t, char *a);

=cut
 }}} */
PHP_FUNCTION(swe_cs2degstr)
{
	zend_long t;
	char a[AS_MAXCH];
	
	if(ZEND_NUM_ARGS() != 1) { zend_wrong_param_count(); RETURN_THROWS(); }

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "l",
			&t) == FAILURE) {
		return;
	}

	RETURN_STRING(swe_cs2degstr((int)t, a));
}


#if 0
/* Remove the following function when you have succesfully modified config.m4
   so that your module can be compiled into PHP, it exists only for testing
   purposes. */

/* Every user-visible function in PHP should document itself in the source */
/* {{{ proto string confirm_swisseph3_compiled(string arg)
   Return a string to confirm that the module is compiled in */
PHP_FUNCTION(confirm_swisseph3_compiled)
{
	char *arg = NULL;
	int arg_len, len;
	char string[256];

	if (zend_parse_parameters(ZEND_NUM_ARGS(), "s", &arg, &arg_len) == FAILURE) {
		return;
	}

	len = sprintf(string, "Congratulations! You have successfully modified ext/%.78s/config.m4. Module %.78s is now compiled into PHP.", "swisseph3", arg);
	RETURN_STRINGL(string, len);
}
#endif

/* }}} */
/* The previous line is meant for vim and emacs, so it can correctly fold and 
   unfold functions in source code. See the corresponding marks just before 
   function definition, where the functions purpose is also documented. Please 
   follow this convention for the convenience of others editing your code.
*/


/*
 * Local variables:
 * tab-width: 4
 * c-basic-offset: 4
 * End:
 * vim600: noet sw=4 ts=4 fdm=marker
 * vim<600: noet sw=4 ts=4
 */
