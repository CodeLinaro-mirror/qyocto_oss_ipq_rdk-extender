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
#include "cosa_rdkextender_dml.h"
#include "cosa_rdkextender_apis.h"
#include "cosa_rdkextender_internal.h"
#include "plugin_main_apis.h"
#include "safec_lib_common.h"
#include "map_logger.h"
#include <ctype.h>
#include "nl80211_utils.h"
#include "platform_hal.h"

typedef struct wifi_security_pair {
  char     *name;
  COSA_DML_WIFI_SECURITY       TmpModeType;
} WIFI_SECURITY_PAIR;

static const WIFI_SECURITY_PAIR wifi_sec_type_table[] = {
  { "None",                COSA_DML_WIFI_SECURITY_None },
  { "WEP-64",              COSA_DML_WIFI_SECURITY_WEP_64 },
  { "WEP-128",             COSA_DML_WIFI_SECURITY_WEP_128 },
  { "WPA-Personal",        COSA_DML_WIFI_SECURITY_WPA_Personal },
  { "WPA2-Personal",       COSA_DML_WIFI_SECURITY_WPA2_Personal },
  { "WPA-WPA2-Personal",   COSA_DML_WIFI_SECURITY_WPA_WPA2_Personal },
  { "WPA-Enterprise",      COSA_DML_WIFI_SECURITY_WPA_Enterprise },
  { "WPA2-Enterprise",     COSA_DML_WIFI_SECURITY_WPA2_Enterprise },
  { "WPA-WPA2-Enterprise", COSA_DML_WIFI_SECURITY_WPA_WPA2_Enterprise },
  { "WPA3-Personal",       COSA_DML_WIFI_SECURITY_WPA3_Personal },
  { "WPA3-Personal-Transition", COSA_DML_WIFI_SECURITY_WPA3_Personal_Transition }
};

#define NUM_WIFI_SEC_TYPES (sizeof(wifi_sec_type_table)/sizeof(wifi_sec_type_table[0]))

static int wifi_sec_type_from_name(char *name, int *type_ptr)
{
  int rc = -1;
  int ind = -1;
  unsigned int i = 0;
  if((name == NULL) || (type_ptr == NULL))
     return 0;
  for (i = 0 ; i < NUM_WIFI_SEC_TYPES ; ++i)
  {
      rc = strcmp_s(name, strlen(name), wifi_sec_type_table[i].name, &ind);
      ERR_CHK(rc);
      if((rc == EOK) && (!ind))
      {
          *type_ptr = wifi_sec_type_table[i].TmpModeType;
          return 1;
      }
  }
  return 0;
}

/***********************************************************************

 APIs for Object:

    DeviceInfo.

    *  DeviceInfo_GetParamStringValue

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        DeviceInfo_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

ULONG
DeviceInfo_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pulSize
    )
{

    UNREFERENCED_PARAMETER(hInsContext);

    /* check the parameter name and return the corresponding value */

    if (strcmp(ParamName, "ModelName") == 0)
    {
        if (*pulSize <= 64) {
            *pulSize = 64 + 1;
            return 1;
        }

        if (platform_hal_GetModelName(pValue) != RETURN_OK)
            return -1;

        return 0;
    }

    if ((strcmp(ParamName, "SoftwareVersion") == 0))
    {
        if (*pulSize <= 64) {
            *pulSize = 64 + 1;
            return 1;
        }

        if (platform_hal_GetFirmwareName(pValue, *pulSize) != RETURN_OK)
            return -1;

        return 0;
    }

    if (strcmp(ParamName, "SerialNumber") == 0)
    {
        /* collect value */
        CosaDmlDiGetSerialNumber(NULL, pValue, pulSize);
        return 0;
    }

    return -1;
}

/***********************************************************************

 APIs for Object:

   DeviceInfo.X_IPQ_Extender.

    *  X_IPQ_Extender_GetParamStringValue
    *  X_IPQ_Extender_GetParamIntValue

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        X_IPQ_Extender_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

ULONG
X_IPQ_Extender_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pulSize
    )
{

    UNREFERENCED_PARAMETER(hInsContext);

    /* check the parameter name and return the corresponding value */

    if (strcmp(ParamName, "OnboardingStatus") == 0)
    {
        /* collect value */
        if (CosaDmlDcGetOnboardingStatus(NULL, pValue, pulSize) != ANSC_STATUS_SUCCESS)
            return -1;

        return 0;
    }

    if (strcmp(ParamName, "GatewayConnectivityStatus") == 0)
    {
        /* collect value */
        if (CosaDmlDcGetConnectionStatus(NULL, pValue, pulSize) != ANSC_STATUS_SUCCESS)
            return -1;

        return 0;
    }

    return -1;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        X_IPQ_Extender_GetParamIntValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                int*                        pInt
            );

    description:

        This function is called to retrieve integer parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                int*                        pInt
                The buffer of returned integer value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
