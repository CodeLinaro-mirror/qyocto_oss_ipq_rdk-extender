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

#ifndef  _COSA_RDKEXTENDER_INTERNAL_H
#define  _COSA_RDKEXTENDER_INTERNAL_H

#include "cosa_apis.h"
#include "cosa_rdkextender_apis.h"

/*Related to DeviceControl*/
#define  COSA_DATAMODEL_DEVICECONTROL_CLASS_CONTENT                         \
    /* duplication of the base object class content */                      \
    COSA_BASE_CONTENT                                                       \
    /* start of DeviceControl object class content */                       \
    UCHAR                                   RebootDevice[256];              \
    UCHAR                                   FactoryReset[256];              \

typedef  struct
_COSA_DATAMODEL_DEVICECONTROL_CLASS_CONTENT
{
    COSA_DATAMODEL_DEVICECONTROL_CLASS_CONTENT
}
COSA_DATAMODEL_DEVICECONTROL, *PCOSA_DATAMODEL_DEVICECONTROL;

typedef  struct
_COSA_DML_WIFI_EP
{
    COSA_DML_WIFI_EP_FULL           EP;
    PCOSA_DML_WIFI_EP_STATS         Stats;
    COSA_DML_WIFI_PF_CFG            Profile;
    COSA_DML_WIFI_EP_X_DPP          DPP;
}
COSA_DML_WIFI_EP, *PCOSA_DML_WIFI_EP;

#define  COSA_DATAMODEL_WIFI_CLASS_CONTENT                                                     \
    /* duplication of the base object class content */                                         \
    COSA_BASE_CONTENT                                                                          \
    ULONG                           ulEPNextInstance;                                          \
    QUEUE_HEADER                    EndPointQueue;                                             \

typedef  struct
_COSA_DATAMODEL_WIFI
{
    COSA_DATAMODEL_WIFI_CLASS_CONTENT
}
COSA_DATAMODEL_WIFI,  *PCOSA_DATAMODEL_WIFI;

/*
    Standard function declaration
*/

ANSC_HANDLE
CosaDeviceControlCreate
    (
        VOID
    );

ANSC_STATUS
CosaDeviceControlInitialize
    (
        ANSC_HANDLE                 hThisObject
    );

ANSC_STATUS
CosaDeviceControlRemove
    (
        ANSC_HANDLE                 hThisObject
    );

ANSC_HANDLE
CosaWifiCreate
    (
        VOID
    );

ANSC_STATUS
CosaWifiInitialize
    (
        ANSC_HANDLE                 hThisObject
    );

ANSC_STATUS
CosaWifiRemove
    (
        ANSC_HANDLE                 hThisObject
    );

#endif
