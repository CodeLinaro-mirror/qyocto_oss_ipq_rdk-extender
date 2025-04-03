/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "extender_services.h"
#include "map_logger.h"
#include "nl80211_utils.h"
#include "mesh_ext_platform.h"
#include "mapext_utils.h"
#include "queue.h"

#include <cjson/cJSON.h>
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

MAPExt_Device_t MAPExt_Dev;

MAPExt_BstaEvent_t BstaDPPEventList[] = {
    {EXT_BSTA_DPP_EVENT_AUTH_SUCCESS_e,EXT_BSTA_DPP_EVENT_AUTH_SUCCESS},
    {EXT_BSTA_DPP_EVENT_AUTH_INIT_FAILED_e,EXT_BSTA_DPP_EVENT_AUTH_INIT_FAILED},
    {EXT_BSTA_DPP_EVENT_NOT_COMPATIBLE_e,EXT_BSTA_DPP_EVENT_NOT_COMPATIBLE},
    {EXT_BSTA_DPP_EVENT_RESPONSE_PENDING_e,EXT_BSTA_DPP_EVENT_RESPONSE_PENDING},
    {EXT_BSTA_DPP_EVENT_SCAN_PEER_QR_CODE_e,EXT_BSTA_DPP_EVENT_SCAN_PEER_QR_CODE},
    {EXT_BSTA_DPP_EVENT_AUTH_DIRECTION_e,EXT_BSTA_DPP_EVENT_AUTH_DIRECTION},
    {EXT_BSTA_DPP_EVENT_CONF_RECEIVED_e,EXT_BSTA_DPP_EVENT_CONF_RECEIVED},
    {EXT_BSTA_DPP_EVENT_CONF_SENT_e,EXT_BSTA_DPP_EVENT_CONF_SENT},
    {EXT_BSTA_DPP_EVENT_CONF_FAILED_e,EXT_BSTA_DPP_EVENT_CONF_FAILED},
    {EXT_BSTA_DPP_EVENT_CONN_STATUS_RESULT_e,EXT_BSTA_DPP_EVENT_CONN_STATUS_RESULT},
    {EXT_BSTA_DPP_EVENT_CONFOBJ_AKM_e,EXT_BSTA_DPP_EVENT_CONFOBJ_AKM},
    {EXT_BSTA_DPP_EVENT_CONFOBJ_SSID_e,EXT_BSTA_DPP_EVENT_CONFOBJ_SSID},
    {EXT_BSTA_DPP_EVENT_CONFOBJ_SSID_CHARSET_e,EXT_BSTA_DPP_EVENT_CONFOBJ_SSID},
    {EXT_BSTA_DPP_EVENT_CONFOBJ_PASS_e,EXT_BSTA_DPP_EVENT_CONFOBJ_PASS},
    {EXT_BSTA_DPP_EVENT_CONFOBJ_PSK_e,EXT_BSTA_DPP_EVENT_CONFOBJ_PSK},
    {EXT_BSTA_DPP_EVENT_CONNECTOR_e,EXT_BSTA_DPP_EVENT_CONNECTOR},
    {EXT_BSTA_DPP_EVENT_C_SIGN_KEY_e,EXT_BSTA_DPP_EVENT_C_SIGN_KEY},
    {EXT_BSTA_DPP_EVENT_PP_KEY_e,EXT_BSTA_DPP_EVENT_PP_KEY},
    {EXT_BSTA_DPP_EVENT_NET_ACCESS_KEY_e,EXT_BSTA_DPP_EVENT_NET_ACCESS_KEY},
    {EXT_BSTA_DPP_EVENT_SERVER_NAME_e,EXT_BSTA_DPP_EVENT_SERVER_NAME},
    {EXT_BSTA_DPP_EVENT_CERTBAG_e,EXT_BSTA_DPP_EVENT_CERTBAG},
    {EXT_BSTA_DPP_EVENT_CACERT_e,EXT_BSTA_DPP_EVENT_CACERT},
    {EXT_BSTA_DPP_EVENT_MISSING_CONNECTOR_e,EXT_BSTA_DPP_EVENT_MISSING_CONNECTOR},
    {EXT_BSTA_DPP_EVENT_NETWORK_ID_e,EXT_BSTA_DPP_EVENT_NETWORK_ID},
    {EXT_BSTA_DPP_EVENT_CONFIGURATOR_ID_e,EXT_BSTA_DPP_EVENT_CONFIGURATOR_ID},
    {EXT_BSTA_DPP_EVENT_RX_e,EXT_BSTA_DPP_EVENT_RX},
    {EXT_BSTA_DPP_EVENT_TX_e,EXT_BSTA_DPP_EVENT_TX},
    {EXT_BSTA_DPP_EVENT_TX_STATUS_e,EXT_BSTA_DPP_EVENT_TX_STATUS},
    {EXT_BSTA_DPP_EVENT_FAIL_e,EXT_BSTA_DPP_EVENT_FAIL},
    {EXT_BSTA_DPP_EVENT_PKEX_T_LIMIT_e,EXT_BSTA_DPP_EVENT_PKEX_T_LIMIT},
    {EXT_BSTA_DPP_EVENT_INTRO_e,EXT_BSTA_DPP_EVENT_INTRO},
    {EXT_BSTA_DPP_EVENT_CONF_REQ_RX_e,EXT_BSTA_DPP_EVENT_CONF_REQ_RX},
    {EXT_BSTA_DPP_EVENT_CHIRP_STOPPED_e,EXT_BSTA_DPP_EVENT_CHIRP_STOPPED},
    {EXT_BSTA_DPP_EVENT_MUD_URL_e,EXT_BSTA_DPP_EVENT_MUD_URL},
    {EXT_BSTA_DPP_EVENT_BAND_SUPPORT_e,EXT_BSTA_DPP_EVENT_BAND_SUPPORT},
    {EXT_BSTA_DPP_EVENT_CSR_e,EXT_BSTA_DPP_EVENT_CSR},
    {EXT_BSTA_DPP_EVENT_CHIRP_RX_e,EXT_BSTA_DPP_EVENT_CHIRP_RX},
    {EXT_BSTA_DPP_EVENT_CONF_NEEDED_e,EXT_BSTA_DPP_EVENT_CONF_NEEDED},
    {EXT_BSTA_DPP_EVENT_PB_STATUS_e,EXT_BSTA_DPP_EVENT_PB_STATUS},
    {EXT_BSTA_DPP_EVENT_PB_RESULT_e,EXT_BSTA_DPP_EVENT_PB_RESULT},
    {EXT_BSTA_DPP_EVENT_RELAY_NEEDS_CONTROLLER_e,EXT_BSTA_DPP_EVENT_RELAY_NEEDS_CONTROLLER},
    {EXT_BSTA_DPP_EVENT_DISC_CONF_e,EXT_BSTA_DPP_EVENT_DISC_CONF},
    {EXT_BSTA_DPP_EVENT_GAS_QUERY_START_e,EXT_BSTA_DPP_EVENT_GAS_QUERY_START},
    {EXT_BSTA_DPP_EVENT_GAS_QUERY_DONE_e,EXT_BSTA_DPP_EVENT_GAS_QUERY_DONE},
    {WPA_ASSOCIATING_e,WPA_ASSOCIATING},
    {ASSOC_REQ_RECIEVED_e,ASSOC_REQ_RECIEVED},
    {WPA_COMPLETED_e,WPA_COMPLETED},
};

MAPExt_BstaEvent_t BstaEAPOLEventList[] = {
    {EAPOL_RECIEVED_e,EAPOL_RECIEVED},
};

MAPExt_BstaEvent_t BstaCtrlEventList[] = {
    {WPA_EVENT_CONNECTED_e,WPA_EVENT_CONNECTED},
    {WPA_EVENT_DISCONNECTED_e,WPA_EVENT_DISCONNECTED},
    {WPA_EVENT_NETWORK_REMOVED_e,WPA_EVENT_NETWORK_REMOVED},
    {WPA_EVENT_NETWORK_NOT_FOUND_e,WPA_EVENT_NETWORK_NOT_FOUND},
    {WPA_EVENT_BSS_REMOVED_e,WPA_EVENT_BSS_REMOVED},
    {WPA_EVENT_ASSOC_REJECT_e,WPA_EVENT_ASSOC_REJECT},
    {WPA_EVENT_AUTH_REJECT_e,WPA_EVENT_AUTH_REJECT},
    {WPA_EVENT_TERMINATING_e,WPA_EVENT_TERMINATING},
};

const char* mapExtStateToString(eMAPExt_State status)
{
    switch (status) {
        #define MAP_EXT_STATUS(name) case name: return #name;
        MAP_EXT_STATUS_LIST
        #undef MAP_EXT_STATUS
        default: return "UNKNOWN_STATE";
    }
}

const char* mapExtEventToString(eMAPExt_Event eventType)
{
    switch (eventType) {
        #define MAP_EXT_EVENT_TYPE(name) case name: return #name;
        MAP_EXT_EVENT_TYPE_LIST
        #undef MAP_EXT_EVENT_TYPE
        default: return "UNKNOWN_EVENT";
    }
}

int dpp_chirp_enable(int enable, char *iface)
{
	char cmd[512] = {0};
	if (enable) {
		snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s dpp_chirp own=1", iface);
		system(cmd);
		EXTSVC_LOGI("chirp again.. ");
	} else if (enable == 0) {
		snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s dpp_stop_listen", iface);
		system(cmd);
		EXTSVC_LOGI("disable chirp ");
	}

	return 0;
}