X_IPQ_Extender_GetParamIntValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        int*                        pInt
    )
{

    UNREFERENCED_PARAMETER(hInsContext);
    if (strcmp(ParamName, "WiFiBHLinkRSSI") == 0)
    {
        /* collect value */
        *pInt = 0;
        return TRUE;
    }

    return FALSE;
}

/***********************************************************************

 APIs for Object:

    DeviceControl.

    *  X_CISCO_COM_DeviceControl_GetParamStringValue
    *  X_CISCO_COM_DeviceControl_SetParamStringValue

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        X_CISCO_COM_DeviceControl_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

BOOL
X_CISCO_COM_DeviceControl_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pString
    )
{

    UNREFERENCED_PARAMETER(hInsContext);
    PCOSA_DATAMODEL_DEVICECONTROL      pMyObject = (PCOSA_DATAMODEL_DEVICECONTROL)g_pCosaBEManager->hDeviceControl;
    errno_t                            rc        = -1;
    int                                ind       = -1;
    ANSC_STATUS                        retStatus = ANSC_STATUS_SUCCESS;

    if((ParamName == NULL) || (pString == NULL))
        return FALSE;

    /* check the parameter name and set the corresponding value */

    rc = strcmp_s("RebootDevice", strlen("RebootDevice"), ParamName, &ind);
    ERR_CHK(rc);
    if((rc == EOK) && (!ind))
    {
        rc = STRCPY_S_NOCLOBBER((char *)pMyObject->RebootDevice, sizeof(pMyObject->RebootDevice), pString);
        if(rc != EOK)
        {
            ERR_CHK(rc);
            return FALSE;
        }

        retStatus = CosaDmlDcSetRebootDevice(NULL, (char*)pMyObject->RebootDevice);
	if (retStatus != ANSC_STATUS_SUCCESS)
	    return FALSE;

        return TRUE;
    }

    rc = strcmp_s("FactoryReset", strlen("FactoryReset"), ParamName, &ind);
    ERR_CHK(rc);
    if((rc == EOK) && (!ind))
    {
        rc = STRCPY_S_NOCLOBBER((char *)pMyObject->FactoryReset, sizeof(pMyObject->FactoryReset), pString);
        if(rc != EOK)
        {
            ERR_CHK(rc);
            return FALSE;
        }

        retStatus = CosaDmlDcSetFactoryReset(NULL, (char*)pMyObject->FactoryReset);
        if (retStatus != ANSC_STATUS_SUCCESS)
            return FALSE;

        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        X_CISCO_COM_DeviceControl_SetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pString
            );

    description:

        This function is called to set string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pString
                The updated string value;

    return:     TRUE if succeeded.

**********************************************************************/

ULONG
X_CISCO_COM_DeviceControl_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pulSize
    )
{
    UNREFERENCED_PARAMETER(hInsContext);
    UNREFERENCED_PARAMETER(pulSize);
    //PCOSA_DATAMODEL_DEVICECONTROL   pMyObject = (PCOSA_DATAMODEL_DEVICECONTROL)g_pCosaBEManager->hDeviceControl;

    /* check the parameter name and return the corresponding value */
    if (strcmp(ParamName, "RebootDevice") == 0)
    {
        /* collect value */
        if (CosaDmlDcGetRebootDevice(NULL, pValue) != ANSC_STATUS_SUCCESS)
            return -1;

        return 0;
    }

    if (strcmp(ParamName, "FactoryReset") == 0)
    {
        /* collect value */
        if (CosaDmlDcGetFactoryReset(NULL, pValue) != ANSC_STATUS_SUCCESS)
            return -1;

        return 0;

    }

    return -1;
}

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.

    *  EndPoints_GetEntryCount
    *  EndPoints_GetEntry
    *  EndPoints_GetParamBoolValue
    *  EndPoints_GetParamUlongValue
    *  EndPoints_GetParamStringValue
    *  EndPoints_SetParamBoolValue
    *  EndPoints_SetParamStringValue
    *  EndPoints_Commit

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        EndPoints_GetEntryCount
            (
                ANSC_HANDLE                 hInsContext
            );

    description:

        This function is called to retrieve the count of the table.

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

    return:     The count of the table

**********************************************************************/

