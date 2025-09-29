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

#include "ansc_platform.h"
#include "cosa_apis.h"
#include "cosa_rdkextender_dml.h"
#include "cosa_rdkextender_apis.h"
#include "cosa_rdkextender_internal.h"
#include "plugin_main_apis.h"
#include "platform_hal.h"
#include <ctype.h>

#include <stdint.h>
#include <syscfg/syscfg.h>

#include "ansc_string_util.h"
#include "ccsp_base_api.h"
#include "nl80211_utils.h"
#include "map_logger.h"
#include "safec_lib_common.h"
#include "extender_services.h"

#define FR_NONE 1
#define MAX_BUF_SIZE 64

extern ANSC_HANDLE bus_handle;
extern MAPExt_Device_t MAPExt_Dev;

ANSC_STATUS
CosaDmlDiGetSerialNumber
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue,
        ULONG*                      pulSize
    )
{
    UNREFERENCED_PARAMETER(hContext);
    UNREFERENCED_PARAMETER(pulSize);

    if (platform_hal_GetSerialNumber(pValue) != RETURN_OK )
        return ANSC_STATUS_FAILURE;

    /* Remove trailing newline from Serial Number retrieved */
    int len = strlen(pValue);
    if ((len > 0) && (pValue[len-1] == '\n'))
    {
        pValue[len-1] = '\0';
    }

    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlDcGetRebootDevice
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    )
{
    UNREFERENCED_PARAMETER(hContext);
    pValue[0] = '\0';
    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlDcGetFactoryReset
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    )
{
    UNREFERENCED_PARAMETER(hContext);
    pValue[0] = '\0';
    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlDcSetRebootDevice
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    )
{
    UNREFERENCED_PARAMETER(hContext);
    char buffer[50] = {0};
    char buf[12];
    char tmp[7] = {0};
    char output[MAX_BUF_SIZE] = {0};
    int rebootcount = 0;
    int all, delay;
    int delay_time = 0;
    FILE *fp = NULL;

    all = delay = 0;
    if (strstr(pValue, "Device") != NULL) {
        all = 1;
    }
    if (strstr(pValue, "delay") != NULL) {
        delay = 1;
    }
    if (strstr(pValue, "delay=") != NULL) {
        delay_time = atoi(strstr(pValue, "delay=") + strlen("delay="));
    }

    if (all) {
        syscfg_get( NULL, "reboot_count", buf, sizeof(buf));
        rebootcount = atoi(buf);
        rebootcount++;
        syscfg_set_u(NULL, "reboot_count", rebootcount);

        fp = popen("date", "r");
        if( fp != NULL) {         
            while(fgets(buffer, sizeof(buffer), fp)!=NULL){
                buffer[strlen(buffer) - 1] = '\0';
                syscfg_set(NULL, "latest_reboot_time", buffer);
            }
            pclose(fp);
        }

        syscfg_get(NULL, "restore_reboot", tmp, sizeof(tmp));

        if(strcmp(tmp,"true") != 0)
        {
            if (syscfg_commit() != 0)
            {
                CCSP_LOGE("syscfg_commit failed\n");
            }
        }
        else
        {
	    CCSP_LOGW("RebootDevice:Device is going to reboot to restore configuration \n");
        }

        CCSP_LOGD("REBOOT_COUNT : %d Time : %s  \n",rebootcount,buffer);

        if(delay) {
            if(delay_time)
            {
                fprintf(stderr, "Device is going to reboot in %d seconds\n", delay_time);
                CCSP_LOGI("RebootDevice:Device is going to reboot after taking log backups \n");
                sleep (delay_time);
                _syscmd("/rdklogger/backupLogs.sh &", output, sizeof(output));
                memset(output, 0, sizeof(output));
                _syscmd("sleep 5", output, sizeof(output));
                memset(output, 0, sizeof(output));
                _syscmd("reboot", output, sizeof(output));
            }
            else
            {
                fprintf(stderr, "Device is going to reboot in 5 seconds\n");
                CCSP_LOGI("RebootDevice:Device is going to reboot after taking log backups \n");
                sleep(5);
                _syscmd("/rdklogger/backupLogs.sh &", output, sizeof(output));
                memset(output, 0, sizeof(output));
                _syscmd("sleep 5", output, sizeof(output));
                memset(output, 0, sizeof(output));
                _syscmd("reboot", output, sizeof(output));
            }
        }
        else {
            fprintf(stderr, "Device is going to reboot now\n");
            CCSP_LOGI("RebootDevice:Device is going to reboot after taking log backups \n");
	    _syscmd("/rdklogger/backupLogs.sh &", output, sizeof(output));
	    memset(output, 0, sizeof(output));
	    _syscmd("reboot", output, sizeof(output));

        }
    }

    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlDcSetFactoryReset
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue
    )
{
    UNREFERENCED_PARAMETER(hContext);
    char* tok;
    char* sv;
    char value[50];
    int factory_reset_mask = 0;
    if (pValue == NULL || pValue[0] == '\0')
        factory_reset_mask |= FR_NONE;
    else {
        /* CID 163040 fix  */
        strlcpy(value, pValue, (sizeof(value)));
        tok = strtok_r(value, ",", &sv);
        while (tok) {
            tok = strtok_r(NULL, ",", &sv);
	}
    }

    if (!factory_reset_mask)
    {
        CCSP_LOGE("FactoryReset:%s BAD parameter passed to factory defaults parameter ...\n",__FUNCTION__);
        return ANSC_STATUS_BAD_PARAMETER;
    }

    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlWiFiEpGetCfg
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_CFG       pCfg
    )
{

    UNREFERENCED_PARAMETER(hContext);
    ANSC_STATUS                     returnStatus   = ANSC_STATUS_SUCCESS;
    errno_t rc = -1;

    if (!pCfg)
    {
        return ANSC_STATUS_FAILURE;
    }

    if (FALSE)
    {
        return returnStatus;
    }
    else
    {
        pCfg->bEnabled = TRUE;
        pCfg->Status = COSA_DML_WIFI_EP_STATUS_Enabled;
        rc = sprintf_s(pCfg->Alias, sizeof(pCfg->Alias), "EndPoint%lu", pCfg->InstanceNumber+1);
        if(rc < EOK)
        {
           ERR_CHK(rc);
        }
        rc = strcpy_s(pCfg->ProfileReference, sizeof(pCfg->ProfileReference) , "Device.WiFi.Profile.1.");
        rc = strcpy_s(pCfg->SSIDReference, sizeof(pCfg->SSIDReference) , "Device.WiFi.SSID.1");
        pCfg->ProfileNumberOfEntries = 0;
        ERR_CHK(rc);

        return ANSC_STATUS_SUCCESS;
    }
}