static int MAPExt_config_init(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_Service_Configs_t *pConf = &pMapExtDev->Conf;
    FILE *config_fp = NULL;
    int len;
    char *json_buf = NULL;
    cJSON* root;

    config_fp = fopen(MAPEXT_CONFIG_FILE, "r");
    if (!config_fp) {
        EXTSVC_LOGW("Unable to open config file: %s", MAPEXT_CONFIG_FILE);
        goto set_default_map_ext_config;
    }

    // Get the file size
    fseek(config_fp, 0, SEEK_END);
    long fileSize = ftell(config_fp);
    fseek(config_fp, 0, SEEK_SET);

    json_buf = (char *)malloc(fileSize + 1);
    if (json_buf == NULL) {
        EXTSVC_LOGE("Memory allocation failed for JSON buffer.");
        fclose(config_fp);
        goto set_default_map_ext_config;
    }

    len = fread(json_buf, 1, fileSize, config_fp);
    json_buf[fileSize] = '\0';
    fclose(config_fp);

    EXTSVC_LOGD("%d bytes read from %s", len, MAPEXT_CONFIG_FILE);
    // Parse the JSON data
    root = cJSON_Parse(json_buf);

    if (!root){
        EXTSVC_LOGE("Failed to parse JSON data from %s", MAPEXT_CONFIG_FILE);
        free(json_buf);
        goto set_default_map_ext_config;
    }

    cJSON *configs = cJSON_GetObjectItem(root, "MAP_Ext_Configs");
    if (configs == NULL || !cJSON_IsObject(configs)){
        EXTSVC_LOGE("Invalid JSON format in %s", MAPEXT_CONFIG_FILE);
        cJSON_Delete(root);
        free(json_buf);
        goto set_default_map_ext_config;
    }

    cJSON *stateMachineTimeout = cJSON_GetObjectItem(configs, "stateMachineTimeout");
    if (stateMachineTimeout && cJSON_IsNumber(stateMachineTimeout)) {
        EXTSVC_LOGI("State Machine Timeout is set to: %d seconds.", stateMachineTimeout->valueint);
        pConf->stateMachineTimeout = stateMachineTimeout->valueint;
    } else {
        EXTSVC_LOGW("Setting Default value for State Machine Timeout: %d", DEFAULT_STATE_MACHINE_TIMEOUT);
        pConf->stateMachineTimeout = DEFAULT_STATE_MACHINE_TIMEOUT;
    }

    cJSON *dhcpLeaseRetryCnt = cJSON_GetObjectItem(configs, "DHCPLeaseRetryCount");
    if (dhcpLeaseRetryCnt && cJSON_IsNumber(dhcpLeaseRetryCnt)) {
        EXTSVC_LOGI("DHCPLeaseRetryCount is set to: %d seconds.", dhcpLeaseRetryCnt->valueint);
        pConf->DHCPLeaseRetryCount = dhcpLeaseRetryCnt->valueint;
    } else {
        EXTSVC_LOGW("Setting Default value for DHCPLeaseRetryCount: %d", DEFAULT_DHCP_LEASE_RETRY_COUNT);
        pConf->DHCPLeaseRetryCount = DEFAULT_DHCP_LEASE_RETRY_COUNT;
    }

    cJSON *wifiBStaAssocRetryCount = cJSON_GetObjectItem(configs, "wifiBStaAssocRetryCount");
    if (wifiBStaAssocRetryCount && cJSON_IsNumber(wifiBStaAssocRetryCount)) {
        EXTSVC_LOGI("wifiBStaAssocRetryCount is set to: %d times.", wifiBStaAssocRetryCount->valueint);
        pConf->wifiBStaAssocRetryCount = wifiBStaAssocRetryCount->valueint;
    } else {
        EXTSVC_LOGW("Setting Default value for wifiBStaAssocRetryCount: %d", DEFAULT_WIFI_BSTA_ASSOC_RETRY_COUNT);
        pConf->wifiBStaAssocRetryCount = DEFAULT_WIFI_BSTA_ASSOC_RETRY_COUNT;
    }

    cJSON *primaryBridge = cJSON_GetObjectItem(configs, "PrimaryBridge");
    if (primaryBridge && cJSON_IsString(primaryBridge)) {
        EXTSVC_LOGI("PrimaryBridge is set to: %s", primaryBridge->valuestring);
        strlcpy(pConf->PrimaryBridge, primaryBridge->valuestring, sizeof(pConf->PrimaryBridge));
    } else {
        EXTSVC_LOGW("Setting Default value for PrimaryBridge: %s", DEFAULT_PRIMARY_BRIDGE);
        strlcpy(pConf->PrimaryBridge, DEFAULT_PRIMARY_BRIDGE, sizeof(pConf->PrimaryBridge));
    }

    cJSON *primaryBridgeMac = cJSON_GetObjectItem(configs, "PrimaryBridgeMac");
    if (primaryBridgeMac && cJSON_IsString(primaryBridgeMac)) {
        EXTSVC_LOGI("PrimaryBridgeMac is set to: %s", primaryBridgeMac->valuestring);
        strlcpy(pConf->PrimaryBridgeMacIntf, primaryBridgeMac->valuestring, sizeof(pConf->PrimaryBridgeMacIntf));
    } else {
        EXTSVC_LOGW("Setting Default value for PrimaryBridgeMacIntf: %s", DEFAULT_PRIMARY_BRIDGE_MAC_INTF);
        strlcpy(pConf->PrimaryBridgeMacIntf, DEFAULT_PRIMARY_BRIDGE_MAC_INTF, sizeof(pConf->PrimaryBridgeMacIntf));
    }

    cJSON *primaryVLAN = cJSON_GetObjectItem(configs, "PrimaryVLAN");
    if (primaryVLAN && cJSON_IsNumber(primaryVLAN)) {
        EXTSVC_LOGI("primaryVLAN is set to: %d ", primaryVLAN->valueint);
        pConf->primaryVLAN = primaryVLAN->valueint;
    } else {
        EXTSVC_LOGW("Setting Default value for primaryVLAN: %d", DEFAULT_PRIMARY_VLAN);
        pConf->primaryVLAN = DEFAULT_PRIMARY_VLAN;
    }

    cJSON *numRadios = cJSON_GetObjectItem(configs, "NumRadios");
    if (numRadios && cJSON_IsNumber(numRadios)) {
        EXTSVC_LOGI("NumRadios is set to: %d", numRadios->valueint);
        pConf->NumRadios = numRadios->valueint;
    } else {
        EXTSVC_LOGW("Setting Default value for NumRadios: %d", DEFAULT_NUM_RADIOS);
        pConf->NumRadios = DEFAULT_NUM_RADIOS;
    }

    cJSON *ping_config = cJSON_GetObjectItem(configs, "ping_config");
    if (ping_config && cJSON_IsObject(ping_config)) {
        cJSON *eth_timeout = cJSON_GetObjectItem(ping_config, "eth_timeout");
        if (eth_timeout && cJSON_IsNumber(eth_timeout)) {
            EXTSVC_LOGI("ping_config.eth_timeout is set to: %d seconds.", eth_timeout->valueint);
            pConf->pingConfig.eth_timeout = eth_timeout->valueint;
        } else {
            EXTSVC_LOGW("Setting Default value for ping_config.eth_timeout: %d", DEFAULT_PING_ETH_TIMEOUT);
            pConf->pingConfig.eth_timeout = DEFAULT_PING_ETH_TIMEOUT;
        }

        cJSON *eth_retry_limit = cJSON_GetObjectItem(ping_config, "eth_retry_count");
        if (eth_retry_limit && cJSON_IsNumber(eth_retry_limit)) {
            EXTSVC_LOGI("ping_config.eth_retry_limit is set to: %d times.", eth_retry_limit->valueint);
            pConf->pingConfig.eth_retry_limit = eth_retry_limit->valueint;
        } else {
            EXTSVC_LOGW("Setting Default value for ping_config.eth_retry_limit: %d", DEFAULT_PING_ETH_RETRY_COUNT);
            pConf->pingConfig.eth_retry_limit = DEFAULT_PING_ETH_RETRY_COUNT;
        }

        cJSON *wifi_timeout = cJSON_GetObjectItem(ping_config, "wifi_timeout");
        if (wifi_timeout && cJSON_IsNumber(wifi_timeout)) {
            EXTSVC_LOGI("ping_config.wifi_timeout is set to: %d seconds.", wifi_timeout->valueint);
            pConf->pingConfig.wifi_timeout = wifi_timeout->valueint;
        } else {
            EXTSVC_LOGW("Setting Default value for ping_config.wifi_timeout: %d", DEFAULT_PING_WIFI_TIMEOUT);
            pConf->pingConfig.wifi_timeout = DEFAULT_PING_WIFI_TIMEOUT;
        }

        cJSON *wifi_retry_limit = cJSON_GetObjectItem(ping_config, "wifi_retry_count");
        if (wifi_retry_limit && cJSON_IsNumber(wifi_retry_limit)) {
            EXTSVC_LOGI("ping_config.wifi_retry_limit is set to: %d times.", wifi_retry_limit->valueint);
            pConf->pingConfig.wifi_retry_limit = wifi_retry_limit->valueint;
        } else {
            EXTSVC_LOGW("Setting Default value for ping_config.wifi_retry_limit: %d", DEFAULT_PING_WIFI_RETRY_COUNT);
            pConf->pingConfig.wifi_retry_limit = DEFAULT_PING_WIFI_RETRY_COUNT;
        }

    } else {
        EXTSVC_LOGW("Setting Default value for ping_config");
        pConf->pingConfig.eth_timeout = DEFAULT_PING_ETH_TIMEOUT;
        pConf->pingConfig.eth_retry_limit = DEFAULT_PING_ETH_RETRY_COUNT;
        pConf->pingConfig.wifi_timeout = DEFAULT_PING_WIFI_TIMEOUT;
        pConf->pingConfig.wifi_retry_limit = DEFAULT_PING_WIFI_RETRY_COUNT;
    }

    free(json_buf);
    cJSON_Delete(root);
    return 0;

set_default_map_ext_config:
    EXTSVC_LOGI("Using default values for MAP Extender configuration parameters.");
    pConf->stateMachineTimeout = DEFAULT_STATE_MACHINE_TIMEOUT;
    pConf->DHCPLeaseRetryCount = DEFAULT_DHCP_LEASE_RETRY_COUNT;
    pConf->wifiBStaAssocRetryCount = DEFAULT_WIFI_BSTA_ASSOC_RETRY_COUNT;
    strlcpy(pConf->PrimaryBridge, DEFAULT_PRIMARY_BRIDGE, sizeof(pConf->PrimaryBridge));
    strlcpy(pConf->PrimaryBridgeMacIntf, DEFAULT_PRIMARY_BRIDGE_MAC_INTF, sizeof(pConf->PrimaryBridgeMacIntf));
    pConf->primaryVLAN = DEFAULT_PRIMARY_VLAN;
    pConf->NumRadios = DEFAULT_NUM_RADIOS;
    pConf->pingConfig.eth_timeout = DEFAULT_PING_ETH_TIMEOUT;
    pConf->pingConfig.eth_retry_limit = DEFAULT_PING_ETH_RETRY_COUNT;
    pConf->pingConfig.wifi_timeout = DEFAULT_PING_WIFI_TIMEOUT;
    pConf->pingConfig.wifi_retry_limit = DEFAULT_PING_WIFI_RETRY_COUNT;

    return 0;
}

int MAPExt_getInterfaceList(MAPExt_Device_t* pMapExtDev)
{
    EXTSVC_LOGI("Getting Ethernet Interface list");
    map_nl80211_get_eth_link_info(pMapExtDev);
    return 0;
}

static int MAPExt_network_init(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_Interface_t *pEthIntf = pMapExtDev->ethIntfList;
    MAPExt_Service_Configs_t *pConf = &pMapExtDev->Conf;
    char cmd[MAX_CMD_BUFFER] = {0};

    if (check_bridge_exists(pConf->PrimaryBridge) == true) {
        EXTSVC_LOGI("Primary Bridge %s exists", pConf->PrimaryBridge);
    } else {
        EXTSVC_LOGW("Primary Bridge %s does not exist", pConf->PrimaryBridge);
        if (create_bridge(pConf->PrimaryBridge) != 0) {
            EXTSVC_LOGE("Error Creating Primary Bridge %s", pConf->PrimaryBridge);
            return -1;
        } else {
            EXTSVC_LOGI("Successfully created Primary Bridge %s", pConf->PrimaryBridge);
        }
    }

    if (set_interface_up(pConf->PrimaryBridge) != 0) {
        EXTSVC_LOGW("Error setting %s to UP", pConf->PrimaryBridge);
    }

    // Add Ethernet interfaces to primary bridge
    snprintf(cmd, sizeof(cmd), "ifconfig %s hw ether `cat /sys/class/net/%s/address`", pConf->PrimaryBridge, pConf->PrimaryBridgeMacIntf);
    system(cmd);

    while (pEthIntf != NULL) {
        if (set_interface_up(pEthIntf->ifname) != 0) {
            EXTSVC_LOGW("Error setting %s to UP", pEthIntf->ifname);
        } else {
            EXTSVC_LOGD("%s is set to UP", pEthIntf->ifname);
        }

        if (add_interface_to_bridge(pConf->PrimaryBridge, pEthIntf->ifname) != 0) {
            EXTSVC_LOGE("Error adding %s to %s", pEthIntf->ifname, pConf->PrimaryBridge);
        } else {
            EXTSVC_LOGD("%s added to %s", pEthIntf->ifname, pConf->PrimaryBridge);
        }
        pEthIntf = pEthIntf->next;
    }

    if (restart_udhcpc(pConf->PrimaryBridge) != 0) {
        EXTSVC_LOGE("Error restarting udhcpc service on bridge %s", pConf->PrimaryBridge);
    }


    return 0;
}

