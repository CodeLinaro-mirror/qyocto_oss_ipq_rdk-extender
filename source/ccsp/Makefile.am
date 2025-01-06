bin_PROGRAMS = CcspExtender

AM_CFLAGS = -I$(top_srcdir)/source/ccsp/inc -I$(top_srcdir)/source/ext_svc/inc \
            -I$(top_srcdir)/source/utils/inc \
            -I${PKG_CONFIG_SYSROOT_DIR}$(includedir)/rbus

AM_LDFLAGS = -lccsp_common -lrbus $(SYSTEMD_LDFLAGS) \
             -L${top_builddir}/source/utils/.libs/ \
             -L${top_builddir}/source/ext_svc/.libs \
             -lext-svc-utils -lmesh-ext-svc

CcspExtender_SOURCES = src/ssp_messagebus_interface.c src/ssp_main.c \
                       src/ssp_action.c src/cosa_rdkextender_dml.c src/plugin_main.c \
                       src/dm_pack_datamodel.c

