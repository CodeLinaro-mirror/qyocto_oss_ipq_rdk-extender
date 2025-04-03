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
#include <sys/un.h>
#include "queue.h"

#define DEFAULT_DHCP_LEASE_RETRY_COUNT 3
#define DEFAULT_PRIMARY_VLAN 10
#define DEFAULT_WIFI_BSTA_ASSOC_RETRY_COUNT 3
#define DEFAULT_PRIMARY_BRIDGE "brlan0"
#define DEFAULT_PRIMARY_BRIDGE_MAC_INTF "eth1"
#define DEFAULT_NUM_RADIOS 3
#define DEFAULT_STATE_MACHINE_TIMEOUT 5
#define DEFAULT_PING_ETH_TIMEOUT 1
#define DEFAULT_PING_ETH_RETRY_COUNT 3
#define DEFAULT_PING_WIFI_TIMEOUT 1
#define DEFAULT_PING_WIFI_RETRY_COUNT 3

#define MAX_CMD_BUFFER 256
#define MAX_RES_BUFFER 512
#define GATEWAY_IP_GET_TIMEOUT 3

#define MAP_EXT_STATUS_LIST \
    MAP_EXT_STATUS(STATE_INITIALIZE) \
    MAP_EXT_STATUS(STATE_WAIT_FOR_DHCP_LEASE) \
    MAP_EXT_STATUS(STATE_PING_ETH_BH_START) \
    MAP_EXT_STATUS(STATE_PING_ETH_BH_SUCCESS) \
    MAP_EXT_STATUS(STATE_PING_ETH_BH_FAILED) \
    MAP_EXT_STATUS(STATE_WAIT_FOR_WIFI_BSTA_DHCP_LEASE) \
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

#define WPA_EVENT_ASSOC_REJECT "CTRL-EVENT-ASSOC-REJECT "
#define WPA_EVENT_AUTH_REJECT "CTRL-EVENT-AUTH-REJECT "
#define WPA_EVENT_TERMINATING "CTRL-EVENT-TERMINATING "
#define WPA_EVENT_CONNECTED "CTRL-EVENT-CONNECTED - Connection to %s completed [id=%d id_str=]"
#define WPA_EVENT_DISCONNECTED "CTRL-EVENT-DISCONNECTED bssid=%s reason=%d locally_generated=1"
#define WPA_EVENT_NETWORK_REMOVED "CTRL-EVENT-NETWORK-REMOVED"
#define WPA_EVENT_NETWORK_NOT_FOUND "CTRL-EVENT-NETWORK-NOT-FOUND"
#define WPA_EVENT_BSS_REMOVED "CTRL-EVENT-BSS-REMOVED %d %s"
#define WPA_EVENT_BSS_ADDED "CTRL-EVENT-BSS-ADDED "
#define WPA_ASSOCIATING "Trying to associate with %s (SSID='%s' freq=%d  MHz)"
#define EAPOL_RECIEVED "EAPOL-RX %s 99"
#define ASSOC_REQ_RECIEVED "Associated with %s"
//#define "CTRL-EVENT-SUBNET-STATUS-UPDATE"
#define WPA_COMPLETED "WPA: Key negotiation completed with %s [PTK=CCMP GTK=CCMP]"