int MAPExt_mesh_sock_init()
{
    return 0;
}

int MAPExt_set_initial_state(MAPExt_Device_t* pMapExtDev)
{
    pMapExtDev->Data.state = STATE_INITIALIZE;
    return 0;
}

void handle_initialize_start(MAPExt_Device_t* pMapExtDev ,MAPExt_Event_t* event)
{
    int ip_ret;
    MAPExt_Service_Configs_t *pConf = &pMapExtDev->Conf;
    // Check if the primary bridge has IP
    pMapExtDev->Data.state = STATE_WAIT_FOR_DHCP_LEASE;
    ip_ret = get_interface_ip4_address(pMapExtDev->Conf.PrimaryBridge, pMapExtDev->Data.primaryBridgeIp,
        sizeof(pMapExtDev->Data.primaryBridgeIp));

    if (ip_ret == 0) {
        EXTSVC_LOGI("IP %s found on bridge %s", pMapExtDev->Data.primaryBridgeIp, pMapExtDev->Conf.PrimaryBridge);
        if (get_default_gateway(pMapExtDev->Data.gatewayIp, sizeof(pMapExtDev->Data.gatewayIp), GATEWAY_IP_GET_TIMEOUT) == 0) {
            EXTSVC_LOGI("Gateway IP %s found", pMapExtDev->Data.gatewayIp);
            pMapExtDev->Data.state = STATE_PING_ETH_BH_START;
            pMapExtDev->Data.DHCP_lease_check_cnt = 0;
        } else {
            EXTSVC_LOGE("Could not find Gateway IP");

            if (restart_udhcpc(pConf->PrimaryBridge) != 0) {
                EXTSVC_LOGE("Error restarting udhcpc service on %s", (pConf->PrimaryBridge));
            }

            pMapExtDev->Data.DHCP_lease_check_cnt++;
        }
    } else {
        EXTSVC_LOGI("IP not found on interface %s", pMapExtDev->Conf.PrimaryBridge);
        pMapExtDev->Data.DHCP_lease_check_cnt++;
    }
    free(event);
    event = NULL;
}

void handle_eth_bh_start_ping_success(MAPExt_Device_t* pMapExtDev, MAPExt_Event_t* event)
{
   char cmd[MAX_CMD_BUFFER] = {0};

   EXTSVC_LOGI("ETH BH Start Ping Success %s <-> %s : %s", pMapExtDev->Data.primaryBridgeIp, pMapExtDev->Data.gatewayIp, event->u.ifname);
   pMapExtDev->Data.state = STATE_PING_ETH_BH_SUCCESS;
   pMapExtDev->Data.BHLinkInfo.GWReachable = true;
   free(event);
   EXTSVC_LOGI("switch script called");
   snprintf(cmd, sizeof(cmd), "syscfg set wireless.onboarding 0; sh -x /sbin/rdk_helper.sh switch_onboard > test_eth");
   system(cmd);
   EXTSVC_LOGI("switch script completed");
   system("echo restart_qca_ezmesh_agent > /var/run/mesh_pipe &");
   EXTSVC_LOGI("restart done");
   MAPExt_platform_PING_ETH_BH_SUCCESS(pMapExtDev);
}

static int getHwLinkId(int radio_idx)
{
    int ret = -1;
    FILE* fp;
    char buf[MAX_CMD_BUFFER];

    snprintf(buf, sizeof(buf),"/sys/class/net/wifi%d/hw_link_id", radio_idx);
    fp = fopen(buf,"r");
    if (fp==NULL) {
        EXTSVC_LOGE("Error opening file %s", buf);
        return -1;
    }
    fscanf(fp,"%d",&ret);
    fclose(fp);
    return ret;
}

int create_mld_bsta(MAPExt_Device_t* pMapExtDev, bool reconnect)
{
    char basemac[32] = {0};
    char random_mac_mld[32] = {0};
    char random_mac_link[32] = {0};
    char cmd[2048];
    char file_path[128] = {0};
    char buffer[MAX_CMD_BUFFER] = {0};
    char wpa_supplicant_conf[64];
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    int ret = -1;
    int link = -1;
    FILE* fp;
    char bsta_radios[128] = {0};
    char *bsta_radio;
    char *rest;

    ret = _syscmd("syscfg get extender.bsta_links", bsta_radios, sizeof(bsta_radios));
    if (ret != 0 || (strlen(bsta_radios) < strlen("wifiX"))) {
        EXTSVC_LOGE("Error getting bsta links. Using 5Ghz");
        strlcpy(bsta_radios, pMapExtDev->platformPriv.radio_5g_ifname, sizeof(bsta_radios));
    }
    bsta_radios[strcspn(bsta_radios, "\n")] ='\0';
    fp = fopen("/sys/class/net/wifi0/address", "r");
    fgets(basemac, sizeof(basemac), fp);
    if (strlen(basemac) == 0) {
        EXTSVC_LOGE("Error reading base MAC address");
        fclose(fp);
        return -1;
    }
    basemac[strcspn(basemac, "\n")] = '\0';
    fclose(fp);
    snprintf(cmd, sizeof(cmd), "wifi_api get_unique_mac %s | grep output | cut -d\" \" -f 3", basemac);
    ret = _syscmd(cmd, buffer, sizeof(buffer));
    if(ret != 0 || strlen(buffer) == 0) {
        EXTSVC_LOGE("Error generating random mac address");
        return -1;
    }
    strlcpy(random_mac_mld, buffer, sizeof(random_mac_mld));
    random_mac_mld[strcspn(random_mac_mld, "\n")] = '\0';

    snprintf(cmd, sizeof(cmd),
        "iw dev %s interface dellink link_id 1;"
        "iw dev %s interface dellink link_id 2;"
        "iw dev %s interface dellink link_id 0;"
        "iw dev %s del;"
        "wlanconfig %s create wlanphy mld-phy0 wlanmode sta;"
        "iw phy mld-phy0 interface add %s type managed mld_addr %s;"
        "ifconfig %s up;", BHLink->BHActiveLink, BHLink->BHActiveLink,
        BHLink->BHActiveLink, BHLink->BHActiveLink, BHLink->BHActiveLink, BHLink->BHActiveLink, random_mac_mld,
        BHLink->BHActiveLink);
    EXTSVC_LOGI("Executing %s",cmd);
    system(cmd);

    bsta_radio = strtok_r(bsta_radios, " ", &rest);
    while (bsta_radio != NULL) {
        sscanf(bsta_radio, "wifi%d", &link);
        link = getHwLinkId(link);
        EXTSVC_LOGI("Creating bSTA link on radio %s link %d", bsta_radio, link);
        snprintf(file_path, sizeof(file_path), "/sys/class/net/%s/address", bsta_radio);
        fp = fopen(file_path, "r");
        fgets(basemac, sizeof(basemac), fp);
        if (strlen(basemac) == 0) {
            EXTSVC_LOGE("Error reading base MAC address");
            fclose(fp);
            return -1;
        }
        fclose(fp);
        basemac[strcspn(basemac, "\n")] = '\0';
        memset(buffer, 0, sizeof(buffer));
        snprintf(cmd, sizeof(cmd), "wifi_api get_unique_mac %s | grep output | cut -d\" \" -f 3", basemac);
        ret = _syscmd(cmd, buffer, sizeof(buffer));
        if(ret != 0 || strlen(buffer) == 0) {
            EXTSVC_LOGE("Error generating random mac address");
            return -1;
        }
        strlcpy(random_mac_link, buffer, sizeof(random_mac_link));
        random_mac_link[strcspn(random_mac_link, "\n")] = '\0';

        snprintf(cmd, sizeof(cmd), "iw dev %s interface addlink link_id %d addr %s;"
            "cfg80211tool %s:%d hide_ssid 0;"
            "cfg80211tool %s:%d wds 1;"
            "cfg80211tool %s:%d backhaul 0;"
            "cfg80211tool %s:%d en_6g_sec_comp 1;"
            "cfg80211tool %s:%d uapsd 1;"
            "cfg80211tool %s:%d stafwd 0;"
            "cfg80211tool %s:%d ssid sta_intf_qca;"
            "cfg80211tool %s:%d rrm 1;"
            "cfg80211tool %s:%d rrm_capie 1;"
            "cfg80211tool %s:%d athnewind 1;"
            "cfg80211tool %s:%d mscs 0;"
            "cfg80211tool %s:%d scs 1;"
            "cfg80211tool %s:%d dscp_action_policy 0;"
            "cfg80211tool %s:%d mlo_link_rej 1;", BHLink->BHActiveLink, link, random_mac_link, BHLink->BHActiveLink, link,
            BHLink->BHActiveLink, link, BHLink->BHActiveLink, link, BHLink->BHActiveLink, link, BHLink->BHActiveLink, link,
            BHLink->BHActiveLink, link, BHLink->BHActiveLink, link, BHLink->BHActiveLink, link, BHLink->BHActiveLink, link,
            BHLink->BHActiveLink, link, BHLink->BHActiveLink, link, BHLink->BHActiveLink, link, BHLink->BHActiveLink, link,
            BHLink->BHActiveLink, link);
        EXTSVC_LOGI("Executing %s",cmd);
        system(cmd);
        bsta_radio = strtok_r(NULL, " ", &rest);
    }

    if (reconnect) {
        snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s enable_network 0;"
            "wpa_cli -p /var/run/wpa_supplicant-%s -i %s reconnect", BHLink->BHActiveLink, BHLink->BHActiveLink,
            BHLink->BHActiveLink, BHLink->BHActiveLink);
        system(cmd);
        EXTSVC_LOGI("Executing %s",cmd);
    } else {
        system("wpa_supplicant -g /var/run/wpa_supplicantglobal -B -P /var/run/wpa_supplicant-global.pid");
        snprintf(wpa_supplicant_conf, sizeof(wpa_supplicant_conf), "/nvram/wpa_supplicant-%s.conf", BHLink->BHActiveLink);
        snprintf(cmd, sizeof(cmd), "wpa_cli -g /var/run/wpa_supplicantglobal interface_add %s %s nl80211 /var/run/wpa_supplicant-%s %s; sleep 1;",
            BHLink->BHActiveLink, wpa_supplicant_conf, BHLink->BHActiveLink, pMapExtDev->Conf.PrimaryBridge);
        system(cmd);
        EXTSVC_LOGI("Executing %s",cmd);
    }

    return 0;
}

