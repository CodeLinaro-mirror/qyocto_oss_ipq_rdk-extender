/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#ifndef _MESH_EXTENDER_PLATFORM_
#define _MESH_EXTENDER_PLATFORM_

#include "extender_services.h"

#define PLATFORM_ETHERNET_IF_PREFIX "eth"
#define MAPEXT_CONFIG_FILE "/usr/ccsp/ccsp-extender/defaults.json"
#define MAX_RADIOS 3
#define MESH_PIPE "/var/run/mesh_pipe"

int MAPExt_platform_getBStaIface(char *Iface);

int MAPExt_platform_getPrimaryVlan(int *vlan);

int MAPExt_platform_PING_VIA_ETH_BH_START(MAPExt_Device_t* pMapExtDev);

int MAPExt_platform_PING_ETH_BH_SUCCESS(MAPExt_Device_t* pMapExtDev);

int MAPExt_platform_PING_ETH_BH_FAILED(MAPExt_Device_t* pMapExtDev);

int MAPExt_platform_PING_VIA_WIFI_BH_SUCCESS(MAPExt_Device_t* pMapExtDeve);

int MAPExt_platform_PING_VIA_WIFI_BH_FAILED(MAPExt_Device_t* pMapExtDev);

int8_t MAPExt_platformSetRadioDefaults(MAPExt_Device_t* pMapExtDev);

int MAPExt_platform_init(MAPExt_Device_t* pMapExtDev);

int PlatformGetMultiApDPPKeys(char *);
void qca_mapAgentRestart(void );
#endif