ULONG
EndPoints_GetEntryCount
    (
        ANSC_HANDLE                 hInsContext
    )
{
    UNREFERENCED_PARAMETER(hInsContext);
    ULONG                           Endpoints_Count = 3;
    return Endpoints_Count;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ANSC_HANDLE
        EndPoints_GetEntry
            (
                ANSC_HANDLE                 hInsContext,
                ULONG                       nIndex,
                ULONG*                      pInsNumber
            );

    description:

        This function is called to retrieve the entry specified by the index.

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                ULONG                       nIndex,
                The index of this entry;

                ULONG*                      pInsNumber
                The output instance number;

    return:     The handle to identify the entry

**********************************************************************/

ANSC_HANDLE
EndPoints_GetEntry
    (
        ANSC_HANDLE                 hInsContext,
        ULONG                       nIndex,
        ULONG*                      pInsNumber
    )
{

    PCOSA_DATAMODEL_WIFI            pMyObject       = (PCOSA_DATAMODEL_WIFI     )g_pCosaBEManager->hWifi;
    PCOSA_CONTEXT_LINK_OBJECT       pLinkObjEp      = (PCOSA_CONTEXT_LINK_OBJECT)NULL;
    PSINGLE_LINK_ENTRY              pSLinkEntryEp   = (PSINGLE_LINK_ENTRY       )NULL;

    UNREFERENCED_PARAMETER(hInsContext);
    pSLinkEntryEp = AnscQueueGetEntryByIndex(&pMyObject->EndPointQueue, nIndex);

    if ( pSLinkEntryEp )
    {
        pLinkObjEp  = ACCESS_COSA_CONTEXT_LINK_OBJECT(pSLinkEntryEp);

        *pInsNumber = pLinkObjEp->InstanceNumber;
    }

    return pLinkObjEp; /* return the handle */

}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        EndPoints_GetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL*                       pBool
            );

    description:

        This function is called to retrieve Boolean parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL*                       pBool
                The buffer of returned boolean value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
EndPoints_GetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL*                       pBool
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj     = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp      = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;

    if (strcmp(ParamName, "Enable") == 0)
    {
        /* collect value */
        *pBool = pWifiEp->EP.Cfg.bEnabled;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        EndPoints_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

ULONG
EndPoints_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj     = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp      = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;
    errno_t                         rc           = -1;

    if (strcmp(ParamName, "Alias") == 0)
    {
        /* collect value */
        if ( AnscSizeOfString(pWifiEp->EP.Cfg.Alias) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEp->EP.Cfg.Alias);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEp->EP.Cfg.Alias)+1;
            return 1;
        }

        return 0;
    }

    if (strcmp(ParamName, "ProfileReference") == 0)
    {
        /* collect value */
        if ( AnscSizeOfString(pWifiEp->EP.Cfg.ProfileReference) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEp->EP.Cfg.ProfileReference);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEp->EP.Cfg.ProfileReference)+1;
            return 1;
        }
        return 0;

    }

    if (strcmp(ParamName, "SSIDReference") == 0)
    {
        /* collect value */
        if ( AnscSizeOfString(pWifiEp->EP.Cfg.SSIDReference) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEp->EP.Cfg.SSIDReference);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEp->EP.Cfg.SSIDReference)+1;
            return 1;
        }
        return 0;

    }

    return -1;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        EndPoints_SetParamUlongValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                ULONG                       uValue
            );

    description:

        This function is called to set ULONG parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                ULONG                       uValue
                The updated ULONG value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
EndPoints_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj     = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp      = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;

    if (strcmp(ParamName, "Status") == 0)
    {
        /* collect value */
        *pUlong = pWifiEp->EP.Cfg.Status;
        return TRUE;
    }

    if (strcmp(ParamName, "ProfileNumberOfEntries") == 0)
    {
        /* collect value */
        *pUlong = pWifiEp->EP.Cfg.ProfileNumberOfEntries;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        EndPoints_SetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL                        bValue
            );

    description:

        This function is called to set BOOL parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL                        bValue
                The updated BOOL value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
EndPoints_SetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL                        bValue
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj     = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp      = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;

    if (strcmp(ParamName, "Enable") == 0)
    {
        pWifiEp->EP.Cfg.bEnabled = bValue;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        EndPoints_SetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pString
            );

    description:

        This function is called to set string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pString
                The updated string value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
