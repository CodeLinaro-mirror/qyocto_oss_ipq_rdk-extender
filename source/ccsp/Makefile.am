bin_PROGRAMS = CcspExtender

AM_CFLAGS = -I$(top_srcdir)/source/ccsp/inc -I$(top_srcdir)/source/ext_svc/inc \
            -I$(top_srcdir)/source/utils/inc \
            -I${PKG_CONFIG_SYSROOT_DIR}$(includedir)/libnl3 \
            -I${PKG_CONFIG_SYSROOT_DIR}$(includedir)/rbus

AM_LDFLAGS = -lccsp_common -lrbus $(SYSTEMD_LDFLAGS) \
             -lsyscfg -lnl-3 \
             -L${top_builddir}/source/utils/.libs/ \
             -L${top_builddir}/source/ext_svc/.libs \
             -lext-svc-utils -lmesh-ext-svc -lhal_platform

CcspExtender_SOURCES = src/ssp_messagebus_interface.c src/ssp_main.c src/ssp_action.c \
                       src/cosa_rdkextender_dml.c src/cosa_rdkextender_internal.c src/plugin_main_apis.c src/plugin_main.c \
                       src/cosa_apis_util.c src/cosa_rdkextender_apis.c src/dm_pack_datamodel.c