ANSC_STATUS
CosaDmlWiFiEpGetEntry
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_FULL      pEntry
    )
{
    UNREFERENCED_PARAMETER(hContext);
    ANSC_STATUS                     returnStatus   = ANSC_STATUS_SUCCESS;

    if (FALSE)
    {
        return returnStatus;
    }
    else
    {
        CosaDmlWiFiEpGetCfg(NULL, &pEntry->Cfg);
        return ANSC_STATUS_SUCCESS;
    }
}

ANSC_STATUS
CosaDmlWiFiEpGetStats
    (
        ANSC_HANDLE                 hContext,
        ULONG                       ulInstanceNumber,
        PCOSA_DML_WIFI_EP_STATS     pStats
    )
{
    ANSC_STATUS                     returnStatus   = ANSC_STATUS_SUCCESS;

    UNREFERENCED_PARAMETER(hContext);
    UNREFERENCED_PARAMETER(ulInstanceNumber);

    if (!pStats)
    {
        return ANSC_STATUS_FAILURE;
    }

    if (FALSE)
    {
        return returnStatus;
    }
    else
    {
        pStats->LastDataDownlinkRate        = 200;
        pStats->LastDataUplinkRate          = 100;
        pStats->SignalStrength              = 50;
        pStats->Retransmissions             = 20;

        return ANSC_STATUS_SUCCESS;
    }
}


