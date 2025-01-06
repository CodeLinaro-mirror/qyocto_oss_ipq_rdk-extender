/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include<stdio.h>
#include <unistd.h>

#include "map_logger.h"
#include "extender_services.h"

int main()
{
    EXTSVC_LOGI("Starting test_app");
    MAPServiceInit();
    while(1)
    {
        EXTSVC_LOGI("Running test_app");
        sleep(2);
    }
    return 0;
}
