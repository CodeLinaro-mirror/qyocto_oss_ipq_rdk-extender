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

#include "cosa_apis.h"
#include "cosa_rdkextender_internal.h"
#include "plugin_main_apis.h"
#include "poam_irepfo_interface.h"
#include "ccsp_trace.h"

#include <sys/un.h>
#include "safec_lib_common.h"

/**********************************************************************

    caller:     owner of the object

    prototype:

        ANSC_HANDLE
        CosaDeviceControlCreate
            (
            );

    description:

        This function constructs cosa DeviceControl object and return handle.

    argument:

    return:     newly created DeviceControl object.

**********************************************************************/

ANSC_HANDLE
CosaDeviceControlCreate
    (
        VOID
    )
{
    PCOSA_DATAMODEL_DEVICECONTROL  pMyObject    = (PCOSA_DATAMODEL_DEVICECONTROL)NULL;

    /* We create object by first allocating memory for holding the variables and member functions. */

    pMyObject = (PCOSA_DATAMODEL_DEVICECONTROL)AnscAllocateMemory(sizeof(COSA_DATAMODEL_DEVICECONTROL));

    if ( !pMyObject )
    {
        return  (ANSC_HANDLE)NULL;
    }

    /* Initialize the common variables and functions for a container object. */

    pMyObject->Oid               = COSA_DATAMODEL_DEVICECONTROL_OID;
    pMyObject->Create            = CosaDeviceControlCreate;
    pMyObject->Remove            = CosaDeviceControlRemove;
    pMyObject->Initialize        = CosaDeviceControlInitialize;

    pMyObject->Initialize   ((ANSC_HANDLE)pMyObject);

    return  (ANSC_HANDLE)pMyObject;
}

/**********************************************************************

    caller:     self

    prototype:

        ANSC_STATUS
        CosaDeviceControlInitialize
            (
                ANSC_HANDLE                 hThisObject
            );

    description:

        This function initiate  cosa DeviceControl object and return handle.

    argument:   ANSC_HANDLE                 hThisObject
            This handle is actually the pointer of this object
            itself.

    return:     operation status.

**********************************************************************/

ANSC_STATUS
CosaDeviceControlInitialize
    (
        ANSC_HANDLE                 hThisObject
    )
{
    PCOSA_DATAMODEL_DEVICECONTROL   pMyObject       = (PCOSA_DATAMODEL_DEVICECONTROL)hThisObject;

    _ansc_memset(pMyObject->RebootDevice, 0, 256);
    _ansc_memset(pMyObject->FactoryReset, 0, 256);

    return ANSC_STATUS_SUCCESS;
}


/**********************************************************************

    caller:     self

    prototype:

        ANSC_STATUS
        CosaDeviceControlRemove
            (
                ANSC_HANDLE                 hThisObject
            );

    description:

        This function initiate  cosa DeviceControl object and return handle.

    argument:   ANSC_HANDLE                 hThisObject
            This handle is actually the pointer of this object
            itself.

    return:     operation status.

**********************************************************************/

ANSC_STATUS
CosaDeviceControlRemove
    (
        ANSC_HANDLE                 hThisObject
    )
{
    ANSC_STATUS                     returnStatus = ANSC_STATUS_SUCCESS;
    PCOSA_DATAMODEL_DEVICECONTROL   pMyObject    = (PCOSA_DATAMODEL_DEVICECONTROL)hThisObject;

    if(!pMyObject)
        return returnStatus;

    /* Remove self */
    AnscFreeMemory((ANSC_HANDLE)pMyObject);

    return returnStatus;
}

/**********************************************************************

    caller:     owner of the object

    prototype:

        ANSC_HANDLE
        CosaWifiCreate
            (
            );

    description:

        This function constructs cosa wifi object and return handle.

    argument:

    return:     newly created wifi object.

**********************************************************************/

ANSC_HANDLE
CosaWifiCreate
    (
        VOID
    )
{
    PCOSA_DATAMODEL_WIFI            pMyObject    = (PCOSA_DATAMODEL_WIFI)NULL;

    /* We create object by first allocating memory for holding the variables and member functions. */

    pMyObject = (PCOSA_DATAMODEL_WIFI)AnscAllocateMemory(sizeof(COSA_DATAMODEL_WIFI));

    if ( !pMyObject )
    {
        return  (ANSC_HANDLE)NULL;
    }

    /* Initialize the common variables and functions for a container object. */

    pMyObject->Oid               = COSA_DATAMODEL_WIFI_OID;
    pMyObject->Create            = CosaWifiCreate;
    pMyObject->Remove            = CosaWifiRemove;
    pMyObject->Initialize        = CosaWifiInitialize;

    pMyObject->Initialize   ((ANSC_HANDLE)pMyObject);

    return  (ANSC_HANDLE)pMyObject;
}

/**********************************************************************

    caller:     self

    prototype:

        ANSC_STATUS
        CosaWifiInitialize
            (
                ANSC_HANDLE                 hThisObject
            );

    description:

        This function initiate  cosa wifi object and return handle.

    argument:   ANSC_HANDLE                 hThisObject
            This handle is actually the pointer of this object
            itself.

    return:     operation status.

**********************************************************************/

