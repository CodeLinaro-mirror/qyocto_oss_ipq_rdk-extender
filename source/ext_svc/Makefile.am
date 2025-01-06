lib_LTLIBRARIES = libmesh-ext-svc.la
libmesh_ext_svc_la_SOURCES = src/extender_services.c src/nl80211_utils.c src/icmp_ping.c \
                             platform/qca_rdkb.c
libmesh_ext_svc_la_LDFLAGS = -shared -fPIC -lcjson -lnl-3 -lnl-route-3 \
                             -L${top_builddir}/source/utils/.libs/ -lext-svc-utils
libmesh_ext_svc_la_CFLAGS =  -I$(top_srcdir)/source/ext_svc/inc -I$(top_srcdir)/source/utils/inc \
                             -I${PKG_CONFIG_SYSROOT_DIR}$(includedir)/libnl3 \
                             $(GLIB_CFLAGS)

libmesh_ext_svc_la_LIBADD = $(GLIB_LIBS)