int handle_eth_bh_start_ping_failure(MAPExt_Device_t* pMapExtDev, MAPExt_Event_t *oldevent)
{
    char cmd[MAX_CMD_BUFFER] = {0};
    char buf[MAX_CMD_BUFFER] = {0};
    int ret = -1;
    char wpa_supplicant_conf[64] = {0};
    struct stat sbuf;
    char bStaName[IFNAMSIZ];
    bool use_mld = false;
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;

    EXTSVC_LOGI("ETH BH Start Ping Failure %s", pMapExtDev->Data.gatewayIp);
    pMapExtDev->Data.state = STATE_PING_ETH_BH_FAILED;

    ret = _syscmd("syscfg get extender.DPPOnboarded", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.DPPOnboarded state");
        free(oldevent);
        return -1;
    }

    if (atoi(buf) == 0 && DPPConfig->DPPEnable) 
    {
        EXTSVC_LOGI("WiFi DPP is in-progress, not yet onboarded");
		dpp_chirp_enable(0, BHLink->BHActiveLink);
		dpp_chirp_enable(1, BHLink->BHActiveLink);
		MAPExt_Event_t *event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
        if (event == NULL) {
            EXTSVC_LOGE("Error allocating memory for event");
            free(oldevent);
            return -1;
        }
        event->type = EVENT_START;
        pMapExtDev->Data.state = STATE_WAIT_FOR_DHCP_LEASE;
        pMapExtDev->Data.DHCP_lease_check_cnt = 0;
        pMapExtDev->Data.BHLinkInfo.GWReachable = false;
        sm_queue_push(pMapExtDev, event);
        free(oldevent);
        MAPExt_platform_PING_ETH_BH_FAILED(pMapExtDev);
        return 0;
    }

    ret = _syscmd("syscfg get extender.sta_vap", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.sta_vap");
        free(oldevent);
        return -1;
    }

    if (buf[strlen(buf)-1] == '\n') {
        buf[strlen(buf)-1] = '\0';
    }
    if (strstr(buf, "mld") != NULL) {
        use_mld = true;
    }

    strlcpy(bStaName, buf, sizeof(bStaName));
    strlcpy(BHLink->BHActiveLink, bStaName, IFNAMSIZ);
    snprintf(wpa_supplicant_conf, sizeof(wpa_supplicant_conf), "/nvram/wpa_supplicant-%s.conf", BHLink->BHActiveLink);

    EXTSVC_LOGI("Bsta Conf %s", wpa_supplicant_conf);
    snprintf(cmd, sizeof(cmd), "pidof wpa_supplicant");
    ret = _syscmd(cmd, buf, sizeof(buf));
    if((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("%s failed ", __func__);
    }
    if (atoi(buf) > 0) {
        if (!use_mld) {
            snprintf(cmd, sizeof(cmd), "iw %s del", BHLink->BHActiveLink);
            system(cmd);
            EXTSVC_LOGI("Bsta Conf line:%d", __LINE__);
            snprintf(cmd, sizeof(cmd), "iw phy mld-phy0 interface add %s type managed radio_iface wifi1", BHLink->BHActiveLink);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "wlanconfig %s create wlandev wifi1 wlanmode sta nosbeacon -cfg80211", BHLink->BHActiveLink);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "cfg80211tool %s wds 1", BHLink->BHActiveLink);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "ifconfig %s up", BHLink->BHActiveLink);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s enable_network 0", BHLink->BHActiveLink, BHLink->BHActiveLink);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s reconnect", BHLink->BHActiveLink, BHLink->BHActiveLink);
            EXTSVC_LOGI("Bsta Conf line:%d", __LINE__);
            system(cmd);
        } else {
            if (create_mld_bsta(pMapExtDev, true) != 0) {
                EXTSVC_LOGE("Error Reconnecting MLD Backhaul STA");
            }
        }
    }
    else {
        if (stat(wpa_supplicant_conf, &sbuf) == 0) {
            if (!use_mld) {
                snprintf(cmd, sizeof(cmd), "iw %s del", BHLink->BHActiveLink);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "iw phy mld-phy0 interface add %s type managed radio_iface wifi1", BHLink->BHActiveLink);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "wlanconfig %s create wlandev wifi1 wlanmode sta nosbeacon -cfg80211", BHLink->BHActiveLink);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "cfg80211tool %s wds 1", BHLink->BHActiveLink);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "ifconfig %s up", BHLink->BHActiveLink);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "wpa_supplicant -g /var/run/wpa_supplicantglobal -B -P /var/run/wpa_supplicant-global.pid");
                system(cmd);
                snprintf(cmd, sizeof(cmd), "wpa_cli -g /var/run/wpa_supplicantglobal interface_add %s %s nl80211 /var/run/wpa_supplicant-%s brlan0; sleep 1;",
                        BHLink->BHActiveLink, wpa_supplicant_conf, BHLink->BHActiveLink);
                system(cmd);
            } else {
                if (create_mld_bsta(pMapExtDev, false) != 0) {
                    EXTSVC_LOGE("Error creating MLD Backhaul STA");
                }
            }
            EXTSVC_LOGI("signal to wpa_ctrl thread Bsta:%s ", BHLink->BHActiveLink);
            pthread_mutex_lock(&BstaLink->wpa_ctrl_mutex);
            pthread_cond_signal(&BstaLink->wpa_ctrl_cond);
            pthread_mutex_unlock(&BstaLink->wpa_ctrl_mutex);
        } else  {
            EXTSVC_LOGI("No supplicant conf found.. Looks Not yet onboarded");
			snprintf(cmd, sizeof(cmd), "ifconfig %s down; ifconfig %s up; hyctl attach %s", pMapExtDev->Conf.PrimaryBridge,
					pMapExtDev->Conf.PrimaryBridge, pMapExtDev->Conf.PrimaryBridge);
			system(cmd);
			if (MAPExt_network_init(pMapExtDev) != 0) {
				EXTSVC_LOGE("Error Initializing Network.");
				return -1;
			}

            MAPExt_Event_t *event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
            if (event == NULL) {
                EXTSVC_LOGE("Error allocating memory for event");
                free(oldevent);
                return -1;
            }

            event->type = EVENT_START;
            pMapExtDev->Data.state = STATE_WAIT_FOR_DHCP_LEASE;
            pMapExtDev->Data.DHCP_lease_check_cnt = 0;
            pMapExtDev->Data.BHLinkInfo.GWReachable = false;
            sm_queue_push(pMapExtDev, event);
        }
    }
    free(oldevent);
    MAPExt_platform_PING_ETH_BH_FAILED(pMapExtDev);
    return 0;
}

int  handle_wifi_to_eth_switch(MAPExt_Device_t* pMapExtDev, MAPExt_Event_t* oldevent)
{
    char cmd[256] = {0};
    char buf[256] = {0};
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    int ret;
    bool use_mld = false;

    ret = _syscmd("syscfg get extender.sta_vap", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.sta_vap");
        free(oldevent);
        return -1;
    }

    if (buf[strlen(buf)-1] == '\n') {
        buf[strlen(buf)-1] = '\0';
    }
    if (strstr(buf, "mld") != NULL) {
        use_mld = true;
    }

    snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s disconnect", BHLink->BHActiveLink, BHLink->BHActiveLink);
    system(cmd);
    snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s disable_network 0", BHLink->BHActiveLink, BHLink->BHActiveLink);
    system(cmd);
    if (!use_mld) {
        snprintf(cmd, sizeof(cmd), "iw %s del", BHLink->BHActiveLink);
        system(cmd);
    } else {
        snprintf(cmd, sizeof(cmd),
            "iw dev %s interface dellink link_id 0;"
            "iw dev %s interface dellink link_id 1;"
            "iw dev %s interface dellink link_id 2;"
            "iw dev %s del;",  BHLink->BHActiveLink, BHLink->BHActiveLink,  BHLink->BHActiveLink, BHLink->BHActiveLink);
        system(cmd);
    }
    free(oldevent);
    snprintf(cmd, sizeof(cmd), "ifconfig %s down; ifconfig %s up; hyctl attach %s", pMapExtDev->Conf.PrimaryBridge,
        pMapExtDev->Conf.PrimaryBridge, pMapExtDev->Conf.PrimaryBridge);
    system(cmd);
    if (MAPExt_network_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Network.");
        return -1;
    }


    MAPExt_Event_t *event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
    if (event == NULL) {
        EXTSVC_LOGE("Error allocating memory for event");
        return -1;
    }

    event->type = EVENT_START;
    pMapExtDev->Data.state = STATE_WAIT_FOR_DHCP_LEASE;
    pMapExtDev->Data.DHCP_lease_check_cnt = 0;
    pMapExtDev->Data.BHLinkInfo.GWReachable = false;

    sm_queue_push(pMapExtDev, event);
    return 0;
}


void handle_wifi_bsta_ping_success(MAPExt_Device_t* pMapExtDev, MAPExt_Event_t* event)
{
   char cmd[MAX_CMD_BUFFER] = {0};
   EXTSVC_LOGI("WiFi BH Start Ping Success %s <-> %s : %s", pMapExtDev->Data.primaryBridgeIp, pMapExtDev->Data.gatewayIp, event->u.ifname);
   pMapExtDev->Data.state = STATE_PING_WIFI_BH_SUCCESS;
   pMapExtDev->Data.BHLinkInfo.GWReachable = true;
   strlcpy(pMapExtDev->Data.BHLinkInfo.BHActiveLink, event->u.ifname, IFNAMSIZ);
   free(event);
   EXTSVC_LOGI("switch script called");
   snprintf(cmd, sizeof(cmd), "syscfg set wireless.onboarding 1; sh -x /sbin/rdk_helper.sh switch_onboard > test_wifi");
   system(cmd);
   EXTSVC_LOGI("switch script completed ");
   system("echo restart_qca_ezmesh_agent > /var/run/mesh_pipe &");
   EXTSVC_LOGI("bsta restart done");
   MAPExt_platform_PING_ETH_BH_SUCCESS(pMapExtDev);
}

int handle_wifi_bsta_start_ping(MAPExt_Device_t *arg, MAPExt_Event_t* event)
{
    MAPExt_Device_t *pMapExtDev = (MAPExt_Device_t *)arg;
    MAPExt_Service_Configs_t *pConf = &pMapExtDev->Conf;
    int ip_ret = 0;

    ip_ret = get_interface_ip4_address(pMapExtDev->Conf.PrimaryBridge, pMapExtDev->Data.primaryBridgeIp,
            sizeof(pMapExtDev->Data.primaryBridgeIp));

    if (ip_ret == 0) {
        EXTSVC_LOGI("IP %s found on %s", pMapExtDev->Data.primaryBridgeIp, pMapExtDev->Conf.PrimaryBridge);
        if (get_default_gateway(pMapExtDev->Data.gatewayIp, sizeof(pMapExtDev->Data.gatewayIp), GATEWAY_IP_GET_TIMEOUT) == 0) {
            EXTSVC_LOGI("Gateway IP %s found", pMapExtDev->Data.gatewayIp);
            pMapExtDev->Data.state = STATE_PING_WIFI_BH_START;
            pMapExtDev->Data.DHCP_lease_check_cnt = 0;
        } else {
            EXTSVC_LOGE("Could not find Gateway IP");
            pMapExtDev->Data.DHCP_lease_check_cnt++;
        }
    } else {
        EXTSVC_LOGI("IP not found on interface %s", pMapExtDev->Conf.PrimaryBridge);
        pMapExtDev->Data.DHCP_lease_check_cnt++;

        if (restart_udhcpc(pConf->PrimaryBridge) != 0) {
            EXTSVC_LOGE("Error restarting udhcpc service on %s", (pConf->PrimaryBridge));
        }

    }

    free(event);
    event = NULL;

    return 0;
}