EndPoints_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj     = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp      = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;
    errno_t                         rc           = -1;

    if((strValue == NULL) || (ParamName == NULL))
    {
       CcspTraceInfo(("RDK_LOG_WARN, %s %s:%d\n",__FILE__, __FUNCTION__,__LINE__));
       return FALSE;
    }

    /* check the parameter name and set the corresponding value */
    if (strcmp(ParamName, "Alias") == 0)
    {
        /* save update to backup */
        rc = STRCPY_S_NOCLOBBER( pWifiEp->EP.Cfg.Alias, sizeof(pWifiEp->EP.Cfg.Alias), strValue );
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "ProfileReference") == 0)
    {
        rc = STRCPY_S_NOCLOBBER( pWifiEp->EP.Cfg.ProfileReference, sizeof(pWifiEp->EP.Cfg.ProfileReference), strValue );
        ERR_CHK(rc);
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        EndPoints_Commit
            (
                ANSC_HANDLE                 hInsContext
            );

    description:

        This function is called to finally commit all the update.

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

    return:     The status of the operation.

**********************************************************************/

ULONG
EndPoints_Commit
    (
        ANSC_HANDLE                 hInsContext
    )
{

    PCOSA_DATAMODEL_WIFI            pMyObject     = (PCOSA_DATAMODEL_WIFI     )g_pCosaBEManager->hWifi;
    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj      = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp       = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;
    PSINGLE_LINK_ENTRY              pSLinkEntry   = (PSINGLE_LINK_ENTRY       )NULL;
    PCOSA_CONTEXT_LINK_OBJECT       pSSIDLinkObj  = (PCOSA_CONTEXT_LINK_OBJECT)NULL;
    CHAR                            PathName[64]  = {0};
    ANSC_STATUS                     returnStatus  = ANSC_STATUS_SUCCESS;
    errno_t                         rc            = -1;

    pSLinkEntry = AnscQueueGetFirstEntry(&pMyObject->EndPointQueue);

    while ( pSLinkEntry )
    {
        pSSIDLinkObj = ACCESS_COSA_CONTEXT_LINK_OBJECT(pSLinkEntry);

        rc = sprintf_s(PathName, sizeof(PathName), "Device.WiFi.SSID.%lu.", pSSIDLinkObj->InstanceNumber);
        if(rc < EOK)
        {
            ERR_CHK(rc);
        }

        if ( strcmp(pWifiEp->EP.Cfg.SSIDReference, PathName) == 0)
        {
            break;
        }

        pSLinkEntry = AnscQueueGetNextEntry(pSLinkEntry);
    }

    if ( pSLinkEntry )
    {
        returnStatus = CosaDmlWiFiEpSetCfg(NULL, &pWifiEp->EP.Cfg);

        if (returnStatus != ANSC_STATUS_SUCCESS)
        {
            return ANSC_STATUS_FAILURE;
        }

    }

    return ANSC_STATUS_SUCCESS;
}

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.Stats.

    *  Stats_GetParamIntValue
    *  Stats_GetParamUlongValue

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Stats_GetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL*                       pBool
            );

    description:

        This function is called to retrieve Boolean parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL*                       pBool
                The buffer of returned boolean value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Stats_GetParamIntValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        int*                        pInt
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj       = (PCOSA_CONTEXT_LINK_OBJECT )hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp        = (PCOSA_DML_WIFI_EP       )pLinkObj->hContext;
    PCOSA_DML_WIFI_EP_STATS         pWifiEpStats   = (PCOSA_DML_WIFI_EP_STATS )&pWifiEp->Stats;

    CosaDmlWiFiEpGetStats(NULL, pWifiEp->EP.Cfg.InstanceNumber, pWifiEpStats);

    if (strcmp(ParamName, "SignalStrength") == 0)
    {
        /* collect value */
        *pInt = pWifiEpStats->SignalStrength;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Stats_GetParamUlongValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                ULONG*                      pULong
            );

    description:

        This function is called to retrieve ULONG parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                ULONG*                      pULong
                The buffer of returned ULONG value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Stats_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    )
{

    //PCOSA_DATAMODEL_WIFI            pMyObject      = (PCOSA_DATAMODEL_WIFI     )g_pCosaBEManager->hWifi;
    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj       = (PCOSA_CONTEXT_LINK_OBJECT )hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp        = (PCOSA_DML_WIFI_EP       )pLinkObj->hContext;
    PCOSA_DML_WIFI_EP_STATS         pWifiEpStats   = (PCOSA_DML_WIFI_EP_STATS )&pWifiEp->Stats;

    CosaDmlWiFiEpGetStats(NULL, pWifiEp->EP.Cfg.InstanceNumber, pWifiEpStats);

    if (strcmp(ParamName, "LastDataDownlinkRate") == 0)
    {
        /* collect value */
        *pUlong = pWifiEpStats->LastDataDownlinkRate;
        return TRUE;
    }

    if (strcmp(ParamName, "LastDataUplinkRate") == 0)
    {
        /* collect value */
        *pUlong = pWifiEpStats->LastDataUplinkRate;
        return TRUE;
    }

    if (strcmp(ParamName, "Retransmissions") == 0)
    {
        /* collect value */
        *pUlong = pWifiEpStats->Retransmissions;
        return TRUE;
    }

    return FALSE;
}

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

