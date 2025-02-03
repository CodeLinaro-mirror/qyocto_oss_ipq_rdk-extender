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

MAPExt_Device_t MAPExt_Dev;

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
        EXTSVC_LOGE("Failed to parse JSON data from %s\n", MAPEXT_CONFIG_FILE);
        free(json_buf);
        goto set_default_map_ext_config;
    }

    cJSON *configs = cJSON_GetObjectItem(root, "MAP_Ext_Configs");
    if (configs == NULL || !cJSON_IsObject(configs)){
        EXTSVC_LOGE("Invalid JSON format in %s\n", MAPEXT_CONFIG_FILE);
        cJSON_Delete(root);
        free(json_buf);
        goto set_default_map_ext_config;
    }

    cJSON *dhcpLeaseTimeOut = cJSON_GetObjectItem(configs, "DHCPLeaseTimeout");
    if (dhcpLeaseTimeOut && cJSON_IsNumber(dhcpLeaseTimeOut)) {
        EXTSVC_LOGI("DHCPLeaseTimeout is set to: %d seconds.", dhcpLeaseTimeOut->valueint);
        pConf->DHCPLeaseTimeout = dhcpLeaseTimeOut->valueint;
    } else {
        EXTSVC_LOGW("Setting Default value for DHCPLeaseTimeout: %d", DEFAULT_DHCP_LEASE_TIMEOUT);
        pConf->DHCPLeaseTimeout = DEFAULT_DHCP_LEASE_TIMEOUT;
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

    cJSON *ping_config = cJSON_GetObjectItem(configs, "ping_config");

    if (ping_config && cJSON_IsObject(ping_config)) {
        cJSON *timeout = cJSON_GetObjectItem(ping_config, "timeout");
        if (timeout && cJSON_IsNumber(timeout)) {
            EXTSVC_LOGI("ping_config.timeout is set to: %d seconds.", timeout->valueint);
            pConf->pingConfig.timeout = timeout->valueint;
        } else {
            EXTSVC_LOGW("Setting Default value for ping_config.timeout: %d", DEFAULT_PING_TIMEOUT);
            pConf->pingConfig.timeout = DEFAULT_PING_TIMEOUT;
        }

        cJSON *retry_limit = cJSON_GetObjectItem(ping_config, "retry_limit");
        if (retry_limit && cJSON_IsNumber(retry_limit)) {
            EXTSVC_LOGI("ping_config.retry_limit is set to: %d times.", retry_limit->valueint);
            pConf->pingConfig.retry_limit = retry_limit->valueint;
        } else {
            EXTSVC_LOGW("Setting Default value for ping_config.retry_limit: %d", DEFAULT_PING_RETRY_COUNT);
            pConf->pingConfig.retry_limit = DEFAULT_PING_RETRY_COUNT;
        }
    } else {
        EXTSVC_LOGW("Setting Default value for ping_config");
        pConf->pingConfig.timeout = DEFAULT_PING_TIMEOUT;
        pConf->pingConfig.retry_limit = DEFAULT_PING_RETRY_COUNT;
    }

    free(json_buf);
    cJSON_Delete(root);
    return 0;

set_default_map_ext_config:
    EXTSVC_LOGI("Using default values for MAP Extender configuration parameters.");
    pConf->DHCPLeaseTimeout = DEFAULT_DHCP_LEASE_TIMEOUT;
    pConf->wifiBStaAssocRetryCount = DEFAULT_WIFI_BSTA_ASSOC_RETRY_COUNT;
    strlcpy(pConf->PrimaryBridge, DEFAULT_PRIMARY_BRIDGE, sizeof(pConf->PrimaryBridge));
    pConf->pingConfig.timeout = DEFAULT_PING_TIMEOUT;
    pConf->pingConfig.retry_limit = DEFAULT_PING_RETRY_COUNT;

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
    EXTSVC_LOGI("ETH BH Start Ping Success %s <-> %s : %s", pMapExtDev->Data.primaryBridgeIp, pMapExtDev->Data.gatewayIp, event->u.ifname);
    pMapExtDev->Data.state = STATE_PING_ETH_BH_SUCCESS;
    pMapExtDev->Data.BHLinkInfo.GWReachable = true;
    strlcpy(pMapExtDev->Data.BHLinkInfo.BHActiveLink, event->u.ifname, IFNAMSIZ);
    free(event);
    MAPExt_platform_PING_ETH_BH_SUCCESS(pMapExtDev);
}

