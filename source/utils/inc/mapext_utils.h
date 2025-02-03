/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#ifndef _OS_UTILS_
#define _OS_UTILS_

#include <glib.h>

#define strlcpy(dest, src, size)            \
do                                          \
{                                           \
    g_strlcpy(dest, src, size);               \
}                                           \
while(0)

#define MACSTR "%02x:%02x:%02x:%02x:%02x:%02x" 
#define MAC2STR(a) a[0],a[1],a[2],a[3],a[4],a[5]
#define ARRAY_SZ(arr) (sizeof((arr)) / sizeof((arr)[0]))

#endif

