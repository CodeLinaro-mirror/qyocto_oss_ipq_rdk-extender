/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include <stdio.h>
#include <stdlib.h>
#include "extender_services.h"
#include "map_logger.h"
#include "nl80211_utils.h"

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

int8_t MAPExt_platformInit(MAPExt_Device_t* pMapExtDev)
{
    //multiap M2 handling
    //socketInit
    //cloningHandle;
    (void)pMapExtDev;
    return 0;
}