static ANSC_STATUS GetInsNumsByWifiEpProfile(PCOSA_DML_WIFI_EP_PF_CFG pWifiEpPf, ULONG *epIns, ULONG *profileIdx)
{
    PCOSA_DATAMODEL_WIFI        pWiFi       = (PCOSA_DATAMODEL_WIFI)g_pCosaBEManager->hWifi;
    PSINGLE_LINK_ENTRY          pEPLink     = NULL;
    PCOSA_CONTEXT_LINK_OBJECT   pEPLinkObj  = NULL;
    PCOSA_DML_WIFI_EP           pWiFiEP     = NULL;
    int                         i;

    /* for each Device.WiFi.EndPoint.{i}. */
    for (   pEPLink = AnscSListGetFirstEntry(&pWiFi->EndPointQueue);
            pEPLink != NULL;
            pEPLink = AnscSListGetNextEntry(pEPLink)
        )
    {
        pEPLinkObj = ACCESS_COSA_CONTEXT_LINK_OBJECT(pEPLink);
        if (!pEPLinkObj)
            continue;
        pWiFiEP = (PCOSA_DML_WIFI_EP)pEPLinkObj->hContext;

        /* for each Device.WiFi.EndPoint.{i}.Profile.{i}. */
        for (i = 0; i < COSA_DML_WIFI_EP_PROFILE_MAX; i++)
        {
            if ((ANSC_HANDLE)pWifiEpPf == (ANSC_HANDLE)&pWiFiEP->Profile.Cfg[i])
            {
                /* found */
                *epIns = pWiFiEP->EP.Cfg.InstanceNumber;
                *profileIdx = i+1;
                return ANSC_STATUS_SUCCESS;
            }
        }
    }
    CCSP_LOGE("%s:%d:FAILED\n",__func__, __LINE__);
    return ANSC_STATUS_FAILURE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        Profile_GetEntryCount
            (
                ANSC_HANDLE                 hInsContext
            );

    description:

        This function is called to retrieve the count of the table.

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

    return:     The count of the table

**********************************************************************/

ULONG
Profile_GetEntryCount
    (
        ANSC_HANDLE                 hInsContext
    )
{
    UNREFERENCED_PARAMETER(hInsContext);
    return COSA_DML_WIFI_EP_PROFILE_MAX;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ANSC_HANDLE
        Profile_GetEntry
            (
                ANSC_HANDLE                 hInsContext,
                ULONG                       nIndex,
                ULONG*                      pInsNumber
            );

    description:

        This function is called to retrieve the entry specified by the index.

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                ULONG                       nIndex,
                The index of this entry;

                ULONG*                      pInsNumber
                The output instance number;

    return:     The handle to identify the entry

**********************************************************************/

ANSC_HANDLE
Profile_GetEntry
    (
        ANSC_HANDLE                 hInsContext,
        ULONG                       nIndex,
        ULONG*                      pInsNumber
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj     = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp      = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;
    PCOSA_DML_WIFI_PF_CFG           pWifiEpPf    = (PCOSA_DML_WIFI_PF_CFG    )&pWifiEp->Profile;

    if (nIndex >= COSA_DML_WIFI_EP_PROFILE_MAX)
        return (ANSC_HANDLE)NULL;

    *pInsNumber = nIndex + 1;
    return (ANSC_HANDLE)&pWifiEpPf->Cfg[nIndex];

}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Profile_GetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL*                       pBool
            );

    description:

        This function is called to retrieve Boolean parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL*                       pBool
                The buffer of returned boolean value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Profile_GetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL*                       pBool
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG        pWifiEpPf    = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                           epIns        = 0;
    ULONG                           profileIndex = 0;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "Enable") == 0)
    {
        /* collect value */
        *pBool = pWifiEpPf->bEnabled;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Profile_GetParamUlongValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                ULONG*                      puLong
            );

    description:

        This function is called to retrieve ULONG parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                ULONG*                      puLong
                The buffer of returned ULONG value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Profile_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG        pWifiEpPf    = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                           epIns        = 0;
    ULONG                           profileIndex = 0;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "Priority") == 0)
    {
        /* collect value */
        *pUlong = pWifiEpPf->Priority;
        return TRUE;
    }

    if (strcmp(ParamName, "Status") == 0)
    {
        /* collect value */
        *pUlong = pWifiEpPf->Status;
         return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        Profile_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

ULONG
Profile_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG        pWifiEpPf    = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                           epIns        = 0;
    ULONG                           profileIndex = 0;
    errno_t                         rc           = -1;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "Alias") == 0)
    {
        /* collect value */
        if( AnscSizeOfString(pWifiEpPf->Alias) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->Alias);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEpPf->Alias)+1;
            return 1;
        }
        return TRUE;
    }

    if (strcmp(ParamName, "SSID") == 0)
    {
        /* collect value */
        if( AnscSizeOfString(pWifiEpPf->SSID) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->SSID);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEpPf->SSID)+1;
            return 1;
        }
        return TRUE;
    }

    if (strcmp(ParamName, "Location") == 0)
    {
        /* collect value */
        if( AnscSizeOfString(pWifiEpPf->Location) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->Location);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEpPf->Location)+1;
            return 1;
        }
        return TRUE;
    }
    return -1;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Profile_SetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL                        bValue
            );

    description:

        This function is called to set BOOL parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL                        bValue
                The updated BOOL value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Profile_SetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL                        bValue
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG       pWifiEpPf       = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                          epIns           = 0;
    ULONG                          profileIndex    = 0;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "Enable") == 0)
    {
        pWifiEpPf->bEnabled = bValue;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Profile_SetParamUlongValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                ULONG                       uValue
            );

    description:

        This function is called to set ULONG parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                ULONG                       uValue
                The updated ULONG value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Profile_SetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG                       uValuepUlong
    )
{


    PCOSA_DML_WIFI_EP_PF_CFG       pWifiEpPf       = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                          epIns           = 0;
    ULONG                          profileIndex    = 0;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "Priority") == 0)
    {
        pWifiEpPf->Priority = uValuepUlong;
        return TRUE;
    }
    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Profile_SetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pString
            );

    description:

        This function is called to set string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pString
                The updated string value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Profile_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    )
{
    PCOSA_DML_WIFI_EP_PF_CFG       pWifiEpPf       = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                          epIns           = 0;
    ULONG                          profileIndex    = 0;
    errno_t                        rc              = -1;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "Alias") == 0)
    {
        rc = STRCPY_S_NOCLOBBER( pWifiEpPf->Alias, sizeof(pWifiEpPf->Alias), strValue );
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "SSID") == 0)
    {
        rc = STRCPY_S_NOCLOBBER( pWifiEpPf->Alias, sizeof(pWifiEpPf->Alias), strValue );
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "Location") == 0)
    {
        rc = STRCPY_S_NOCLOBBER( pWifiEpPf->Alias, sizeof(pWifiEpPf->Alias), strValue );
        ERR_CHK(rc);
        return TRUE;
    }

    return FALSE;
}

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.Profile{i}.Security.

    *  Security_GetParamUlongValue
    *  Security_GetParamStringValue
    *  Security_SetParamStringValue

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Security_GetParamUlongValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                ULONG*                      puLong
            );

    description:

        This function is called to retrieve ULONG parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                ULONG*                      puLong
                The buffer of returned ULONG value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Security_GetParamUlongValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        ULONG*                      pUlong
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG       pWifiEpPf       = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;

    if (strcmp(ParamName, "ModeEnabled") == 0)
    {
        /* collect value */
        *pUlong = pWifiEpPf->Sec.ModeEnabled;
        return 0;
    }

    return -1;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        Security_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