/* DPP events */
#define EXT_BSTA_DPP_EVENT_AUTH_SUCCESS "DPP-AUTH-SUCCESS "
#define EXT_BSTA_DPP_EVENT_AUTH_INIT_FAILED "DPP-AUTH-INIT-FAILED "
#define EXT_BSTA_DPP_EVENT_NOT_COMPATIBLE "DPP-NOT-COMPATIBLE "
#define EXT_BSTA_DPP_EVENT_RESPONSE_PENDING "DPP-RESPONSE-PENDING "
#define EXT_BSTA_DPP_EVENT_SCAN_PEER_QR_CODE "DPP-SCAN-PEER-QR-CODE "
#define EXT_BSTA_DPP_EVENT_AUTH_DIRECTION "DPP-AUTH-DIRECTION "
#define EXT_BSTA_DPP_EVENT_CONF_RECEIVED "DPP-CONF-RECEIVED "
#define EXT_BSTA_DPP_EVENT_CONF_SENT "DPP-CONF-SENT "
#define EXT_BSTA_DPP_EVENT_CONF_FAILED "DPP-CONF-FAILED "
#define EXT_BSTA_DPP_EVENT_CONN_STATUS_RESULT "DPP-CONN-STATUS-RESULT "
#define EXT_BSTA_DPP_EVENT_CONFOBJ_AKM "DPP-CONFOBJ-AKM "
#define EXT_BSTA_DPP_EVENT_CONFOBJ_SSID "DPP-CONFOBJ-SSID "
#define EXT_BSTA_DPP_EVENT_CONFOBJ_SSID_CHARSET "DPP-CONFOBJ-SSID-CHARSET "
#define EXT_BSTA_DPP_EVENT_CONFOBJ_PASS "DPP-CONFOBJ-PASS "
#define EXT_BSTA_DPP_EVENT_CONFOBJ_PSK "DPP-CONFOBJ-PSK "
#define EXT_BSTA_DPP_EVENT_CONNECTOR "DPP-CONNECTOR "
#define EXT_BSTA_DPP_EVENT_C_SIGN_KEY "DPP-C-SIGN-KEY "
#define EXT_BSTA_DPP_EVENT_PP_KEY "DPP-PP-KEY "
#define EXT_BSTA_DPP_EVENT_NET_ACCESS_KEY "DPP-NET-ACCESS-KEY "
#define EXT_BSTA_DPP_EVENT_SERVER_NAME "DPP-SERVER-NAME "
#define EXT_BSTA_DPP_EVENT_CERTBAG "DPP-CERTBAG "
#define EXT_BSTA_DPP_EVENT_CACERT "DPP-CACERT "
#define EXT_BSTA_DPP_EVENT_MISSING_CONNECTOR "DPP-MISSING-CONNECTOR "
#define EXT_BSTA_DPP_EVENT_NETWORK_ID "DPP-NETWORK-ID "
#define EXT_BSTA_DPP_EVENT_CONFIGURATOR_ID "DPP-CONFIGURATOR-ID "
#define EXT_BSTA_DPP_EVENT_RX "DPP-RX "
#define EXT_BSTA_DPP_EVENT_TX "DPP-TX "
#define EXT_BSTA_DPP_EVENT_TX_STATUS "DPP-TX-STATUS "
#define EXT_BSTA_DPP_EVENT_FAIL "DPP-FAIL "
#define EXT_BSTA_DPP_EVENT_PKEX_T_LIMIT "DPP-PKEX-T-LIMIT "
#define EXT_BSTA_DPP_EVENT_INTRO "DPP-INTRO "
#define EXT_BSTA_DPP_EVENT_CONF_REQ_RX "DPP-CONF-REQ-RX "
#define EXT_BSTA_DPP_EVENT_CHIRP_STOPPED "DPP-CHIRP-STOPPED "
#define EXT_BSTA_DPP_EVENT_MUD_URL "DPP-MUD-URL "
#define EXT_BSTA_DPP_EVENT_BAND_SUPPORT "DPP-BAND-SUPPORT "
#define EXT_BSTA_DPP_EVENT_CSR "DPP-CSR "
#define EXT_BSTA_DPP_EVENT_CHIRP_RX "DPP-CHIRP-RX "
#define EXT_BSTA_DPP_EVENT_CONF_NEEDED "DPP-CONF-NEEDED "
#define EXT_BSTA_DPP_EVENT_PB_STATUS "DPP-PB-STATUS "
#define EXT_BSTA_DPP_EVENT_PB_RESULT "DPP-PB-RESULT "
#define EXT_BSTA_DPP_EVENT_RELAY_NEEDS_CONTROLLER "DPP-RELAY-NEEDS-CONTROLLER "
#define EXT_BSTA_DPP_EVENT_DISC_CONF "DPP-DISC-CONF "
#define EXT_BSTA_DPP_EVENT_GAS_QUERY_START "GAS-QUERY-START "
#define EXT_BSTA_DPP_EVENT_GAS_QUERY_DONE "GAS-QUERY-DONE "

