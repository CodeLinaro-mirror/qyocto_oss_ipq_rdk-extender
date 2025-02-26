/************************************************************************************
  If not stated otherwise in this file or this component's Licenses.txt file the
  following copyright and licenses apply:

  Copyright 2018 RDK Management

  Licensed under the Apache License, Version 2.0 (the "License");
  you may not use this file except in compliance with the License.
  You may obtain a copy of the License at

  http://www.apache.org/licenses/LICENSE-2.0

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.
**************************************************************************/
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
/***********************************************************************

    module: plugin_main.c

        Implement COSA Data Model Library Init and Unload apis.

    ---------------------------------------------------------------

    author:

        COSA XML TOOL CODE GENERATOR 1.0

    ---------------------------------------------------------------

    revision:

        09/28/2011    initial revision.

**********************************************************************/
/*
 * Changes from Qualcomm Innovation Center, Inc. are provided under the following license:
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "ansc_platform.h"
#include "ansc_load_library.h"
#include "cosa_plugin_api.h"
#include "plugin_main.h"
#include "cosa_rdkextender_dml.h"
#include "plugin_main_apis.h"
#include "cosa_apis.h"
#include "safec_lib_common.h"

#define THIS_PLUGIN_VERSION                         1
PCOSA_BACKEND_MANAGER_OBJECT g_pCosaBEManager;

int ANSC_EXPORT_API
COSA_Init
    (
        ULONG                       uMaxVersionSupported,
        void*                       hCosaPlugInfo         /* PCOSA_PLUGIN_INFO passed in by the caller */
    )
{
    PCOSA_PLUGIN_INFO               pPlugInfo  = (PCOSA_PLUGIN_INFO)hCosaPlugInfo;

    if ( uMaxVersionSupported < THIS_PLUGIN_VERSION )
    {
      /* this version is not supported */
        return -1;
    }

    pPlugInfo->uPluginVersion       = THIS_PLUGIN_VERSION;
    /* register the back-end apis for the data model */

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "DeviceInfo_GetParamStringValue",  DeviceInfo_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_IPQ_Extender_GetParamStringValue",  X_IPQ_Extender_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_IPQ_Extender_GetParamIntValue",  X_IPQ_Extender_GetParamIntValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_CISCO_COM_DeviceControl_GetParamStringValue",  X_CISCO_COM_DeviceControl_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_CISCO_COM_DeviceControl_SetParamStringValue",  X_CISCO_COM_DeviceControl_SetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_GetEntryCount",  EndPoints_GetEntryCount);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_GetEntry",  EndPoints_GetEntry);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_GetParamBoolValue",  EndPoints_GetParamBoolValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_GetParamStringValue",  EndPoints_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_GetParamUlongValue",  EndPoints_GetParamUlongValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_SetParamBoolValue",  EndPoints_SetParamBoolValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_SetParamStringValue",  EndPoints_SetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "EndPoints_Commit",  EndPoints_Commit);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Stats_GetParamIntValue",  Stats_GetParamIntValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Stats_GetParamUlongValue",  Stats_GetParamUlongValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_GetEntryCount",  Profile_GetEntryCount);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_GetEntry",  Profile_GetEntry);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_GetParamBoolValue",  Profile_GetParamBoolValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_GetParamStringValue",  Profile_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_GetParamUlongValue",  Profile_GetParamUlongValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_SetParamBoolValue",  Profile_SetParamBoolValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_SetParamStringValue",  Profile_SetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Profile_SetParamUlongValue",  Profile_SetParamUlongValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Security_GetParamStringValue",  Security_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Security_SetParamStringValue",  Security_SetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "Security_GetParamUlongValue",  Security_GetParamUlongValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_DPP_GetParamBoolValue",  X_DPP_GetParamBoolValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_DPP_GetParamStringValue",  X_DPP_GetParamStringValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_DPP_SetParamBoolValue",  X_DPP_SetParamBoolValue);

    pPlugInfo->RegisterFunction(pPlugInfo->hContext, "X_DPP_Commit",  X_DPP_Commit);

    /* Create backend framework */
    g_pCosaBEManager = (PCOSA_BACKEND_MANAGER_OBJECT)CosaBackEndManagerCreate();

    if ( g_pCosaBEManager && g_pCosaBEManager->Initialize )
    {
        g_pCosaBEManager->hCosaPluginInfo = pPlugInfo;

        g_pCosaBEManager->Initialize   ((ANSC_HANDLE)g_pCosaBEManager);
    }

    return  0;
}

BOOL ANSC_EXPORT_API
COSA_IsObjectSupported
    (
        char*                        pObjName
    )
{
    UNREFERENCED_PARAMETER(pObjName);
    return TRUE;
}

void ANSC_EXPORT_API
COSA_Unload
    (
        void
    )
{
    /* unload the memory here */
}