ANSC_STATUS
CosaWifiInitialize
    (
        ANSC_HANDLE                 hThisObject
    )
{

    ANSC_STATUS                     returnStatus        = ANSC_STATUS_SUCCESS;
    PCOSA_DATAMODEL_WIFI            pMyObject           = (PCOSA_DATAMODEL_WIFI)hThisObject;
    PCOSA_DML_WIFI_EP               pWifiEp             = (PCOSA_DML_WIFI_EP        )NULL;
    ULONG                           uEpCount            = 0;
    ULONG                           uIndex              = 0;
    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj            = (PCOSA_CONTEXT_LINK_OBJECT)NULL;
    PSINGLE_LINK_ENTRY              pSLinkEntry         = (PSINGLE_LINK_ENTRY       )NULL;

    AnscTraceWarning(("RDKB_SYSTEM_BOOT_UP_LOG : CosaWifiInitialize - WiFi initialize. \n"));

    pMyObject->ulEPNextInstance   = 1;
    AnscInitializeQueue(&pMyObject->EndPointQueue);

    uEpCount = 3;
    for( uIndex = 0; uIndex < uEpCount; uIndex++)
    {

        pWifiEp = (PCOSA_DML_WIFI_EP)AnscAllocateMemory(sizeof(COSA_DML_WIFI_EP));

        if (!pWifiEp)
        {
            CcspTraceWarning(("CosaWifiInitialize - pWifiEp failed\n"));
            return ANSC_STATUS_RESOURCES;
        }

        /* Get the entry by index */
        pSLinkEntry = AnscQueueGetEntryByIndex(&pMyObject->EndPointQueue, uIndex);
        pLinkObj = ACCESS_COSA_CONTEXT_LINK_OBJECT(pSLinkEntry);

        CosaDmlWiFiEpGetEntry(NULL, &pWifiEp->EP);
        CosaDmlWiFiEpGetXDpp(NULL, &pWifiEp->DPP);

        pLinkObj = (PCOSA_CONTEXT_LINK_OBJECT)AnscAllocateMemory(sizeof(COSA_CONTEXT_LINK_OBJECT));

        if (!pLinkObj)
        {
                AnscFreeMemory(pWifiEp);
                CcspTraceWarning(("CosaWifiInitialize - pLinkObj failed\n"));
                return ANSC_STATUS_RESOURCES;
        }

        if ( pWifiEp->EP.Cfg.InstanceNumber != 0 )
        {
                pLinkObj->InstanceNumber = pWifiEp->EP.Cfg.InstanceNumber;

                if (pMyObject->ulEPNextInstance <= pWifiEp->EP.Cfg.InstanceNumber)
                {
                    pMyObject->ulEPNextInstance = pWifiEp->EP.Cfg.InstanceNumber + 1;

                    if (pMyObject->ulEPNextInstance == 0)
                    {
                        pMyObject->ulEPNextInstance = 1;
                    }
                }
        }
        else
        {
                pLinkObj->InstanceNumber = pMyObject->ulEPNextInstance;

                pMyObject->ulEPNextInstance++;

                if ( pMyObject->ulEPNextInstance == 0 )
                {
                    pMyObject->ulEPNextInstance = 1;
                }

                pWifiEp->EP.Cfg.InstanceNumber = pLinkObj->InstanceNumber;
        }

            pLinkObj->hContext      = (ANSC_HANDLE)pWifiEp;
            pLinkObj->hParentTable  = NULL;
            pLinkObj->bNew          = FALSE;
            pLinkObj->hPoamIrepUpperFo = (ANSC_HANDLE)NULL;
            pLinkObj->hPoamIrepFo      = (ANSC_HANDLE)NULL;

            CosaSListPushEntryByInsNum((PSLIST_HEADER)&pMyObject->EndPointQueue, pLinkObj);
    }

    CcspTraceWarning(("CosaWifiInitialize - returnStatus %lu\n", returnStatus));

    return returnStatus;
}

/**********************************************************************

    caller:     self

    prototype:

        ANSC_STATUS
        CosaWifiRemove
            (
                ANSC_HANDLE                 hThisObject
            );

    description:

        This function initiate  cosa wifi object and return handle.

    argument:   ANSC_HANDLE                 hThisObject
            This handle is actually the pointer of this object
            itself.

    return:     operation status.

**********************************************************************/

ANSC_STATUS
CosaWifiRemove
    (
        ANSC_HANDLE                 hThisObject
    )
{
    ANSC_STATUS                     returnStatus = ANSC_STATUS_SUCCESS;
    PCOSA_BACKEND_MANAGER_OBJECT    pMyObject    = (PCOSA_BACKEND_MANAGER_OBJECT)hThisObject;

    if(!pMyObject)
        return returnStatus;

    /* Remove self */
    AnscFreeMemory((ANSC_HANDLE)pMyObject);

    return returnStatus;
}