void handle_eth_bh_start_ping_failure(MAPExt_Device_t* pMapExtDev, MAPExt_Event_t* event)
{
    EXTSVC_LOGE("ETH BH Start Ping Failure %s", pMapExtDev->Data.gatewayIp);
    pMapExtDev->Data.state = STATE_PING_ETH_BH_FAILED;
    free(event);
    MAPExt_platform_PING_ETH_BH_FAILED(pMapExtDev);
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
                default:
            }
            break;

        case EVENT_PING_FAILURE:
            switch(currentState) {
                case STATE_PING_ETH_BH_START:
                    handle_eth_bh_start_ping_failure(pMapExtDev, event);
                    break;
                default:
            }
            break;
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

    // send another event to check for DHCP leases if the count is less than 5
    if (pMapExtDev->Data.DHCP_lease_check_cnt <= MAX_DHCP_LEASE_CHECK_CNT) {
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
        ping_ele->timeout_sec = pMapExtDev->Conf.pingConfig.timeout;
        ping_ele->retry_cnt = pMapExtDev->Conf.pingConfig.retry_limit;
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

        case STATE_PING_ETH_BH_START:
        case STATE_PING_ETH_BH_SUCCESS:
            handle_timeout_eth_bh_check(pMapExtDev);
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
        wait_time.tv_sec = current_time.tv_sec + STATE_MACHINE_TIMEOUT;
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
            EXTSVC_LOGI("No events for %d seconds. State : %s", STATE_MACHINE_TIMEOUT, mapExtStateToString(pMapExtDev->Data.state));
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
    bool reachable = false;
    MAPExt_Event_t *ping_event;
    ping_ele_t *ping_ele;

    pthread_mutex_init(&pMapExtDev->Data.ping_lock, NULL);
    pthread_cond_init(&pMapExtDev->Data.ping_cond, NULL);

    pthread_mutex_lock(&pMapExtDev->Data.ping_lock);
    while (pMapExtDev->Data.run_pinger) {
        EXTSVC_LOGI("Waiting for ping queue");
        pthread_cond_wait(&pMapExtDev->Data.ping_cond, &pMapExtDev->Data.ping_lock);
        EXTSVC_LOGI("ping queue signalled %d", queue_count(pMapExtDev->Data.ping_queue));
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

            if(reachable) {
                EXTSVC_LOGI("PING %s from %s Successful on Interface %s", pMapExtDev->Data.gatewayIp,
                    pMapExtDev->Data.primaryBridgeIp, ping_ele->ifname);
                break;
            } else {
                EXTSVC_LOGE("PING %s from %s Failed on Interface %s", pMapExtDev->Data.gatewayIp,
                    pMapExtDev->Data.primaryBridgeIp, ping_ele->ifname);
                free(ping_ele);
                ping_ele = NULL;
            }
        }
        EXTSVC_LOGI("ping queue processed reachable:%d", reachable);
        ping_event = (MAPExt_Event_t*) calloc(1, sizeof(MAPExt_Event_t));
        if (ping_event == NULL) {
            EXTSVC_LOGE("Error allocating memory for ping event");
            queue_clear(pMapExtDev->Data.ping_queue);
            continue;
        }

        if(reachable) {
            ping_event->type = EVENT_PING_SUCCESS;
            strlcpy(ping_event->u.ifname, ping_ele->ifname, IFNAMSIZ);
            free(ping_ele);
            ping_ele = NULL;
        } else {
            ping_event->type = EVENT_PING_FAILURE;
        }

        queue_clear(pMapExtDev->Data.ping_queue);
        sm_queue_push(pMapExtDev, ping_event);
    }

    return NULL;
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
    }

    MAPService_run(pMapExtDev);

    return pMapExtDev;
}