void handle_timeout_wifi_dhcp_leases(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_Event_t *event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
    if (event == NULL) {
        EXTSVC_LOGE("Error allocating memory for event");
        return;
    }

    // send another event to check for DHCP leases if the count is less than 5
    if (pMapExtDev->Data.DHCP_lease_check_cnt < pMapExtDev->Conf.DHCPLeaseRetryCount) {
        EXTSVC_LOGI("Sending Event to check for DHCP Leases again. Retry count: %d", pMapExtDev->Data.DHCP_lease_check_cnt);
        event->type = EVENT_START;
        sm_queue_push(pMapExtDev, event);
    } else {
        EXTSVC_LOGE("Exceeded max number of attempts to check for DHCP lease. Bringing up bSTA");
        pMapExtDev->Data.state = STATE_PING_WIFI_BH_FAILED;
        event->type = EVENT_DHCP_NO_IP;
        sm_queue_push(pMapExtDev, event);
    }

    return;
}


void handle_timeout_wifi_bsta_check(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_Profile_t *profileInfo = (MAPExt_Profile_t *)&pMapExtDev->ProfileInfo;
    MAPExt_Interface_t *eth_if_itr;
    ping_ele_t *ping_ele;

    EXTSVC_LOGI("Send ICMP packets to Bsta %s interface", BHLink->BHActiveLink);

    pthread_mutex_lock(&pMapExtDev->Data.ping_lock);
    int ping_interface = 1;
    eth_if_itr = pMapExtDev->ethIntfList;
    do {
        ping_ele = (calloc(1, sizeof(ping_ele_t)));
        if (ping_ele == NULL) {
            EXTSVC_LOGE("Error allocating memory for ping ele");
            continue;
        }
        switch (ping_interface) {
            case 1: //bsta
                strlcpy(ping_ele->ifname, BHLink->BHActiveLink, IFNAMSIZ);
                ping_ele->vlan = profileInfo->primaryVlan;
                ping_interface++;
                ping_ele->timeout_sec = pMapExtDev->Conf.pingConfig.wifi_timeout;
                ping_ele->retry_cnt = pMapExtDev->Conf.pingConfig.wifi_retry_limit;
                break;
            case 2:
                strlcpy(ping_ele->ifname, eth_if_itr->ifname, IFNAMSIZ);
                ping_ele->vlan = -1; // no VLAN tag for eth backhaul
                eth_if_itr = eth_if_itr->next;
                ping_ele->timeout_sec = pMapExtDev->Conf.pingConfig.eth_timeout;
                ping_ele->retry_cnt = pMapExtDev->Conf.pingConfig.eth_retry_limit;
                break;
            default:
                break;
        }
        queue_push(pMapExtDev->Data.ping_queue, ping_ele);
    } while (eth_if_itr != NULL);

    pthread_cond_signal(&pMapExtDev->Data.ping_cond);
    pthread_mutex_unlock(&pMapExtDev->Data.ping_lock);
    return;
}

int handle_wifi_bsta_start(MAPExt_Device_t *arg)
{
    MAPExt_Device_t *pMapExtDev = (MAPExt_Device_t *)arg;
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;
    MAPExt_Profile_t *profileInfo = (MAPExt_Profile_t *)&pMapExtDev->ProfileInfo;
    MAPExt_Service_Configs_t *pConf = (MAPExt_Service_Configs_t *)&pMapExtDev->Conf;
    char cmd[MAX_CMD_BUFFER] = {0};
    char buf[MAX_CMD_BUFFER]={'\0'};
    int ret = -1;

    ret = _syscmd("syscfg get extender.DPPOnboarded", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.DPPOnboarded state");
        return -1;
    }

    if ((atoi(buf) == 0) && DPPConfig->DPPEnable) 
    {
        EXTSVC_LOGI("DPPOnboardingEnable:%d Successfully associated", DPPConfig->DPPEnable);
        snprintf(cmd, sizeof(cmd), "syscfg set extender.DPPOnboarded 1");
        system(cmd);
        snprintf(cmd, sizeof(cmd), "syscfg commit");
        system(cmd);
    } 

    if (set_interface_up(pConf->PrimaryBridge) != 0) {
        EXTSVC_LOGW("Error setting %s to UP", pConf->PrimaryBridge);
    }

    if (MAPExt_platform_getPrimaryVlan(&profileInfo->primaryVlan)) {
        EXTSVC_LOGE("Error getPrimaryVLAN");
    }

    if (!profileInfo->primaryVlan) profileInfo->primaryVlan = pConf->primaryVLAN;
    snprintf(cmd, sizeof(cmd), "vconfig add %s %d", BHLink->BHActiveLink, profileInfo->primaryVlan);
    system(cmd);

    snprintf(BstaLink->bStaIface, sizeof(BstaLink->bStaIface), "%s.%d", BHLink->BHActiveLink, profileInfo->primaryVlan);
    if (set_interface_up(BstaLink->bStaIface) != 0) {
        EXTSVC_LOGW("Error setting %s to UP", BstaLink->bStaIface);
    }

    //Required for adding the BstaVLAN into bridge
    if (add_interface_to_bridge(pConf->PrimaryBridge, BstaLink->bStaIface) != 0) {
        EXTSVC_LOGE("Error adding %s to %s", BstaLink->bStaIface, pConf->PrimaryBridge);
    } else {
        EXTSVC_LOGD("%s added to %s", BstaLink->bStaIface, pConf->PrimaryBridge);
    }

    snprintf(cmd, sizeof(cmd), "ifconfig %s down; ifconfig %s up; hyctl attach %s", pMapExtDev->Conf.PrimaryBridge,
        pMapExtDev->Conf.PrimaryBridge, pMapExtDev->Conf.PrimaryBridge);
    system(cmd);

    if (restart_udhcpc(pConf->PrimaryBridge) != 0) {
        EXTSVC_LOGE("Error restarting udhcpc service on %s", (pConf->PrimaryBridge));
    }


    MAPExt_Event_t *event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
    if (event == NULL) {
        EXTSVC_LOGE("Error allocating memory for event");
        return -1;
    }

    event->type = EVENT_START;
    pMapExtDev->Data.state = STATE_WAIT_FOR_WIFI_BSTA_DHCP_LEASE;
    pMapExtDev->Data.DHCP_lease_check_cnt = 0;

    sm_queue_push(pMapExtDev, event);

    return 0;
}

void MAPExt_process_state_event(MAPExt_Device_t* pMapExtDev, eMAPExt_State currentState, MAPExt_Event_t* event)
{
    switch(event->type) {
        case EVENT_START:
            switch(currentState) {
                case STATE_INITIALIZE:
                case STATE_WAIT_FOR_DHCP_LEASE:
                    handle_initialize_start(pMapExtDev ,event);
                    break;
                case STATE_WAIT_FOR_WIFI_BSTA_DHCP_LEASE:
                    handle_wifi_bsta_start_ping(pMapExtDev, event);
                    break;
                default:
            }
            break;

        case EVENT_PING_SUCCESS:
            switch(currentState) {
                case STATE_PING_ETH_BH_START:
                    handle_eth_bh_start_ping_success(pMapExtDev, event);
                    break;
                case STATE_PING_ETH_BH_SUCCESS:
                    break;
                case STATE_PING_WIFI_BH_START:
                    handle_wifi_bsta_ping_success(pMapExtDev, event);
                    break;
                case STATE_PING_ETH_BH_FAILED:
                    handle_wifi_to_eth_switch(pMapExtDev, event);
                    break;
                default:
            }
            break;

        case EVENT_PING_FAILURE:
            switch(currentState) {
                case STATE_PING_ETH_BH_START:
                case STATE_PING_ETH_BH_SUCCESS:
                    handle_eth_bh_start_ping_failure(pMapExtDev, event);
                    break;
                case STATE_PING_WIFI_BH_START:
                case STATE_PING_WIFI_BH_SUCCESS:
                    handle_wifi_to_eth_switch(pMapExtDev, event);
                    break;
                default:
            }
            break;
        case EVENT_DHCP_NO_IP:
            switch (currentState) {
                case STATE_PING_ETH_BH_FAILED:
                    handle_eth_bh_start_ping_failure(pMapExtDev, event);
                    break;
                case STATE_PING_WIFI_BH_FAILED:
                    handle_wifi_to_eth_switch(pMapExtDev, event);
                    break;
                default:
            }
        default:
    }
    return;
}

void handle_timeout_for_dhcp_leases(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_Event_t *event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
    if (event == NULL) {
        EXTSVC_LOGE("Error allocating memory for event");
        return;
    }

    // send another event to check for DHCP leases if the count is less than DHCPLeaseRetryCount
    if (pMapExtDev->Data.DHCP_lease_check_cnt < pMapExtDev->Conf.DHCPLeaseRetryCount) {
        EXTSVC_LOGI("Sending Event to check for DHCP Leases again. Retry count: %d", pMapExtDev->Data.DHCP_lease_check_cnt);
        event->type = EVENT_START;
        sm_queue_push(pMapExtDev, event);
    } else {
        EXTSVC_LOGE("Exceeded max number of attempts to check for DHCP lease. Bringing up bSTA");
        pMapExtDev->Data.state = STATE_PING_ETH_BH_FAILED;
        event->type = EVENT_DHCP_NO_IP;
        sm_queue_push(pMapExtDev, event);
    }
}

void handle_timeout_eth_bh_check(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    MAPExt_Interface_t *eth_if_itr;
    ping_ele_t *ping_ele;

    EXTSVC_LOGI("Send ICMP packets to all ethernet interfaces");
    pthread_mutex_lock(&pMapExtDev->Data.ping_lock);

    for (eth_if_itr = pMapExtDev->ethIntfList; eth_if_itr != NULL; eth_if_itr = eth_if_itr->next) {
        ping_ele = (calloc(1, sizeof(ping_ele_t)));
        if (ping_ele == NULL) {
            EXTSVC_LOGE("Error allocating memory for ping ele");
            continue;
        }
        strlcpy(ping_ele->ifname, eth_if_itr->ifname, IFNAMSIZ);
        ping_ele->vlan = -1; // no VLAN tag for eth backhaul
        ping_ele->timeout_sec = pMapExtDev->Conf.pingConfig.eth_timeout;
        ping_ele->retry_cnt = pMapExtDev->Conf.pingConfig.eth_retry_limit;
        EXTSVC_LOGD("Adding interface %s to PING queue", eth_if_itr->ifname);
        queue_push(pMapExtDev->Data.ping_queue, ping_ele);
    }
    pthread_cond_signal(&pMapExtDev->Data.ping_cond);
    pthread_mutex_unlock(&pMapExtDev->Data.ping_lock);
}

void process_timeout_events(MAPExt_Device_t* pMapExtDev)
{
    // Handle timeout events based on the current state (STATE_WAIT_FOR_DHCP_LEASE)

    switch(pMapExtDev->Data.state) {
        case STATE_WAIT_FOR_DHCP_LEASE:
            handle_timeout_for_dhcp_leases(pMapExtDev);
            break;
        case STATE_WAIT_FOR_WIFI_BSTA_DHCP_LEASE:
            handle_timeout_wifi_dhcp_leases(pMapExtDev);
            break;
        case STATE_PING_ETH_BH_START:
        case STATE_PING_ETH_BH_SUCCESS:
        case STATE_PING_ETH_BH_FAILED:
            handle_timeout_eth_bh_check(pMapExtDev);
            break;
        case STATE_PING_WIFI_BH_START:
        case STATE_PING_WIFI_BH_SUCCESS:
            handle_timeout_wifi_bsta_check(pMapExtDev);
            break;

        default:
            EXTSVC_LOGD("Timeout for %s is not handled", mapExtStateToString(pMapExtDev->Data.state));
    }
}

