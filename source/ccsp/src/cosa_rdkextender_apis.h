/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

/* Copyright 2015 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
*/

/**********************************************************************
   Copyright [2014] [Cisco Systems, Inc.]

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
**********************************************************************/

#ifndef  _COSA_RDKEXTENDER_APIS_H
#define  _COSA_RDKEXTENDER_APIS_H

#include <sys/sysinfo.h>
#include "ansc_platform.h"
#include "ansc_string_util.h"
#include "cosa_apis.h"
#include "ccsp_base_api.h"

#define COSA_DML_REFERENCE_PARAM_LENGTH 256
#define COSA_DML_WIFI_EP_PROFILE_MAX 1
#define SAE_PASSPHRASE_MAX_LENGTH 64

typedef  enum
_COSA_DML_WIFI_EP_STATUS
{
    COSA_DML_WIFI_EP_STATUS_Disabled    = 1,
    COSA_DML_WIFI_EP_STATUS_Enabled,
    COSA_DML_WIFI_EP_STATUS_Error_Misconfigured,
    COSA_DML_WIFI_EP_STATUS_Error
}
COSA_DML_WIFI_EP_STATUS, *PCOSA_DML_WIFI_EP_STATUS;

typedef  enum
_COSA_DML_WIFI_SECURITY
{
    COSA_DML_WIFI_SECURITY_None                            = 0x00000001,
    COSA_DML_WIFI_SECURITY_WEP_64                          = 0x00000002,
    COSA_DML_WIFI_SECURITY_WEP_128                         = 0x00000004,
    COSA_DML_WIFI_SECURITY_WPA_Personal                    = 0x00000008,
    COSA_DML_WIFI_SECURITY_WPA2_Personal                   = 0x00000010,
    COSA_DML_WIFI_SECURITY_WPA_WPA2_Personal               = 0x00000020,
    COSA_DML_WIFI_SECURITY_WPA_Enterprise                  = 0x00000040,
    COSA_DML_WIFI_SECURITY_WPA2_Enterprise                 = 0x00000080,
    COSA_DML_WIFI_SECURITY_WPA_WPA2_Enterprise             = 0x00000100,
    COSA_DML_WIFI_SECURITY_WPA3_Personal                   = 0x00000200,
    COSA_DML_WIFI_SECURITY_WPA3_Personal_Transition        = 0x00000400,
    COSA_DML_WIFI_SECURITY_WPA3_Enterprise                 = 0x00000800
}
COSA_DML_WIFI_SECURITY, *PCOSA_DML_WIFI_SECURITY;

struct
_COSA_DML_WIFI_EP_CFG
{
    ULONG                                   InstanceNumber;
    BOOLEAN                                 bEnabled;
    COSA_DML_WIFI_EP_STATUS                 Status;
    char                                    Alias[COSA_DML_ALIAS_NAME_LENGTH];
    UCHAR                                   ProfileReference[COSA_DML_REFERENCE_PARAM_LENGTH];
    UCHAR                                   SSIDReference[COSA_DML_REFERENCE_PARAM_LENGTH];
    ULONG                                   ProfileNumberOfEntries;

}_struct_pack_;

typedef struct _COSA_DML_WIFI_EP_CFG COSA_DML_WIFI_EP_CFG,  *PCOSA_DML_WIFI_EP_CFG;

struct
_COSA_DML_WIFI_EP_FULL
{
    COSA_DML_WIFI_EP_CFG                    Cfg;
}_struct_pack_;

typedef  struct _COSA_DML_WIFI_EP_FULL COSA_DML_WIFI_EP_FULL, *PCOSA_DML_WIFI_EP_FULL;

struct
_COSA_DML_WIFI_EP_STATS
{
    ULONG                                   LastDataDownlinkRate;
    ULONG                                   LastDataUplinkRate;
    int                                     SignalStrength;
    ULONG                                   Retransmissions;
}_struct_pack_;

typedef  struct _COSA_DML_WIFI_EP_STATS COSA_DML_WIFI_EP_STATS, *PCOSA_DML_WIFI_EP_STATS;