ULONG
Security_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG       pWifiEpPf       = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    errno_t                        rc              = -1;

    if (strcmp(ParamName, "WEPKey") == 0)
    {
        /* collect value */
        if (pWifiEpPf->Sec.ModeEnabled == COSA_DML_WIFI_SECURITY_WEP_64 )
        {
            rc = sprintf_s
            (
                pValue,
                *pUlSize,
                "%02X%02X%02X%02X%02X",
                pWifiEpPf->Sec.WEPKeyp[0],
                pWifiEpPf->Sec.WEPKeyp[1],
                pWifiEpPf->Sec.WEPKeyp[2],
                pWifiEpPf->Sec.WEPKeyp[3],
                pWifiEpPf->Sec.WEPKeyp[4]
            );
            if(rc < EOK)
            {
                ERR_CHK(rc);
            }
        }
        else if ( pWifiEpPf->Sec.ModeEnabled == COSA_DML_WIFI_SECURITY_WEP_128 )
        {
            rc = sprintf_s
            (
                pValue,
                *pUlSize,
                "%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",
                pWifiEpPf->Sec.WEPKeyp[0],
                pWifiEpPf->Sec.WEPKeyp[1],
                pWifiEpPf->Sec.WEPKeyp[2],
                pWifiEpPf->Sec.WEPKeyp[3],
                pWifiEpPf->Sec.WEPKeyp[4],
                pWifiEpPf->Sec.WEPKeyp[5],
                pWifiEpPf->Sec.WEPKeyp[6],
                pWifiEpPf->Sec.WEPKeyp[7],
                pWifiEpPf->Sec.WEPKeyp[8],
                pWifiEpPf->Sec.WEPKeyp[9],
                pWifiEpPf->Sec.WEPKeyp[10],
                pWifiEpPf->Sec.WEPKeyp[11],
                pWifiEpPf->Sec.WEPKeyp[12]
            );
            if(rc < EOK)
            {
                ERR_CHK(rc);
            }
        }
        else
        {
            return -1;
        }

        return 0;
    }

    if (strcmp(ParamName, "PreSharedKey") == 0)
    {
        /* collect value */

        if ( AnscSizeOfString(pWifiEpPf->Sec.PreSharedKey) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->Sec.PreSharedKey);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEpPf->Sec.PreSharedKey)+1;
            return 1;
        }

        return 0;
    }

    if (strcmp(ParamName, "KeyPassphrase") == 0)
    {
        /* collect value */

        if ( AnscSizeOfString(pWifiEpPf->Sec.KeyPassphrase) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->Sec.KeyPassphrase);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEpPf->Sec.KeyPassphrase)+1;
            return 1;
        }

        return 0;
    }

    if (strcmp(ParamName, "SAEPassphrase") == 0)
    {
        /* collect value */

        if (AnscSizeOfString(pWifiEpPf->Sec.SAEPassphrase) > 0)
        {
            if  ( AnscSizeOfString(pWifiEpPf->Sec.SAEPassphrase) < *pUlSize)
            {
                rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->Sec.SAEPassphrase);
                ERR_CHK(rc);
                return 0;
            }
            else
            {
                *pUlSize = AnscSizeOfString(pWifiEpPf->Sec.SAEPassphrase)+1;
                return 1;
            }
        }

        return 0;
    }

    if (strcmp(ParamName, "MFPConfig") == 0)
    {
        /* collect value */

        if (AnscSizeOfString(pWifiEpPf->Sec.MFPConfig) > 0)
        {
            if  ( AnscSizeOfString(pWifiEpPf->Sec.MFPConfig) < *pUlSize)
            {
                rc = strcpy_s(pValue, *pUlSize, pWifiEpPf->Sec.MFPConfig);
                ERR_CHK(rc);
                return 0;
            }
            else
            {
                *pUlSize = AnscSizeOfString(pWifiEpPf->Sec.MFPConfig)+1;
                return 1;
            }
        }

        return 0;
    }

    return -1;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        Security_SetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL                        bValue
            );

    description:

        This function is called to set BOOL parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL                        bValue
                The updated BOOL value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
