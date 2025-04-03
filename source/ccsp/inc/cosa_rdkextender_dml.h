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

#include "slap_definitions.h"
#include "ansc_platform.h"

/***********************************************************************

 APIs for Object:

    DeviceInfo.

    *  DeviceInfo_GetParamStringValue

***********************************************************************/

ULONG
DeviceInfo_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    );

/***********************************************************************

 APIs for Object:

    DeviceInfo.X_IPQ_Extender.

    *  X_IPQ_Extender_GetParamStringValue
    *  X_IPQ_Extender_GetParamIntValue

***********************************************************************/

ULONG
X_IPQ_Extender_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    );

BOOL
X_IPQ_Extender_GetParamIntValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        int*                        pInt
    );

/***********************************************************************

 APIs for Object:

    DeviceControl.

    *  X_CISCO_COM_DeviceControl_GetParamStringValue
    *  X_CISCO_COM_DeviceControl_SetParamStringValue

***********************************************************************/

BOOL
X_CISCO_COM_DeviceControl_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    );

ULONG
X_CISCO_COM_DeviceControl_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                       pUlSize
    );

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.

    *  EndPoints_GetEntryCount
    *  EndPoints_GetEntry
    *  EndPoints_GetParamBoolValue
    *  EndPoints_GetParamIntValue
    *  EndPoints_GetParamUlongValue
    *  EndPoints_GetParamStringValue
    *  EndPoints_SetParamBoolValue
    *  EndPoints_SetParamIntValue
    *  EndPoints_SetParamUlongValue
    *  EndPoints_SetParamStringValue
    *  EndPoints_Commit

***********************************************************************/

ULONG
EndPoints_GetEntryCount
    (
        ANSC_HANDLE
    );

ANSC_HANDLE
EndPoints_GetEntry
    (
        ANSC_HANDLE                 hInsContext,
        ULONG                       nIndex,
        ULONG*                      pInsNumber
    );

BOOL
EndPoints_GetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL*                       pBool
    );

ULONG
EndPoints_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    );

BOOL
EndPoints_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    );

BOOL
EndPoints_SetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL                        bValue
    );

BOOL
EndPoints_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    );

ULONG
EndPoints_Commit
    (
        ANSC_HANDLE                 hInsContext
    );

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.Stats.

    *  Stats_GetParamIntValue
    *  Stats_GetParamUlongValue

***********************************************************************/

BOOL
Stats_GetParamIntValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        int*                        pInt
    );

BOOL
Stats_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    );

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.Profile.{i}.

    *  Profile_GetEntryCount
    *  Profile_GetEntry
    *  Profile_GetParamBoolValue
    *  Profile_GetParamStringValue
    *  Profile_GetParamUlongValue
    *  Profile_SetParamBoolValue
    *  Profile_SetParamStringValue
    *  Profile_SetParamUlongValue

***********************************************************************/

ULONG
Profile_GetEntryCount
    (
        ANSC_HANDLE
    );

ANSC_HANDLE
Profile_GetEntry
    (
        ANSC_HANDLE                 hInsContext,
        ULONG                       nIndex,
        ULONG*                      pInsNumber
    );

BOOL
Profile_GetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL*                       pBool
    );

BOOL
Profile_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    );

ULONG
Profile_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    );

BOOL
Profile_SetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL                        bValue
    );

BOOL
Profile_SetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG                       uValuepUlong
    );

BOOL
Profile_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    );

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.Profile{i}.Security.

    *  Security_GetParamUlongValue
    *  Security_GetParamStringValue
    *  Security_SetParamStringValue

***********************************************************************/

BOOL
Security_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    );

ULONG
Security_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    );

BOOL
Security_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    );

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.X_DPP.

    *  X_DPP_GetParamBoolValue
    *  X_DPP_GetParamStringValue
    *  X_DPP_SetParamBoolValue
    *  X_DPP_Commit

***********************************************************************/

BOOL
X_DPP_GetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL*                       pBool
    );

ULONG
X_DPP_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    );

BOOL
X_DPP_SetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL                        bValue
    );

ULONG
X_DPP_Commit
    (
        ANSC_HANDLE                 hInsContext
    );

