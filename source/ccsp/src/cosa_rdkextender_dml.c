/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "ansc_platform.h"
#include "cosa_rdkextender_dml.h"
#include "safec_lib_common.h"
#include <ctype.h>

BOOL Backhaul_SetParamStringValue(ANSC_HANDLE hInsContext, char* ParamName, char* strValue)
{
    UNREFERENCED_PARAMETER(hInsContext);
    UNREFERENCED_PARAMETER(ParamName);
    UNREFERENCED_PARAMETER(strValue);
    return TRUE;
}

ULONG
Backhaul_GetParamStringValue
    (
        ANSC_HANDLE                 hInsContext,
        char*                       ParamName,
        char*                       pValue,
        ULONG*                      pUlSize
    )
{
    UNREFERENCED_PARAMETER(hInsContext);
    UNREFERENCED_PARAMETER(pValue);
    UNREFERENCED_PARAMETER(pUlSize);
    errno_t rc = -1;
    int ind = -1;
    /* check the parameter name and return the corresponding value */
    rc = strcmp_s("Type", strlen("Type"),ParamName, &ind);
    ERR_CHK(rc);
    if ((ind == 0) && (rc == EOK))
    {
        return 0;
    }
    return 1;
}