void* MAPExt_Services_State_Handler(void *arg)
{
    MAPExt_Device_t* pMapExtDev = (MAPExt_Device_t*) arg;
    struct timespec wait_time;
    struct timespec current_time;
    int cond_ret;
    MAPExt_Event_t *event;
    pthread_condattr_t cond_attr;

    pthread_condattr_init(&cond_attr);
    pthread_condattr_setclock(&cond_attr, CLOCK_MONOTONIC);
    pthread_cond_init(&pMapExtDev->Data.event_cond, &cond_attr);
    pthread_mutex_init(&pMapExtDev->Data.event_lock, NULL);

    pthread_mutex_lock(&pMapExtDev->Data.event_lock);
    while (pMapExtDev->Data.run_sm) {
        clock_gettime(CLOCK_MONOTONIC, &current_time);
        wait_time.tv_sec = current_time.tv_sec + pMapExtDev->Conf.stateMachineTimeout;
        wait_time.tv_nsec = 0;

        cond_ret = pthread_cond_timedwait(&pMapExtDev->Data.event_cond, &pMapExtDev->Data.event_lock, &wait_time);
        if ( cond_ret == 0 || (!queue_is_empty(pMapExtDev->Data.event_queue)) ) {
            while (!queue_is_empty(pMapExtDev->Data.event_queue)) {
                event = queue_pop(pMapExtDev->Data.event_queue);
                if (event == NULL) {
                    continue;
                }
                pthread_mutex_unlock(&pMapExtDev->Data.event_lock);
                EXTSVC_LOGI("Current State: %s | Received Event %s" , mapExtStateToString(pMapExtDev->Data.state),
                    mapExtEventToString(event->type));
                MAPExt_process_state_event(pMapExtDev, pMapExtDev->Data.state, event);
                clock_gettime(CLOCK_MONOTONIC, &pMapExtDev->Data.last_event_time);
                pthread_mutex_lock(&pMapExtDev->Data.event_lock);
            }
        } else if (cond_ret == ETIMEDOUT) {
            EXTSVC_LOGI("No events for %d seconds. State : %s", pMapExtDev->Conf.stateMachineTimeout,
                mapExtStateToString(pMapExtDev->Data.state));
            pthread_mutex_unlock(&pMapExtDev->Data.event_lock);
            process_timeout_events(pMapExtDev);
            pthread_mutex_lock(&pMapExtDev->Data.event_lock);
            continue;
        } else {
            EXTSVC_LOGE("pthread_cond_timedwait error. ret=%d", cond_ret);
            continue;
        }
    }
    pthread_mutex_unlock(&pMapExtDev->Data.event_lock);

    return NULL;
}

int MAPExt_state_machine_init(MAPExt_Device_t* pMapExtDev)
{
    pthread_t tid;
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pMapExtDev->Data.event_queue = queue_init();

    clock_gettime(CLOCK_MONOTONIC, &pMapExtDev->Data.last_event_time);
    pMapExtDev->Data.run_sm = true;

    pthread_create(&tid, &attr, MAPExt_Services_State_Handler, (void *)pMapExtDev);
    return 0;
}

void* MAPExt_ping_thread(void *arg)
{
    MAPExt_Device_t* pMapExtDev = (MAPExt_Device_t*) arg;
    bool reachable = false, eth_reachable = false, wifibsta_reachable = false;
    MAPExt_Event_t *ping_event;
    ping_ele_t *ping_ele;

    pthread_mutex_init(&pMapExtDev->Data.ping_lock, NULL);
    pthread_cond_init(&pMapExtDev->Data.ping_cond, NULL);

    pthread_mutex_lock(&pMapExtDev->Data.ping_lock);
    while (pMapExtDev->Data.run_pinger) {
        EXTSVC_LOGI("Waiting for ping queue");
        pthread_cond_wait(&pMapExtDev->Data.ping_cond, &pMapExtDev->Data.ping_lock);
        EXTSVC_LOGI("ping queue signalled %d", queue_count(pMapExtDev->Data.ping_queue));
        eth_reachable = false; wifibsta_reachable = false;

        ping_event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
        if (ping_event == NULL) {
            EXTSVC_LOGE("Error allocating memory for ping event");
            queue_clear(pMapExtDev->Data.ping_queue);
            continue;
        }

        while (!queue_is_empty(pMapExtDev->Data.ping_queue)) {
            reachable = false;
            ping_ele = queue_pop(pMapExtDev->Data.ping_queue);
            if (ping_ele == NULL) {
                EXTSVC_LOGW("Ping Queue Empty");
                continue;
            }

            EXTSVC_LOGI("TRY PINGING %s from %s on Interface %s", pMapExtDev->Data.gatewayIp,
                pMapExtDev->Data.primaryBridgeIp, ping_ele->ifname);

            reachable = pingll2(pMapExtDev->Data.primaryBridgeIp, pMapExtDev->Data.gatewayIp,
                            ping_ele->ifname, ping_ele->vlan, ping_ele->timeout_sec,
                            ping_ele->retry_cnt);

            //wifi case eth is reachable switch to eth, no break;
            //eth case any one interface is success break;
            if (pMapExtDev->Data.state ==  STATE_PING_WIFI_BH_START || pMapExtDev->Data.state == STATE_PING_WIFI_BH_SUCCESS)
            {
                if (reachable) {
                    if (strstr(ping_ele->ifname, "eth")) {
                        EXTSVC_LOGI("GW successfully reachable through %s, Switch to Ethernet", ping_ele->ifname);
                        eth_reachable = 1;
                    } else {
                        EXTSVC_LOGI("GW successfully reachable through %s ", ping_ele->ifname);
                        wifibsta_reachable = 1;
                    }
                    ping_event->type = EVENT_PING_SUCCESS;
                    strlcpy(ping_event->u.ifname, ping_ele->ifname, IFNAMSIZ);
                } else {
                    EXTSVC_LOGE("PING %s from %s Failed on Interface %s", pMapExtDev->Data.gatewayIp,
                            pMapExtDev->Data.primaryBridgeIp, ping_ele->ifname);
                }
                free(ping_ele);
                ping_ele = NULL;
            } else {
                if (reachable) {
                    EXTSVC_LOGI("GW successfully reachable through %s ", ping_ele->ifname);
                    eth_reachable = 1;
                    ping_event->type = EVENT_PING_SUCCESS;
                    strlcpy(ping_event->u.ifname, ping_ele->ifname, IFNAMSIZ);
                } else {
                    EXTSVC_LOGI("GW reachable failed through %s ", ping_ele->ifname);
                }
                free(ping_ele);
                ping_ele = NULL;
            }
        }

        if (pMapExtDev->Data.state >= STATE_PING_WIFI_BH_START) {
            if (eth_reachable)
                ping_event->type = EVENT_PING_FAILURE;
            else if (!eth_reachable && !wifibsta_reachable)
                ping_event->type = EVENT_PING_FAILURE;
        } else if (pMapExtDev->Data.state >= STATE_PING_ETH_BH_START && 
            pMapExtDev->Data.state <= STATE_PING_ETH_BH_SUCCESS && !eth_reachable)
            ping_event->type = EVENT_PING_FAILURE;

        EXTSVC_LOGI("ping queue processed reachable:%d", reachable);

        queue_clear(pMapExtDev->Data.ping_queue);
        sm_queue_push(pMapExtDev, ping_event);
    }

    return NULL;
}