ANSC_STATUS
CosaDmlWiFiEpGetXDpp
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_X_DPP     pXDpp
    )
{
    char buf[4] = {0};

    UNREFERENCED_PARAMETER(hContext);

    if (!pXDpp)
    {
        return ANSC_STATUS_FAILURE;
    }

    if (0 == syscfg_get(NULL, "extender.DPPOnboardingEnable", buf, sizeof(buf))) {
        pXDpp->bEnabled              = atoi(buf);
        CCSP_LOGE("%s:%d:<DPP> DPPOnboardingEnable:%d \n",__func__, __LINE__, pXDpp->bEnabled);
    }
    else {
        CCSP_LOGE("%s:%d:<DPP> DPPOnboardingEnable:%d failed\n",__func__, __LINE__, pXDpp->bEnabled);
        return ANSC_STATUS_FAILURE;
    }

    if (0 == syscfg_get(NULL, "extender.DPPChirpEnable", buf, sizeof(buf))) {
        pXDpp->bEnabledChirp         = atoi(buf);
        CCSP_LOGE("%s:%d:<DPP> DPPChirpEnable :%d \n",__func__, __LINE__, pXDpp->bEnabledChirp);
    }
    else {
        CCSP_LOGE("%s:%d:<DPP> DPPChirpEnable :%d failed \n",__func__, __LINE__, pXDpp->bEnabledChirp);
        return ANSC_STATUS_FAILURE;
    }

    if (0 == syscfg_get(NULL, "extender.DPPBootStrappingURI", buf, sizeof(buf))) {
        strcpy_s(pXDpp->output_uri, sizeof(pXDpp->output_uri) , buf);
        CCSP_LOGE("%s:%d:<DPP> DPPBootStrappingURI :%s \n",__func__, __LINE__, pXDpp->output_uri);
    }
    else {
        CCSP_LOGE("%s:%d:<DPP> DPPBootStrappingURI :%s failed \n",__func__, __LINE__, pXDpp->output_uri);
        return ANSC_STATUS_FAILURE;
    }

    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlWiFiEpSetCfg
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_CFG       pCfg
    )
{

    UNREFERENCED_PARAMETER(hContext);
    UNREFERENCED_PARAMETER(pCfg);

    ANSC_STATUS                     returnStatus   = ANSC_STATUS_SUCCESS;

    if (FALSE)
    {
        return returnStatus;
    }
    else
    {
        return ANSC_STATUS_SUCCESS;
    }
}

ANSC_STATUS
CosaDmlWiFiEpDppSetCfg
    (
        ANSC_HANDLE                 hContext,
        PCOSA_DML_WIFI_EP_X_DPP     pCfg
    )
{
    (void )hContext;
    PCOSA_DML_WIFI_EP_X_DPP         pWifiEpDpp     = (PCOSA_DML_WIFI_EP_X_DPP )pCfg;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = NULL;

	//CCSP_LOGE("%s:%d", __func__, __LINE__);
    DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)malloc(sizeof(MAPExt_BackhaulStaDPP_Config_t));
    if (DPPConfig) {
        DPPConfig->DPPChirpEnable = pWifiEpDpp->bEnabledChirp;
        DPPConfig->DPPEnable = pWifiEpDpp->bEnabled;

        CCSP_LOGE("%s:%d:<DPP> Inside DppSetCfg isDPPConfigChanged:%d\n",__func__, __LINE__, pWifiEpDpp->isDPPConfigChanged);
        MAPExt_PushDPPConfig(DPPConfig);
        free(DPPConfig);
        DPPConfig = NULL;
    } else {
        return ANSC_STATUS_FAILURE;
}

    return ANSC_STATUS_SUCCESS;
}

ANSC_STATUS
CosaDmlDcGetConnectionStatus
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue,
        ULONG*                      pulSize
    )
{

    UNREFERENCED_PARAMETER(hContext);

    if (MAPExt_Dev.Data.state == STATE_PING_ETH_BH_SUCCESS ||
        MAPExt_Dev.Data.state == STATE_PING_WIFI_BH_SUCCESS ) {
        strlcpy(pValue, "Reachable", *pulSize);
    } else {
        strlcpy(pValue, "Not-Reachable", *pulSize);
    }

    return ANSC_STATUS_SUCCESS;

}

ANSC_STATUS
CosaDmlDcGetOnboardingStatus
    (
        ANSC_HANDLE                 hContext,
        char*                       pValue,
        ULONG*                      pulSize
    )
{
    UNREFERENCED_PARAMETER(hContext);

    if (MAPExt_Dev.Data.state == STATE_PING_ETH_BH_SUCCESS ||
        MAPExt_Dev.Data.state == STATE_PING_WIFI_BH_SUCCESS ) {
        if (MAPExt_Dev.Data.onboarding_status == MAPEXT_ONBOARDED) {
            strlcpy(pValue, "Onboarded", *pulSize);
        } else if (MAPExt_Dev.Data.onboarding_status == MAPEXT_ONBOARDING) {
            strlcpy(pValue, "Onboarding", *pulSize);
        } else if (MAPExt_Dev.Data.onboarding_status == MAPEXT_NOT_ONBOARDED) {
            strlcpy(pValue, "Not-Onboarded", *pulSize);
        }
    } else {
        strlcpy(pValue, "Not-Onboarded", *pulSize);
    }

    return ANSC_STATUS_SUCCESS;
}