Security_SetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       strValue
    )
{

    PCOSA_DML_WIFI_EP_PF_CFG       pWifiEpPf       = (PCOSA_DML_WIFI_EP_PF_CFG )hInsContext;
    ULONG                          epIns           = 0;
    ULONG                          profileIndex    = 0;
    errno_t                        rc              = -1;
    COSA_DML_WIFI_SECURITY         TmpMode;

    if (GetInsNumsByWifiEpProfile(pWifiEpPf, &epIns, &profileIndex) != ANSC_STATUS_SUCCESS)
    {
        return -1;
    }

    if (strcmp(ParamName, "ModeEnabled") == 0)
    {
        if (!wifi_sec_type_from_name(strValue, (int *)&TmpMode))
        {
            CcspTraceWarning(("Invalid Mode\n"));
            return FALSE;
        }
        pWifiEpPf->Sec.ModeEnabled = TmpMode;
        return TRUE;
    }

    if (strcmp(ParamName, "WEPKey") == 0)
    {
        rc = strcpy_s(pWifiEpPf->Sec.WEPKeyp, sizeof(pWifiEpPf->Sec.WEPKeyp), strValue);
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "PreSharedKey") == 0)
    {
        rc = strcpy_s(pWifiEpPf->Sec.PreSharedKey, sizeof(pWifiEpPf->Sec.PreSharedKey), strValue);
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "KeyPassphrase") == 0)
    {
        rc = strcpy_s(pWifiEpPf->Sec.KeyPassphrase, sizeof(pWifiEpPf->Sec.KeyPassphrase), strValue);
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "SAEPassphrase") == 0)
    {
        rc = strcpy_s(pWifiEpPf->Sec.SAEPassphrase, sizeof(pWifiEpPf->Sec.SAEPassphrase), strValue);
        ERR_CHK(rc);
        return TRUE;
    }

    if (strcmp(ParamName, "MFPConfig") == 0)
    {
        rc = strcpy_s(pWifiEpPf->Sec.MFPConfig, sizeof(pWifiEpPf->Sec.MFPConfig), strValue);
        ERR_CHK(rc);
        return TRUE;
    }

    return FALSE;
}

/***********************************************************************

 APIs for Object:

    WiFi.EndPoints.{i}.X_DPP.

    *  X_DPP_GetParamBoolValue
    *  X_DPP_GetParamStringValue
    *  X_DPP_SetParamBoolValue
    *  X_DPP_Commit

***********************************************************************/

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        X_DPP_GetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL*                       pBool
            );

    description:

        This function is called to retrieve Boolean parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL*                       pBool
                The buffer of returned boolean value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
X_DPP_GetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL*                       pBool
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj       = (PCOSA_CONTEXT_LINK_OBJECT )hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp        = (PCOSA_DML_WIFI_EP       )pLinkObj->hContext;
    PCOSA_DML_WIFI_EP_X_DPP         pWifiEpDpp     = (PCOSA_DML_WIFI_EP_X_DPP )&pWifiEp->DPP;

    if (strcmp(ParamName, "Enable") == 0)
    {
        /* collect value */
        *pBool = pWifiEpDpp->bEnabled;
        return TRUE;
    }

    if (strcmp(ParamName, "EnableChirp") == 0)
    {
        /* collect value */
        *pBool = pWifiEpDpp->bEnabledChirp;
        return TRUE;
    }

    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        X_DPP_GetParamStringValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                char*                       pValue,
                ULONG*                      pUlSize
            );

    description:

        This function is called to retrieve string parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                char*                       pValue,
                The string value buffer;

                ULONG*                      pUlSize
                The buffer of length of string value;
                Usually size of 1023 will be used.
                If it's not big enough, put required size here and return 1;

    return:     0 if succeeded;
                1 if short of buffer size; (*pUlSize = required size)
                -1 if not supported.

**********************************************************************/

ULONG
X_DPP_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj       = (PCOSA_CONTEXT_LINK_OBJECT )hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp        = (PCOSA_DML_WIFI_EP       )pLinkObj->hContext;
    PCOSA_DML_WIFI_EP_X_DPP         pWifiEpDpp     = (PCOSA_DML_WIFI_EP_X_DPP )&pWifiEp->DPP;
    errno_t                         rc             = -1;

    if (strcmp(ParamName, "OutputUri") == 0)
    {
        /* collect value */
        if ( AnscSizeOfString(pWifiEpDpp->output_uri) < *pUlSize)
        {
            rc = strcpy_s(pValue, *pUlSize, pWifiEpDpp->output_uri);
            ERR_CHK(rc);
            return 0;
        }
        else
        {
            *pUlSize = AnscSizeOfString(pWifiEpDpp->output_uri)+1;
            return 1;
        }
        return 0;
    }

    return -1;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        BOOL
        X_DPP_SetParamBoolValue
            (
                ANSC_HANDLE                 hInsContext,
                char*                       ParamName,
                BOOL                        bValue
            );

    description:

        This function is called to set BOOL parameter value;

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

                char*                       ParamName,
                The parameter name;

                BOOL                        bValue
                The updated BOOL value;

    return:     TRUE if succeeded.

