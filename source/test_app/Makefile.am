bin_PROGRAMS = bhaul-mon-dev ext_svc_ping

AM_CFLAGS = -I$(top_srcdir)/source/ext_svc/inc -I$(top_srcdir)/source/utils/inc
AM_LDFLAGS = -L${top_builddir}/source/utils/.libs/ \
             -L${top_builddir}/source/ext_svc/.libs \
             -lext-svc-utils -lmesh-ext-svc
bhaul_mon_dev_SOURCES =  test_app_main.c

ext_svc_ping_SOURCES = test_ping.c