void *MAPExt_wpa_ctrl_events_thread(void *arg)
{
    MAPExt_Device_t *pMapExtDev = (MAPExt_Device_t *)arg;
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;

    char buff[256] = {0}, *dup_str, *token = NULL, *buf;
    int rc = -1, rbytes = -1;
    size_t BstaEventList_Count = -1;
    MAPExt_BstaEvent_t *ptr_event = NULL;

    while (1) {
        EXTSVC_LOGI("BstaLink ctrl event thread waiting for signal.. ");
        pthread_mutex_lock(&BstaLink->wpa_ctrl_mutex);
        pthread_cond_wait(&BstaLink->wpa_ctrl_cond, &BstaLink->wpa_ctrl_mutex);
        EXTSVC_LOGI("BstaLink ctrl event thread signal.. recieved ");

        BstaLink->WpaCtrlFd = socket(PF_UNIX, SOCK_DGRAM, 0);
        BstaLink->addr.sun_family = AF_UNIX;
        snprintf(BstaLink->addr.sun_path, sizeof(BstaLink->addr.sun_path), "/tmp/wpa_ctrl_-%s", BHLink->BHActiveLink);
        unlink(BstaLink->addr.sun_path);
        if (bind(BstaLink->WpaCtrlFd, (struct sockaddr *)&BstaLink->addr, sizeof(BstaLink->addr)) < 0) {
            EXTSVC_LOGE("BstaLink ctrl bind to socket failed ");

            if (unlink(BstaLink->addr.sun_path) < 0) {
                EXTSVC_LOGE("BstaLink Unlink %s failed ", BstaLink->addr.sun_path);
                goto fail;
            }

            BstaLink->dest.sun_family = AF_UNIX;
            snprintf(BstaLink->dest.sun_path, sizeof(BstaLink->dest.sun_path), "/var/run/wpa_supplicant-%s/%s", BHLink->BHActiveLink, BHLink->BHActiveLink);
            if (connect(BstaLink->WpaCtrlFd, (struct sockaddr *)&BstaLink->dest, sizeof(BstaLink->dest)) < 0) {
                EXTSVC_LOGE("BstaLink ctrl connect to socket failed ");
                goto fail;
            }
        }

        BstaLink->dest.sun_family = AF_UNIX;
        snprintf(BstaLink->dest.sun_path, sizeof(BstaLink->dest.sun_path), "/var/run/wpa_supplicant-%s/%s", BHLink->BHActiveLink, BHLink->BHActiveLink);
        if (connect(BstaLink->WpaCtrlFd, (struct sockaddr *)&BstaLink->dest, sizeof(BstaLink->dest)) < 0) {
            EXTSVC_LOGE("BstaLink ctrl connect to socket failed ");
            goto fail;
        } else {
            EXTSVC_LOGI("successfully bound to %s ctrl iface ", BstaLink->dest.sun_path);
        }

        if (send(BstaLink->WpaCtrlFd, "ATTACH", strlen("ATTACH"), 0) < 0)
        {
            EXTSVC_LOGE("sending ATTACH to %s is failed ", BstaLink->dest.sun_path);
        } else {
            EXTSVC_LOGI("sending ATTACH to %s is success", BstaLink->dest.sun_path);
        }
        while (1)
        {
            FD_ZERO(&BstaLink->rfds);
            FD_SET(BstaLink->WpaCtrlFd, &BstaLink->rfds);
            EXTSVC_LOGD("BstaLink waiting in select ");
            rc = select(BstaLink->WpaCtrlFd + 1, &BstaLink->rfds, NULL, NULL, NULL);
            if (rc < 0) {
                EXTSVC_LOGE("BstaLink ctrl event thread select failed ");
            }
            BstaEventList_Count = -1; ptr_event = NULL;
            if (FD_ISSET(BstaLink->WpaCtrlFd, &BstaLink->rfds)) {
                memset(buff, 0, sizeof(buff));
                rbytes = recv(BstaLink->WpaCtrlFd, buff, sizeof(buff), 0);
                if (rbytes < 0) 
                {
                    EXTSVC_LOGE("BstaLink ctrl bind to socket failed ");
                    goto fail;
                }
                buf = buff;
                buf+=3;
                dup_str = strdup(buf);

                if (strstr(buff, WPA_EVENT_BSS_ADDED)) {
                //    EXTSVC_LOGD("event recieved : %s      continue...",buff);
                    continue;
                } else if(strstr(buff, "CTRL-EVENT")) {
                    token = strtok_r( dup_str," ", &dup_str);
                    ptr_event = (MAPExt_BstaEvent_t *)&BstaCtrlEventList;
                    BstaEventList_Count = sizeof(BstaCtrlEventList)/sizeof(BstaCtrlEventList[0]) - 1;
                } else if (strstr(buff, "EAPOL")) {
                    token = strtok_r( dup_str," ", &dup_str);
                    ptr_event = (MAPExt_BstaEvent_t *)&BstaEAPOLEventList;
                    BstaEventList_Count = sizeof(BstaEAPOLEventList)/sizeof(BstaEAPOLEventList[0]) - 1;
                } else if (strstr(buff, "DPP") || strstr(buff, "GAS")) {
                    token = strtok_r( dup_str," ", &dup_str);
                    ptr_event = (MAPExt_BstaEvent_t *)&BstaDPPEventList;
                    BstaEventList_Count = sizeof(BstaDPPEventList)/sizeof(BstaDPPEventList[0]) - 1;
                }

                EXTSVC_LOGD("token : %s BstaEventList_Count : %d", token,BstaEventList_Count );
                while (ptr_event && token && BstaEventList_Count != -1) {
                    EXTSVC_LOGD("event recieved : %s count:%d str:%s len:%d ", buf, BstaEventList_Count, ((ptr_event) + BstaEventList_Count)->event, strlen(token));
                    if (!strncmp(token, ((ptr_event) + BstaEventList_Count)->event, strlen(token)-1))
                    {
                        EXTSVC_LOGD("event %d recieved : %s", ((ptr_event) + BstaEventList_Count)->event_type, buf);
                        switch (((ptr_event) + BstaEventList_Count)->event_type)
                        {
                            case EAPOL_RECIEVED_e:
                                BstaLink->eapol+=2;
                                sscanf(buf, EAPOL_RECIEVED, BstaLink->BHSrcAPMac);
                                EXTSVC_LOGI("eapol M%d recieved from %s", BstaLink->eapol, BstaLink->BHSrcAPMac);
                                break;
                            case WPA_EVENT_CONNECTED_e:
                                sscanf(buf, WPA_EVENT_CONNECTED, BstaLink->BHSrcAPMac, &BstaLink->BSSNID);
                                EXTSVC_LOGI("WPA_EVENT_CONNECTED with :%s nid:%d", BstaLink->BHSrcAPMac, BstaLink->BSSNID);
                                handle_wifi_bsta_start(pMapExtDev);
                                break;
                            case WPA_EVENT_DISCONNECTED_e:
                                BstaLink->eapol=0;
                                sscanf(buf, WPA_EVENT_DISCONNECTED, BstaLink->BHSrcAPMac, &BstaLink->DisassocReason);
                                EXTSVC_LOGI("WPA_EVENT_DISCONNECTED from %s reason : %d", BstaLink->BHSrcAPMac, BstaLink->DisassocReason);
                                break;
                            case WPA_EVENT_BSS_REMOVED_e:
                                //sscanf(buf, WPA_EVENT_BSS_REMOVED, &BSSNID, BHSrcAPMac);
                                //if ((strncmp(BHSrcAPMac, BstaLink->BHSrcAPMac, strlen(BstaLink->BHSrcAPMac) == 0)))
                                    //EXTSVC_LOGD("WPA_EVENT_BSS_REMOVED ath%d nid:%d BHAP:%s ", BHLink->BHActiveLink, BSSNID, BHSrcAPMac);
                                break;
                            case WPA_EVENT_NETWORK_REMOVED_e:
                                EXTSVC_LOGI("WPA_EVENT_NETWORK_REMOVED %s ", BHLink->BHActiveLink);
                                break;
                            case WPA_EVENT_NETWORK_NOT_FOUND_e:
                            case EXT_BSTA_DPP_EVENT_CONF_FAILED_e:
                                EXTSVC_LOGI("%s ", buf);
								dpp_chirp_enable(1, BHLink->BHActiveLink);
                                break;
                            case EXT_BSTA_DPP_EVENT_CHIRP_STOPPED_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_CHIRP_STOPPED %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_RX_e:
                                EXTSVC_LOGI("DPP_RX %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_TX_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_TX %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_DISC_CONF_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_CONF_FAILED  %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_CONFOBJ_AKM_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_CONFOBJ_AKM  %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_CONFOBJ_PASS_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_CONFOBJ_PASS  %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_CONFOBJ_SSID_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_CONFOBJ_SSID  %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_CONF_RECEIVED_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_CONF_RECEIVED %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_PB_RESULT_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_PB_RESULT %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_GAS_QUERY_START_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_GAS_QUERY_START %s ", buf);
                                break;
                            case EXT_BSTA_DPP_EVENT_GAS_QUERY_DONE_e:
                                EXTSVC_LOGI("EXT_BSTA_DPP_EVENT_GAS_QUERY_DONE %s ", buf);
                                break;
                            default:
                                break;
                        }
                        break;
                    }
                    BstaEventList_Count--;
                }
            }   //recv
        }   //select wait
        pthread_mutex_unlock(&BstaLink->wpa_ctrl_mutex);
        //close(BstaLink->WpaCtrlFd);
    }
    close(BstaLink->WpaCtrlFd);
    unlink(BstaLink->addr.sun_path);
    pthread_exit(NULL);

fail:
    pthread_mutex_unlock(&BstaLink->wpa_ctrl_mutex);
    close(BstaLink->WpaCtrlFd);
    BstaLink->WpaCtrlFd = -1;
    unlink(BstaLink->addr.sun_path);
    pthread_exit(NULL);
}

int MAPExt_backhaulSta_wpa_ctrl_events_init(MAPExt_Device_t* pMapExtDev)
{
    pthread_t tid;
    pthread_attr_t attr;
    char cmd[MAX_CMD_BUFFER] = {0};

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    snprintf(cmd, sizeof(cmd), "killall wpa_supplicant");
    system(cmd);

    EXTSVC_LOGI("BstaLink ctrl event thread starting ");
    pthread_create(&tid, &attr, MAPExt_wpa_ctrl_events_thread, (void *)pMapExtDev);
    return 0;
}

int MAPExt_backhaulSta_config_init(MAPExt_BackhaulStaData_t* BstaLink)
{
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;
    char buf[MAX_CMD_BUFFER] = {0};
    int ret = -1;

    ret = _syscmd("syscfg get extender.DPPOnboardingEnable", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.DPPOnboardingEnable");
        return -1;
    }
    DPPConfig->DPPEnable = atoi(buf);
    EXTSVC_LOGI("DPPEnable:%d ", DPPConfig->DPPEnable);

    ret = _syscmd("syscfg get extender.DPPChirpEnable", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.DPPChirpEnable");
        return -1;
    }
    DPPConfig->DPPChirpEnable = atoi(buf);
    EXTSVC_LOGI("DPPChirpEnable:%d ", DPPConfig->DPPChirpEnable);


    return 0;
}

struct hostapd_params
{
    char * name;
    char * value;
};

static int qca_FileParamWrite(char *conf_file, struct hostapd_params *list,
                            int item_count)
{
    char cmd[MAX_CMD_BUFFER]={'\0'};
    char buf[MAX_CMD_BUFFER]={'\0'};
    int ret = 0;
    int i = 0;

    for(i=0; i<item_count; i++)
    {
        if ((list[i].name == NULL || list[i].value == NULL || (strlen(list[i].value) == 0)))
        {
            EXTSVC_LOGE("Error NULL parameter returned");
            return -1;
        }

        snprintf(cmd, sizeof(cmd), "grep -w %s %s", list[i].name, conf_file);
        ret = _syscmd(cmd, buf, sizeof(buf));
        if (strlen(buf) == 0) /* Insert */
        {
            snprintf(cmd, sizeof(cmd), "echo \"%s=%s\" >> %s", list[i].name,
                    list[i].value, conf_file);
        }
        else /* Update */
        {
            snprintf(cmd, sizeof(cmd), "sed -i \"s/^%s=.*/%s=%s/\" %s",
                    list[i].name, list[i].name, list[i].value, conf_file);
        }

        ret = _syscmd(cmd, buf, sizeof(buf));
        if ((ret != 0) && (strlen(buf) == 0))
        {
            EXTSVC_LOGE("Error writing '%s' param into %s",
                    list[i].name, conf_file);
            return -1;
        }
    }
    return 0;
}

int handle_dpp_configs(bool enable, char *bstaiface)
{
    struct hostapd_params list[7];
    int count = 0, ret = -1;
    char wpa_supplicant_conf[64] = {0};
    char cmd[MAX_CMD_BUFFER]={'\0'};

    if (enable) {
        list[count].name = "dpp_map";
        list[count].value = "1";
        count++;
        list[count].name = "dpp_config_processing";
        list[count].value = "2";
        count++;
        list[count].name = "key_mgmt";
        list[count].value = "DPP SAE";
        count++;
        list[count].name = "sae_pwe";
        list[count].value = "2";
        count++;
        list[count].name = "ieee80211w";
        list[count].value = "1";
        count++;
        list[count].name = "proto";
        list[count].value = "RSN";
        count++;
        list[count].name = "pairwise";
        list[count].value = "CCMP";
        count++;
        snprintf(wpa_supplicant_conf, sizeof(wpa_supplicant_conf), "/nvram/wpa_supplicant-%s.conf", bstaiface);
        ret = qca_FileParamWrite(wpa_supplicant_conf, list, count);
        if (ret !=0) {
            EXTSVC_LOGE("Error writing %s file", wpa_supplicant_conf);
        }
    } else if (!enable) {
        memset(cmd, 0, sizeof(cmd));
        snprintf(cmd,sizeof(cmd),"sed -i '/dpp_map/d' %s",wpa_supplicant_conf);
        system(cmd);
        memset(cmd, 0, sizeof(cmd));
        snprintf(cmd,sizeof(cmd),"sed -i '/dpp_config_processing/d' %s",wpa_supplicant_conf);
        system(cmd);
        memset(cmd, 0, sizeof(cmd));
        snprintf(cmd,sizeof(cmd),"sed -i '/sae_pwe/d' %s",wpa_supplicant_conf);
        system(cmd);
        list[count].name = "key_mgmt";
        list[count].value = "WPA_PSK";
        count++;
        list[count].name = "ieee80211w";
        list[count].value = "0";
        count++;
        snprintf(wpa_supplicant_conf, sizeof(wpa_supplicant_conf), "/nvram/wpa_supplicant-%s.conf", bstaiface);
        ret = qca_FileParamWrite(wpa_supplicant_conf, list, count);
        if (ret !=0) {
            EXTSVC_LOGE("Error writing %s file", wpa_supplicant_conf);
        }
    }

    return 0;
}

