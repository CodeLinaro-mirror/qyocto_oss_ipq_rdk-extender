/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "extender_services.h"
#include <stdio.h>
#include <stdlib.h>

int main( int argc, char **argv )
{
    if(argc!=5){
        printf("Usage: %s <source-ip> <destination-ip> <interface> <vlan>\n", argv[0]);
        return -1;
    }

    char *srcIP = argv[1];
    char *dstIP = argv[2];
    char *iface = argv[3];
    int vlan = atoi(argv[4]);

    printf("Source IP: %s Destination IP: %s Interface: %s VLAN: %d\n", srcIP, dstIP, iface, vlan);

    if (pingll2(srcIP, dstIP, iface, vlan, 1, 3) == true){
        printf("\nPing successfull\n");
    }else{
        printf("\nPing failed\n");
    }

    return 0;
}
