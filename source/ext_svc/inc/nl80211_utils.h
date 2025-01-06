/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "map_logger.h"
#include "extender_services.h"

#include <netlink/netlink.h>
#include <netlink/socket.h>
#include <netlink/cache.h>
#include <netlink/route/link.h>

int map_nl80211_init(MAPExt_Device_t *pMAPExt_Dev);
void map_nl80211_get_eth_link_info(MAPExt_Device_t *);
int get_interface_ip4_address(const char *iface, char *ip_buffer, int size);
int get_default_gateway(char *gateway, int size, int timeout_sec);
bool check_bridge_exists(const char *bridge_name);
int create_bridge(const char *bridge_name);
int add_interface_to_bridge(const char *bridge_name, const char *interface_name);
int set_interface_up(const char *interface_name);
void _syscmd(char *cmd, char *retBuf, int retBufSize);