typedef enum {
    WPA_EVENT_ASSOC_REJECT_e,
    WPA_EVENT_AUTH_REJECT_e,
    WPA_EVENT_TERMINATING_e,
    WPA_ASSOCIATING_e,
    EAPOL_RECIEVED_e,
    ASSOC_REQ_RECIEVED_e,
    WPA_COMPLETED_e,
    WPA_EVENT_CONNECTED_e,
    WPA_EVENT_DISCONNECTED_e,
    WPA_EVENT_NETWORK_REMOVED_e,
    WPA_EVENT_BSS_REMOVED_e,
    WPA_EVENT_NETWORK_NOT_FOUND_e,
    EXT_BSTA_DPP_EVENT_AUTH_SUCCESS_e,
    EXT_BSTA_DPP_EVENT_AUTH_INIT_FAILED_e,
    EXT_BSTA_DPP_EVENT_NOT_COMPATIBLE_e,
    EXT_BSTA_DPP_EVENT_RESPONSE_PENDING_e,
    EXT_BSTA_DPP_EVENT_SCAN_PEER_QR_CODE_e,
    EXT_BSTA_DPP_EVENT_AUTH_DIRECTION_e,
    EXT_BSTA_DPP_EVENT_CONF_RECEIVED_e,
    EXT_BSTA_DPP_EVENT_CONF_SENT_e,
    EXT_BSTA_DPP_EVENT_CONF_FAILED_e,
    EXT_BSTA_DPP_EVENT_CONN_STATUS_RESULT_e,
    EXT_BSTA_DPP_EVENT_CONFOBJ_AKM_e,
    EXT_BSTA_DPP_EVENT_CONFOBJ_SSID_e,
    EXT_BSTA_DPP_EVENT_CONFOBJ_SSID_CHARSET_e,
    EXT_BSTA_DPP_EVENT_CONFOBJ_PASS_e,
    EXT_BSTA_DPP_EVENT_CONFOBJ_PSK_e,
    EXT_BSTA_DPP_EVENT_CONNECTOR_e,
    EXT_BSTA_DPP_EVENT_C_SIGN_KEY_e,
    EXT_BSTA_DPP_EVENT_PP_KEY_e,
    EXT_BSTA_DPP_EVENT_NET_ACCESS_KEY_e,
    EXT_BSTA_DPP_EVENT_SERVER_NAME_e,
    EXT_BSTA_DPP_EVENT_CERTBAG_e,
    EXT_BSTA_DPP_EVENT_CACERT_e,
    EXT_BSTA_DPP_EVENT_MISSING_CONNECTOR_e,
    EXT_BSTA_DPP_EVENT_NETWORK_ID_e,
    EXT_BSTA_DPP_EVENT_CONFIGURATOR_ID_e,
    EXT_BSTA_DPP_EVENT_RX_e,
    EXT_BSTA_DPP_EVENT_TX_e,
    EXT_BSTA_DPP_EVENT_TX_STATUS_e,
    EXT_BSTA_DPP_EVENT_FAIL_e,
    EXT_BSTA_DPP_EVENT_PKEX_T_LIMIT_e,
    EXT_BSTA_DPP_EVENT_INTRO_e,
    EXT_BSTA_DPP_EVENT_CONF_REQ_RX_e,
    EXT_BSTA_DPP_EVENT_CHIRP_STOPPED_e,
    EXT_BSTA_DPP_EVENT_MUD_URL_e,
    EXT_BSTA_DPP_EVENT_BAND_SUPPORT_e,
    EXT_BSTA_DPP_EVENT_CSR_e,
    EXT_BSTA_DPP_EVENT_CHIRP_RX_e,
    EXT_BSTA_DPP_EVENT_CONF_NEEDED_e,
    EXT_BSTA_DPP_EVENT_PB_STATUS_e,
    EXT_BSTA_DPP_EVENT_PB_RESULT_e,
    EXT_BSTA_DPP_EVENT_RELAY_NEEDS_CONTROLLER_e,
    EXT_BSTA_DPP_EVENT_DISC_CONF_e,
    EXT_BSTA_DPP_EVENT_GAS_QUERY_START_e,
    EXT_BSTA_DPP_EVENT_GAS_QUERY_DONE_e,
} BstaEventType_e;

typedef struct MAPExt_BstaEvents {
    BstaEventType_e event_type;
    char *event;
} MAPExt_BstaEvent_t;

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

typedef struct MultiAPExtenderBackhaulDPPConfig {
    bool DPPEnable;
    bool DPPChirpEnable;
    char DPPBootStrappingPvtKey[256];
    char DPPBootStrappingURI[256];
} MAPExt_BackhaulStaDPP_Config_t;

typedef struct MultiApExtenderBStaWpaCtrl {
    char bStaIface[64];
    struct sockaddr_un addr;
    struct sockaddr_un dest;
    bool state;
    int WpaCtrlFd;
    fd_set rfds;
    uint8_t eapol;
    uint8_t BHSrcAPMac[17];
    uint32_t BSSNID;
    uint32_t DisassocReason;
    pthread_cond_t wpa_ctrl_cond;
    pthread_mutex_t wpa_ctrl_mutex;
    MAPExt_BackhaulStaDPP_Config_t DPPConfig;
} MAPExt_BackhaulStaData_t;

typedef struct MultiAPExtenderProfile {
    MAPExt_FronthaulBSS_t FHInfo;
    MAPExt_BackhaulBSS_t BHInfo;
    int primaryVlan;
} MAPExt_Profile_t;

typedef struct {
    double eth_timeout;
    int eth_retry_limit;
    double wifi_timeout;
    int wifi_retry_limit;
} MAPExt_ping_configs_t;

typedef struct MultiAPExtenderConfigs {
    int stateMachineTimeout;
    uint8_t DHCPLeaseRetryCount;
    uint8_t wifiBStaAssocRetryCount;
    uint32_t primaryVLAN;
    char PrimaryBridge[IFNAMSIZ];
    char PrimaryBridgeMacIntf[IFNAMSIZ];
    int NumRadios;
    MAPExt_ping_configs_t pingConfig;
} MAPExt_Service_Configs_t;

typedef struct MultiApExtenderRouteNetlink {
    struct nl_sock *sock;
} MAPExt_Rtnl_t;

typedef struct MultiApExtenderBHLinkInfo {
    char BHActiveLink[IFNAMSIZ];
    bool GWReachable;
    MAPExt_BackhaulStaData_t BstaLink;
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
    int nl_sock_fd;
    struct sockaddr_nl nl_sock_addr;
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
int MAPExt_PushDPPConfig(MAPExt_BackhaulStaDPP_Config_t *NewDPPConfig);
bool pingll2 (char *srcIP, char *dstIP, char *iface, int vlan, double timeout, int retry);
int restart_udhcpc(char* bridge);

#endif /* _EXTENDER_SERVICES_H_ */

