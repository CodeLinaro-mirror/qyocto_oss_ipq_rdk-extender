/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "extender_services.h"
#include "map_logger.h"
#include "nl80211_utils.h"
#include "mesh_ext_platform.h"
#include "mapext_utils.h"

int MAPExt_platform_PING_VIA_ETH_BH_START(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_ETH_BH_SUCCESS(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    // if the gateway is reachable then run wsplcd and ezmeshAgent
    char cmd[MAX_CMD_BUFFER];
    char buf[MAX_RES_BUFFER];

    snprintf(cmd,sizeof(cmd),"systemctl restart wsplcd; systemctl restart qca-ezmesh");
    PLT_LOGI("Executing %s", cmd);
    _syscmd(cmd, buf, sizeof(buf));

    return 0;
}

int MAPExt_platform_PING_ETH_BH_FAILED(MAPExt_Device_t* pMapExtDev)
{
    // Create STA interface and try to associate if backhaul info is present.
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_VIA_WIFI_BH_SUCCESS(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_VIA_WIFI_BH_FAILED(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int8_t MAPExt_platformSetRadioDefaults(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

static int get_radio_ifname(MAPExt_Device_t* pMapExtDev)
{
    int i;
    char radio_path[MAX_CMD_BUFFER];
    FILE* fp;
    char radio_band[32];
    char radio_ifname[32];

    for (i=0 ; i < MAX_RADIOS; i++) {
        snprintf(radio_path, sizeof(radio_path), "/sys/class/net/wifi%d/supported_bands", i);
        snprintf(radio_ifname, sizeof(radio_ifname), "wifi%d", i);
        if (access(radio_path, F_OK) == 0) {
            PLT_LOGI("Found Radio wifi%d", i);
            fp = fopen(radio_path, "r");
            if (fp == NULL) {
                PLT_LOGE("Error Opening File %s", radio_path);
                return -1;
            }
            if (fscanf(fp, "%s", radio_band) != 1) {
                PLT_LOGE("Error Reading Band from File %s", radio_path);
            } else {
                PLT_LOGI("Band of %s is %s", radio_ifname, radio_band);
            }
            fclose(fp);
            if (strstr(radio_band, "2GHz") != NULL) {
                strlcpy(pMapExtDev->platformPriv.radio_2g_ifname, radio_ifname, sizeof(pMapExtDev->platformPriv.radio_2g_ifname));
            } else if (strstr(radio_band, "5GHz") != NULL) {
                strlcpy(pMapExtDev->platformPriv.radio_5g_ifname, radio_ifname, sizeof(pMapExtDev->platformPriv.radio_5g_ifname));
            } else if (strstr(radio_band, "6GHz") != NULL) {
                strlcpy(pMapExtDev->platformPriv.radio_6g_ifname, radio_ifname, sizeof(pMapExtDev->platformPriv.radio_6g_ifname));
            }
        } else {
            PLT_LOGE("%s not created yet!", radio_ifname);
            return -1;
        }
    }

    return 0;
}

int MAPExt_platform_init(MAPExt_Device_t* pMapExtDev)
{
    FILE *fp;

    PLT_LOGI("Initializing platform...");

    if (get_radio_ifname(pMapExtDev) != 0) {
        PLT_LOGE("Error retrieving radio names");
        return -1;
    }

    fp = fopen("/tmp/wifi_initialized","w+");
    if (fp == NULL) {
        PLT_LOGE("Error creating /tmp/wifi_initialized");
        return -1;
    }
    fclose(fp);

    return 0;
}

