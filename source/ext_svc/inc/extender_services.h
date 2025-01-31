/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#ifndef _EXTENDER_SERVICES_H_
#define _EXTENDER_SERVICES_H_

#include <sys/socket.h>
#include <linux/rtnetlink.h>
#include <stdbool.h>
#include <stdint.h>
#include <net/if.h>
#include <arpa/inet.h>

#include "queue.h"

#define DEFAULT_DHCP_LEASE_TIMEOUT 5
#define MAX_DHCP_LEASE_CHECK_CNT 5
#define DEFAULT_WIFI_BSTA_ASSOC_RETRY_COUNT 3
#define DEFAULT_PRIMARY_BRIDGE "brlan0"
#define STATE_MACHINE_TIMEOUT 5
#define DEFAULT_PING_TIMEOUT 1
#define DEFAULT_PING_RETRY_COUNT 3

#define MAX_CMD_BUFFER 256
#define MAX_RES_BUFFER 512
#define GATEWAY_IP_GET_TIMEOUT 3

#define MAP_EXT_STATUS_LIST \
    MAP_EXT_STATUS(STATE_INITIALIZE) \
    MAP_EXT_STATUS(STATE_WAIT_FOR_DHCP_LEASE) \
    MAP_EXT_STATUS(STATE_PING_ETH_BH_START) \
    MAP_EXT_STATUS(STATE_PING_ETH_BH_SUCCESS) \
    MAP_EXT_STATUS(STATE_PING_ETH_BH_FAILED) \
    MAP_EXT_STATUS(STATE_PING_WIFI_BH_START) \
    MAP_EXT_STATUS(STATE_WIFI_BH_ASSOCIATED) \
    MAP_EXT_STATUS(STATE_WIFI_BH_NOT_ASSOCIATED) \
    MAP_EXT_STATUS(STATE_PING_WIFI_BH_SUCCESS) \
    MAP_EXT_STATUS(STATE_PING_WIFI_BH_FAILED)

typedef enum {
    #define MAP_EXT_STATUS(name) name,
    MAP_EXT_STATUS_LIST
    #undef MAP_EXT_STATUS
} eMAPExt_State;

#define MAP_EXT_EVENT_TYPE_LIST \
    MAP_EXT_EVENT_TYPE(EVENT_START) \
    MAP_EXT_EVENT_TYPE(EVENT_DHCP_IP_LEASED) \
    MAP_EXT_EVENT_TYPE(EVENT_DHCP_NO_IP) \
    MAP_EXT_EVENT_TYPE(EVENT_PING_SUCCESS) \
    MAP_EXT_EVENT_TYPE(EVENT_PING_FAILURE) \
    MAP_EXT_EVENT_TYPE(EVENT_WIFI_ASSOC_SUCCESS) \
    MAP_EXT_EVENT_TYPE(EVENT_WIFI_ASSOC_FAILURE)
    
typedef enum {
    #define MAP_EXT_EVENT_TYPE(name) name,
    MAP_EXT_EVENT_TYPE_LIST
    #undef MAP_EXT_EVENT_TYPE
} eMAPExt_Event;

typedef struct MAPExt_event {
    eMAPExt_Event type;
    union {
        char ifname[IFNAMSIZ];
        int ping_status;
    } u;
} MAPExt_Event_t;

typedef struct MultiAPExtenderInterface {
    char ifname[IFNAMSIZ];
    uint8_t flags;
    struct MultiAPExtenderInterface *next;
} MAPExt_Interface_t;

typedef struct MultiAPExtenderFronthaul {
    uint8_t numFH;
    uint8_t macaddr[6];
    bool Ifstate;
} MAPExt_FronthaulBSS_t;

typedef struct MultiAPExtenderBackhaul {
    uint8_t numBH;
    uint8_t macaddr[6];
    bool Ifstate;
} MAPExt_BackhaulBSS_t;

typedef struct MultiAPExtenderProfile {
    MAPExt_FronthaulBSS_t FHInfo;
    MAPExt_BackhaulBSS_t BHInfo;
} MAPExt_Profile_t;

typedef struct {
    int timeout;
    int retry_limit;
} MAPExt_ping_configs_t;

typedef struct MultiAPExtenderConfigs {
    uint8_t DHCPLeaseTimeout;
    uint8_t wifiBStaAssocRetryCount;
    char PrimaryBridge[IFNAMSIZ];
    MAPExt_ping_configs_t pingConfig;
} MAPExt_Service_Configs_t;

typedef struct MultiApExtenderRouteNetlink {
    struct nl_sock *sock;
} MAPExt_Rtnl_t;

typedef struct MultiApExtenderBHLinkInfo {
    char BHActiveLink[IFNAMSIZ];
    bool GWReachable;
} MAPExt_BackhaulLinkData_t;

typedef struct MultiAPExtenderData {
    int32_t MultiAPAgentEventFd;
    int32_t rtnlInterfaceEventFd;
    MAPExt_Rtnl_t rtnlInfo;
    int32_t cloningState;
    MAPExt_BackhaulLinkData_t BHLinkInfo;
    eMAPExt_State state;
    pthread_cond_t event_cond;
    pthread_mutex_t event_lock;
    pthread_cond_t ping_cond;
    pthread_mutex_t ping_lock;
    Queue_t* ping_queue;
    bool run_sm;
    bool run_pinger;
    struct timespec last_event_time;
    Queue_t *event_queue;
    char primaryBridgeIp[INET_ADDRSTRLEN];
    char gatewayIp[INET_ADDRSTRLEN];
    int DHCP_lease_check_cnt;
} MAPExt_Data_t;

typedef struct {
    char radio_2g_ifname[IFNAMSIZ];
    char radio_5g_ifname[IFNAMSIZ];
    char radio_6g_ifname[IFNAMSIZ];
} MAPExt_platform_priv_t;

typedef struct MultiAPExtender {
    MAPExt_Interface_t *ethIntfList;
    MAPExt_Profile_t ProfileInfo;  //map event --> interface syscfg read --> VAPCreate/configurations
    MAPExt_Service_Configs_t Conf;
    MAPExt_Data_t Data;
    MAPExt_platform_priv_t platformPriv;
} MAPExt_Device_t;

typedef struct {
    char ifname[IFNAMSIZ];
    int vlan;
    int timeout_sec;
    int retry_cnt;
} ping_ele_t;

void sm_queue_push(MAPExt_Device_t* pMapExtDev,MAPExt_Event_t*  event);
MAPExt_Device_t* MAPServiceInit(void);
bool pingll2 (char *srcIP, char *dstIP, char *iface, int vlan, int timeout, int retry);
int restart_udhcpc(char* bridge);

#endif /* _EXTENDER_SERVICES_H_ */