/*
 *  Structure definitions for WiFi EP Security
 */

struct
_COSA_DML_WIFI_EP_PF_SEC
{
    COSA_DML_WIFI_SECURITY                  ModeEnabled;
    UCHAR                                   WEPKeyp[13];
    UCHAR                                   PreSharedKey[64+1];
    UCHAR                                   KeyPassphrase[64+1];
    char                                    MFPConfig[32];
    char                                    SAEPassphrase[SAE_PASSPHRASE_MAX_LENGTH];
}_struct_pack_;

typedef  struct _COSA_DML_WIFI_EP_PF_SEC COSA_DML_WIFI_EP_PF_SEC,  *PCOSA_DML_WIFI_EP_PF_SEC;

struct
_COSA_DML_WIFI_EP_PF_CFG
{
    BOOLEAN                                 bEnabled;
    COSA_DML_WIFI_EP_STATUS                 Status;
    char                                    Alias[COSA_DML_ALIAS_NAME_LENGTH];
    UCHAR                                   SSID[COSA_DML_REFERENCE_PARAM_LENGTH];
    UCHAR                                   Location[COSA_DML_REFERENCE_PARAM_LENGTH];
    unsigned int                            Priority;
    COSA_DML_WIFI_EP_PF_SEC                 Sec;
}_struct_pack_;

typedef  struct _COSA_DML_WIFI_EP_PF_CFG COSA_DML_WIFI_EP_PF_CFG, *PCOSA_DML_WIFI_EP_PF_CFG;

struct
_COSA_DML_WIFI_PF_CFG
{
    COSA_DML_WIFI_EP_PF_CFG                 Cfg[COSA_DML_WIFI_EP_PROFILE_MAX];
}_struct_pack_;

typedef  struct _COSA_DML_WIFI_PF_CFG COSA_DML_WIFI_PF_CFG, *PCOSA_DML_WIFI_PF_CFG;

struct
_COSA_DML_WIFI_EP_X_DPP
{
    BOOLEAN                                 bEnabled;
    BOOLEAN                                 bEnabledChirp;
    BOOLEAN                                 isDPPConfigChanged;
    UCHAR                                   output_uri[256];
}_struct_pack_;

typedef  struct _COSA_DML_WIFI_EP_X_DPP COSA_DML_WIFI_EP_X_DPP, *PCOSA_DML_WIFI_EP_X_DPP;

/**********************************************************************
                FUNCTION PROTOTYPES
**********************************************************************/

ANSC_STATUS
CosaDmlDiGetSerialNumber
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue,
        ULONG*                      pulSize
    );

ANSC_STATUS
CosaDmlDcGetRebootDevice
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    );

ANSC_STATUS
CosaDmlDcGetFactoryReset
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    );

ANSC_STATUS
CosaDmlDcSetRebootDevice
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    );

ANSC_STATUS
CosaDmlDcSetFactoryReset
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    );

ANSC_STATUS
CosaDmlWiFiInit
    (
        ANSC_HANDLE                 hDml,
        PANSC_HANDLE                phContext
    );

ANSC_STATUS
CosaDmlWiFiEpGetCfg
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_CFG       pCfg
    );

ANSC_STATUS
CosaDmlWiFiEpGetEntry
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_FULL      pEntry
    );

ANSC_STATUS
CosaDmlWiFiEpGetStats
    (
        ANSC_HANDLE                 hContext,
        ULONG                       ulInstanceNumber,
        PCOSA_DML_WIFI_EP_STATS     pStats
    );

ANSC_STATUS
CosaDmlWiFiEpGetXDpp
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_X_DPP     pXDpp
    );

ANSC_STATUS
CosaDmlWiFiEpSetCfg
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_CFG       pCfg
    );

ANSC_STATUS
CosaDmlWiFiEpDppSetCfg
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_X_DPP     pCfg
    );

ANSC_STATUS
CosaDmlDcGetConnectionStatus
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue,
        ULONG*                      pulSize
    );

ANSC_STATUS
CosaDmlDcGetOnboardingStatus
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue,
        ULONG*                      pulSize
    );

#endif
