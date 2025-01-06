AC_PREREQ([2.71])
AC_INIT([rdk-extender],[1.0],[BUG-REPORT-ADDRESS])
AM_INIT_AUTOMAKE([foreign subdir-objects])
LT_INIT

AC_PREFIX_DEFAULT(`pwd`)
AC_ENABLE_SHARED
AC_DISABLE_STATIC

AC_CONFIG_HEADERS([config.h])
AC_CONFIG_MACRO_DIR([m4])

AC_PROG_CC
AC_PROG_CXX
AC_PROG_INSTALL
AM_PROG_CC_C_O

# Checks for header files.
AC_CHECK_HEADERS([stdlib.h string.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_HEADER_STDBOOL
AC_C_INLINE

# Checks for library functions.
AC_FUNC_MALLOC

PKG_CHECK_MODULES([GLIB], [glib-2.0])

AC_SUBST([GLIB_CFLAGS])

AC_CONFIG_FILES(
    source/utils/Makefile
    source/ext_svc/Makefile
    source/ccsp/Makefile
    source/test_app/Makefile
    source/Makefile
    Makefile
)

AC_SUBST(UNIT_TEST_DOCKER_SUPPORT)
AC_OUTPUT