int handle_dpp_enable(bool enable)
{
    char cmd[512] = {0};
    char buf[MAX_CMD_BUFFER] = {0};
    int ret = -1;
    char wpa_supplicant_conf[64] = {0};
    struct stat sbuf;
    char bStaName[IFNAMSIZ];
    bool use_mld = false;
    MAPExt_Device_t *pMapExtDev = &MAPExt_Dev;
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;

    ret = _syscmd("syscfg get extender.sta_vap", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.sta_vap");
        return -1;
    }

    if (buf[strlen(buf)-1] == '\n') {
        buf[strlen(buf)-1] = '\0';
    }
    if (strstr(buf, "mld") != NULL) {
        use_mld = true;
    }

    strlcpy(bStaName, buf, sizeof(bStaName));
    strlcpy(BHLink->BHActiveLink, bStaName, IFNAMSIZ);
    snprintf(wpa_supplicant_conf, sizeof(wpa_supplicant_conf), "/nvram/wpa_supplicant-%s.conf", BHLink->BHActiveLink);

    EXTSVC_LOGI("Bsta Conf %s", wpa_supplicant_conf);
    snprintf(cmd, sizeof(cmd), "pidof wpa_supplicant");
    ret = _syscmd(cmd, buf, sizeof(buf));
    if((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("%s wp_supplicant is not running ", __func__);
    }

    if (atoi(buf) > 0) {
        EXTSVC_LOGI("Bsta Conf %s", wpa_supplicant_conf);
        if (!use_mld) {
            snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s enable_network 0", BHLink->BHActiveLink, BHLink->BHActiveLink);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s -i %s reconnect", BHLink->BHActiveLink, BHLink->BHActiveLink);
            system(cmd);
        }
    } else {
        if (stat(wpa_supplicant_conf, &sbuf) == 0) {
            if (!use_mld) {
                if (enable) {
                    EXTSVC_LOGI("enable DPP configs");
                    //just a backup to ensure VAP is created.
                    snprintf(cmd, sizeof(cmd), "iw phy mld-phy0 interface add %s type managed radio_iface wifi1", BHLink->BHActiveLink);
                    system(cmd);
                    snprintf(cmd, sizeof(cmd), "wlanconfig %s create wlandev wifi1 wlanmode sta nosbeacon -cfg80211", BHLink->BHActiveLink);
                    system(cmd);
                    snprintf(cmd, sizeof(cmd), "cfg80211tool %s wds 1", BHLink->BHActiveLink);
                    system(cmd);
                    snprintf(cmd, sizeof(cmd), "ifconfig %s up", BHLink->BHActiveLink);
                    system(cmd);
                    handle_dpp_configs(enable, BHLink->BHActiveLink);
                    snprintf(cmd, sizeof(cmd), "wpa_supplicant -g /var/run/wpa_supplicantglobal -B -P /var/run/wpa_supplicant-global.pid");
                    system(cmd);
                    snprintf(cmd, sizeof(cmd), "wpa_cli -g /var/run/wpa_supplicantglobal interface_add %s %s nl80211 /var/run/wpa_supplicant-%s brlan0; sleep 1;",
                            BHLink->BHActiveLink, wpa_supplicant_conf, BHLink->BHActiveLink);
                    system(cmd);
                } else if (!enable) {
                    EXTSVC_LOGI("disable DPP configs");
                    handle_dpp_configs(enable, BHLink->BHActiveLink);
                }
            } else {
                if (create_mld_bsta(pMapExtDev, false) != 0) {
                    EXTSVC_LOGE("Error creating MLD Backhaul STA");
                }
            }
            snprintf(cmd, sizeof(cmd), "wpa_cli -i %s -p /var/run/wpa_supplicant-%s -a /usr/ccsp/ccsp-extender/dpp-supplicant-action.sh -B &",
                    BHLink->BHActiveLink, BHLink->BHActiveLink);
            system(cmd);
            if (PlatformGetMultiApDPPKeys(DPPConfig->DPPBootStrappingPvtKey)) {
                EXTSVC_LOGE("Failed reading DPP Key ");
                return -1;
            }
            EXTSVC_LOGI("DPPBootStrappingPvtKey:%s ", DPPConfig->DPPBootStrappingPvtKey);
            snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s dpp_bootstrap_gen type=qrcode key=%s", BHLink->BHActiveLink, 
                    DPPConfig->DPPBootStrappingPvtKey);
            system(cmd);

            snprintf(cmd, sizeof(cmd), "wpa_cli -p /var/run/wpa_supplicant-%s dpp_bootstrap_get_uri 1 | grep DPP", BHLink->BHActiveLink);
            ret = _syscmd(cmd, buf, sizeof(buf));
            if ((ret != 0) || (strlen(buf) == 0)) {
                EXTSVC_LOGE("Failed getting DPPURI");
                return -1;
            }

            if (buf[strlen(buf)-1] == '\n') {
                buf[strlen(buf)] = '\0';
            }
            strlcpy(DPPConfig->DPPBootStrappingURI, buf, strlen(buf));
            EXTSVC_LOGI("DPPBootStrappingURI:%s ", DPPConfig->DPPBootStrappingURI);
            snprintf(cmd, sizeof(cmd), "syscfg set extender.DPPBootStrappingURI '%s'", DPPConfig->DPPBootStrappingURI);
            system(cmd);
            snprintf(cmd, sizeof(cmd), "syscfg commit");
            system(cmd);
            dpp_chirp_enable(1, BHLink->BHActiveLink);

            EXTSVC_LOGI("signal to wpa_ctrl thread Bsta:%s ", BHLink->BHActiveLink);
            pthread_mutex_lock(&BstaLink->wpa_ctrl_mutex);
            pthread_cond_signal(&BstaLink->wpa_ctrl_cond);
            pthread_mutex_unlock(&BstaLink->wpa_ctrl_mutex);
        } else  {
            EXTSVC_LOGI("No supplicant conf found.. ");
        }
    }

    return 0;
}

int MAPExt_Enable_DPPOnboarding(MAPExt_Device_t* pMapExtDev) 
{
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;
    int ret = -1;
    char buf[MAX_CMD_BUFFER] = {0};

    ret = _syscmd("syscfg get extender.DPPOnboarded", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.DPPOnboarded state");
        return -1;
    }

    if (atoi(buf) == 1 && DPPConfig->DPPEnable) {
        EXTSVC_LOGE("DPPEnable:%d already onboarded..", DPPConfig->DPPEnable);
    } else if (DPPConfig->DPPEnable) {
        handle_dpp_enable(DPPConfig->DPPEnable);
        EXTSVC_LOGE("DPPEnable:%d try dpp onboarding..", DPPConfig->DPPEnable);
    } else {
        EXTSVC_LOGE("DPPEnable:%d dpp onboarding is disabled..", DPPConfig->DPPEnable);
    }
    return 0;
}

int MAPExt_PushDPPConfig(MAPExt_BackhaulStaDPP_Config_t *NewDPPConfig)
{
    MAPExt_Device_t* pMapExtDev = &MAPExt_Dev;
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;
    char cmd[MAX_CMD_BUFFER] = {0};
    char buf[MAX_CMD_BUFFER] = {0};
    int onboardingState = -1, ret = -1;

    ret = _syscmd("syscfg get extender.DPPOnboarded", buf, sizeof(buf));
    if ((ret != 0) || (strlen(buf) == 0)) {
        EXTSVC_LOGE("Failed getting extender.DPPOnboarded state");
        return -1;
    }
    onboardingState = atoi(buf);

    if (DPPConfig->DPPChirpEnable != NewDPPConfig->DPPChirpEnable) {
        //handle_dpp_enable(NewDPPConfig->DPPChirpEnable);
		dpp_chirp_enable(NewDPPConfig->DPPChirpEnable, BHLink->BHActiveLink);
        snprintf(cmd, sizeof(cmd), "syscfg set extender.DPPChirpEnable %d", NewDPPConfig->DPPChirpEnable);
        system(cmd);
        DPPConfig->DPPChirpEnable = NewDPPConfig->DPPChirpEnable;
        EXTSVC_LOGE("DPPChirpEnable:%d", NewDPPConfig->DPPChirpEnable);
        return 0;
    }

    if ((DPPConfig->DPPEnable != NewDPPConfig->DPPEnable) || (DPPConfig->DPPEnable && !onboardingState)) {
        handle_dpp_enable(NewDPPConfig->DPPEnable);
        snprintf(cmd, sizeof(cmd), "syscfg set extender.DPPOnboardingEnable %d", NewDPPConfig->DPPEnable);
        system(cmd);
        DPPConfig->DPPEnable = NewDPPConfig->DPPEnable;
        EXTSVC_LOGE("DPPEnable:%d", NewDPPConfig->DPPEnable);
        return 0;
    }
    return 0;
}

int MAPExt_backhaul_sta_init(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;

    if (MAPExt_backhaulSta_config_init(BstaLink) != 0) {
        EXTSVC_LOGE("Error Initializing Ping Thread.");
        return -1;
    }

    if (MAPExt_backhaulSta_wpa_ctrl_events_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Ping Thread.");
        return -1;
    }

    return 0;
}

int MAPExt_backhaul_init(MAPExt_Device_t* pMapExtDev)
{
    if (MAPExt_backhaul_sta_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Backhaul STA");
        return -1;
    }

    return 0;
}

int MAPExt_pinger_init(MAPExt_Device_t* pMapExtDev)
{
    pthread_t tid;
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pMapExtDev->Data.ping_queue = queue_init();
    pMapExtDev->Data.run_pinger = true;

    pthread_create(&tid, &attr, MAPExt_ping_thread, (void *)pMapExtDev);
    return 0;
}

void sm_queue_push(MAPExt_Device_t* pMapExtDev, MAPExt_Event_t*  event)
{
    pthread_mutex_lock(&pMapExtDev->Data.event_lock);
    queue_push(pMapExtDev->Data.event_queue, event);
    pthread_cond_signal(&pMapExtDev->Data.event_cond);
    pthread_mutex_unlock(&pMapExtDev->Data.event_lock);
}

int MAPService_run(MAPExt_Device_t* pMapExtDev)
{
    MAPExt_Event_t* event = (MAPExt_Event_t*)calloc(1, sizeof(MAPExt_Event_t));
    event->type = EVENT_START;
    sm_queue_push(pMapExtDev, event);

    return 0;
}

MAPExt_Device_t* MAPServiceInit()
{
    MAPExt_Device_t* pMapExtDev = &MAPExt_Dev;

    if (MAPExt_config_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error reading MAP Extender configurations.");
        return NULL;
    }

    if (map_nl80211_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error initializing NL80211.");
        return NULL;
    }

    if (MAPExt_pinger_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Ping Thread.");
        return NULL;
    }

    if (MAPExt_backhaul_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Ping Thread.");
        return NULL;
    }

    if (MAPExt_state_machine_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing state machine.");
        return NULL;
    }

    if (MAPExt_getInterfaceList(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error getting Interface List.");
        return NULL;
    }

    if (MAPExt_network_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Network.");
        return NULL;
    }

    if (MAPExt_platform_init(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error Initializing Platform.");
        return NULL;
    }

    if (MAPExt_mesh_sock_init() != 0) {
        EXTSVC_LOGE("Error Initializing mesh Socket.");
        return NULL;
    }

    if (MAPExt_set_initial_state(pMapExtDev) != 0) {
        EXTSVC_LOGE("Error setting Initial state.");
        return NULL;
    }

    if (MAPExt_Enable_DPPOnboarding(pMapExtDev) !=0) {
        EXTSVC_LOGE("Error checking DPP onboarding");
        return NULL;
    } 

    MAPService_run(pMapExtDev);

    return pMapExtDev;
}