**********************************************************************/

BOOL
X_DPP_SetParamBoolValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        BOOL                        bValue
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj       = (PCOSA_CONTEXT_LINK_OBJECT )hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp        = (PCOSA_DML_WIFI_EP       )pLinkObj->hContext;
    PCOSA_DML_WIFI_EP_X_DPP         pWifiEpDpp     = (PCOSA_DML_WIFI_EP_X_DPP )&pWifiEp->DPP;
    char buf[255] = {0};
    int ret = -1;

    if (strcmp(ParamName, "Enable") == 0)
    {
        ret = _syscmd("syscfg get extender.DPPOnboarded", buf, sizeof(buf));
        if ((ret != 0) || (strlen(buf) == 0)) {
            CCSP_LOGE("Failed getting extender.DPPOnboarded state");
            return -1;
        }

        if (atoi(buf) == 0) { 
            pWifiEpDpp->bEnabled = bValue;
            pWifiEpDpp->isDPPConfigChanged = TRUE;
            CCSP_LOGE("%s:%d:<DPP> Enable:%d changed\n",__func__, __LINE__, pWifiEpDpp->bEnabled);
            return TRUE;
        }
        
        if (pWifiEpDpp->bEnabled == bValue)
        {
            return TRUE;
        }
    }

    if (strcmp(ParamName, "EnableChirp") == 0)
    {
        if (pWifiEpDpp->bEnabledChirp == bValue)
        {
            return TRUE;
        }
        pWifiEpDpp->bEnabledChirp = bValue;
        pWifiEpDpp->isDPPConfigChanged = TRUE;
        CCSP_LOGE("%s:%d:<DPP> ChirpEnable:%d changed\n",__func__, __LINE__, pWifiEpDpp->bEnabledChirp);
        return TRUE;
    }

#if 0
    if (strcmp(ParamName, "X_DPP-IPQ_ApplySettings") == 0)
    {
        if (bValue == TRUE) {
            CCSP_LOGE("%s:%d:<DPP> X_DPP-IPQ_ApplySettings  \n",__func__, __LINE__);
            if (pWifiEpDpp->isDPPConfigChanged == TRUE)
            {
                CCSP_LOGE("%s:%d:<DPP> X_DPP-IPQ_ApplySettings  \n",__func__, __LINE__);
                if (X_DPP_Commit(hInsContext) == ANSC_STATUS_SUCCESS )
                {
                    CCSP_LOGE("%s:%d:<DPP> X_DPP-IPQ_ApplySettings true\n",__func__, __LINE__);
                    return TRUE;
                } else {
                    CCSP_LOGE("%s:%d:<DPP> X_DPP-IPQ_ApplySettings False\n",__func__, __LINE__);
                    return FALSE;
                }
            }
        }
        return TRUE;
    }
#endif
    return FALSE;
}

/**********************************************************************

    caller:     owner of this object

    prototype:

        ULONG
        X_DPP_Commit
            (
                ANSC_HANDLE                 hInsContext
            );

    description:

        This function is called to finally commit all the update.

    argument:   ANSC_HANDLE                 hInsContext,
                The instance handle;

    return:     The status of the operation.

**********************************************************************/

ULONG
X_DPP_Commit
    (
        ANSC_HANDLE                 hInsContext
    )
{

    PCOSA_CONTEXT_LINK_OBJECT       pLinkObj      = (PCOSA_CONTEXT_LINK_OBJECT)hInsContext;
    PCOSA_DML_WIFI_EP               pWifiEp       = (PCOSA_DML_WIFI_EP        )pLinkObj->hContext;
    PCOSA_DML_WIFI_EP_X_DPP         pWifiEpDpp     = (PCOSA_DML_WIFI_EP_X_DPP )&pWifiEp->DPP;
    ANSC_STATUS                     returnStatus  = ANSC_STATUS_SUCCESS;

    if (!pWifiEpDpp->isDPPConfigChanged) {
        return ANSC_STATUS_SUCCESS;
    } else {
        pWifiEpDpp->isDPPConfigChanged = FALSE;
        CCSP_LOGE("%s:%d:Apply DPP Configs \n",__func__, __LINE__);
        returnStatus = CosaDmlWiFiEpDppSetCfg(NULL, &pWifiEp->DPP);

        if (returnStatus != ANSC_STATUS_SUCCESS)
        {
            return ANSC_STATUS_FAILURE;
        }
    }

    return ANSC_STATUS_SUCCESS;
}
