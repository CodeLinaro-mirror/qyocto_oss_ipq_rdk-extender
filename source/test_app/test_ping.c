/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "extender_services.h"
#include <stdio.h>

#if defined(FEATURE_SUPPORT_RDKLOG)
#include "rdk_debug.h"
#endif

int main( int argc, char **argv )
{
    if(argc!=4){
        printf("Usage: %s <source-ip> <destination-ip> <interface>\n", argv[0]);
        return -1;
    }

    char *srcIP = argv[1];
    char *dstIP = argv[2];
    char *iface = argv[3];

#if defined(FEATURE_SUPPORT_RDKLOG)
    rdk_logger_init("/etc/debug.ini");
#endif

    if (pingll2(srcIP, dstIP, iface, 1, 3) == true){
        printf("\nPing successfull\n");
    }else{
        printf("\nPing failed\n");
    }

    return 0;
}

