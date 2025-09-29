/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "extender_services.h"
#include "map_logger.h"
#include "nl80211_utils.h"
#include "mesh_ext_platform.h"
#include "mapext_utils.h"

typedef struct {
    char vlan_iface_name[IFNAMSIZ];
    int vlan_id;
    char iface_name[IFNAMSIZ];
} vlan_info_t;

int RADIO_VAPS_2G[] = {0,2,4,6,8,10,12,14,24,26,28,30,32,34,36,38,48};
int RADIO_VAPS_5G[] = {1,3,5,7,9,11,13,15,25,27,29,31,33,35,37,39,49};
int RADIO_VAPS_6G[] = {16,17,18,19,20,21,22,23,40,41,42,43,44,45,46,47,50};
extern MAPExt_Device_t MAPExt_Dev;

/* Will be used once we bring in the cloning functionality to this file
static int get_qca_radio_idx_from_rdk_vap_idx(MAPExt_Device_t* pMapExtDev, int vap_idx)
{
    int i;
    int radio_idx = -1;

    for (i = 0; i < ARRAY_SZ(RADIO_VAPS_2G); i++) {
        if (vap_idx == RADIO_VAPS_2G[i]) {
            if (sscanf(pMapExtDev->platformPriv.radio_2g_ifname, "wifi%d", &radio_idx) != 1) {
                return -1;
            }
            PLT_LOGI("ap index %d is for radio %d", vap_idx, radio_idx);
            return radio_idx;
        }
    }

    for (i = 0; i < ARRAY_SZ(RADIO_VAPS_5G); i++) {
        if (vap_idx == RADIO_VAPS_5G[i]) {
            if (sscanf(pMapExtDev->platformPriv.radio_5g_ifname, "wifi%d", &radio_idx) != 1) {
                return -1;
            }
            PLT_LOGI("ap index %d is for radio %d", vap_idx, radio_idx);
            return radio_idx;
        }
    }

    for (i = 0; i < ARRAY_SZ(RADIO_VAPS_6G); i++) {
        if (vap_idx == RADIO_VAPS_6G[i]) {
            if (sscanf(pMapExtDev->platformPriv.radio_6g_ifname, "wifi%d", &radio_idx) != 1) {
                return -1;
            }
            PLT_LOGI("ap index %d is for radio %d", vap_idx, radio_idx);
            return radio_idx;
        }
    }

    return -1;
}
*/

#define WIRELESS_SECTION "wireless."
#define IFNAME_STR WIRELESS_SECTION"%s"

int MAPExt_platform_getPrimaryVlan(int *vlan)
{
    char buf[IFNAMSIZ] = {0};
    char cmd[MAX_CMD_BUFFER] = {0}, BHifname[IFNAMSIZ] = {0};
    int ret = -1;

    snprintf(cmd, sizeof(cmd), "syscfg show | awk '/MapBSSType=72/'");
    ret = _syscmd(cmd, buf, sizeof(buf));
    if((ret != 0) || (strlen(buf) == 0)) {
        PLT_LOGE("%s failed \n", __func__);
        return ret;
    }

    sscanf(buf, IFNAME_STR, BHifname);
    BHifname[strlen(BHifname) -1] = '\0';
    snprintf(cmd, sizeof(cmd), "syscfg get wireless.%s.map8021qvlan", BHifname);
    ret = _syscmd(cmd, buf, sizeof(buf));
    if((ret != 0) || (strlen(buf) == 0)) {
        PLT_LOGE("%s failed \n", __func__);
        return ret;
    }

    *vlan = (int)strtol(buf, (char **)NULL, 10);
    return 0;
}

int MAPExt_platform_PING_VIA_ETH_BH_START(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_ETH_BH_SUCCESS(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_ETH_BH_FAILED(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_VIA_WIFI_BH_SUCCESS(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int MAPExt_platform_PING_VIA_WIFI_BH_FAILED(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int8_t MAPExt_platformSetRadioDefaults(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    return 0;
}

int PlatformGetMultiApDPPKeys(char *DPPBootStrappingURI)
{
    //temporarily read from system DB, till we get the actual flash raw partition offset
    //SW integrator need to update this api accordingly
    char buf[256] = {0};
    int ret = -1;

    MAPExt_Device_t* pMapExtDev = &MAPExt_Dev;
    MAPExt_BackhaulLinkData_t *BHLink = (MAPExt_BackhaulLinkData_t *)&pMapExtDev->Data.BHLinkInfo;
    MAPExt_BackhaulStaData_t *BstaLink = (MAPExt_BackhaulStaData_t *)&BHLink->BstaLink;
    MAPExt_BackhaulStaDPP_Config_t *DPPConfig = (MAPExt_BackhaulStaDPP_Config_t *)&BstaLink->DPPConfig;

    ret = _syscmd("syscfg get extender.DPPBootStrappingPvtKey", buf, sizeof(buf));
    if((ret != 0) || (strlen(buf) == 0)) {
        PLT_LOGE("%s failed \n", __func__);
        return ret;
    }
    strlcpy(DPPBootStrappingURI, buf, sizeof(DPPConfig->DPPBootStrappingURI));
    return 0;
}

static int get_radio_ifname(MAPExt_Device_t* pMapExtDev)
{
    int i;
    char radio_path[MAX_CMD_BUFFER];
    FILE* fp;
    char radio_band[32];
    char radio_ifname[32];

    for (i=0 ; i < pMapExtDev->Conf.NumRadios; i++) {
        snprintf(radio_path, sizeof(radio_path), "/sys/class/net/wifi%d/supported_bands", i);
        snprintf(radio_ifname, sizeof(radio_ifname), "wifi%d", i);
        if (access(radio_path, F_OK) == 0) {
            PLT_LOGI("Found Radio wifi%d", i);
            fp = fopen(radio_path, "r");
            if (fp == NULL) {
                PLT_LOGE("Error Opening File %s", radio_path);
                return -1;
            }
            if (fscanf(fp, "%s", radio_band) != 1) {
                PLT_LOGE("Error Reading Band from File %s", radio_path);
            } else {
                PLT_LOGI("Band of %s is %s", radio_ifname, radio_band);
            }
            fclose(fp);
            if (strstr(radio_band, "2GHz") != NULL) {
                strlcpy(pMapExtDev->platformPriv.radio_2g_ifname, radio_ifname, sizeof(pMapExtDev->platformPriv.radio_2g_ifname));
            } else if (strstr(radio_band, "5GHz") != NULL) {
                strlcpy(pMapExtDev->platformPriv.radio_5g_ifname, radio_ifname, sizeof(pMapExtDev->platformPriv.radio_5g_ifname));
            } else if (strstr(radio_band, "6GHz") != NULL) {
                strlcpy(pMapExtDev->platformPriv.radio_6g_ifname, radio_ifname, sizeof(pMapExtDev->platformPriv.radio_6g_ifname));
            }
        } else {
            PLT_LOGE("%s not created yet!", radio_ifname);
            return -1;
        }
    }

    return 0;
}

void qca_mapAgentRestart()
{
   MAPExt_Device_t* pMapExtDev = &MAPExt_Dev;

   if (pMapExtDev->Data.state == STATE_PING_WIFI_BH_SUCCESS ||
           pMapExtDev->Data.state == STATE_PING_ETH_BH_SUCCESS) {
       if ( system("systemctl restart qca-wsplcd ") != 0 ) {
           PLT_LOGE("ERROR restarting qca-wsplcd");
       } else {
           PLT_LOGI("qca-wsplcd restarted");
       }

       if (system("systemctl restart qca-ezmesh ") != 0) {
           PLT_LOGE("ERROR restarting qca-ezmesh");
       } else {
           PLT_LOGI("qca-ezmesh restarted");
       }
   } else {
           PLT_LOGI("Backhaul is not reachable, so do not restart ezmesh");
   }
   return ;
}

void *MultiAP_Controller_pipe_event(void *arg)
{
    char buff[256];
    int rc = -1, len;
    fd_set ReadFd;
    MAPExt_Device_t *pMapExtDev = (MAPExt_Device_t *)arg;
    int Fd = pMapExtDev->platformPriv.mesh_pipe_fd;

    pMapExtDev = (MAPExt_Device_t *)arg;
    while (1) {
        memset(buff, 0, sizeof(buff));
        FD_ZERO(&ReadFd);
        FD_SET(Fd, &ReadFd);
        rc = select(Fd+1, &ReadFd, NULL, NULL, NULL);
        if (rc < 0) {
            PLT_LOGE("PIPE select error");
            return NULL;
        }

        if (FD_ISSET(Fd, &ReadFd)) {
            len = read(Fd, buff, sizeof(buff) - 1);
            if (len < 0) {
                PLT_LOGE("PIPE read error");
                return NULL;
            }
            PLT_LOGI("Received event on PIPE : %s",buff);
            if (strncmp(buff, "restart_qca_ezmesh_agent", strlen("restart_qca_ezmesh_agent"))==0) {
                pMapExtDev->Data.onboarding_status = MAPEXT_ONBOARDING;
                qca_mapAgentRestart();
            } else if (strncmp(buff, "send_oper_chan_report", strlen("send_oper_chan_report")) == 0 ) {
                pMapExtDev->Data.onboarding_status = MAPEXT_ONBOARDED;
            } else {
                PLT_LOGE("Unknown command received on PIPE %s", buff);
            }
        }
    }
    return NULL;
}

int platform_mesh_pipe_listener_init(MAPExt_Device_t* pMapExtDev) {
    pthread_t tid;
    pthread_attr_t attr;
    struct stat statbuf;
    char namePipe[128];
    int ret;

    pMapExtDev->Data.onboarding_status = MAPEXT_NOT_ONBOARDED;
    memset(&statbuf, 0, sizeof(statbuf));
    snprintf(namePipe, sizeof(namePipe), MESH_PIPE);
    if (stat(namePipe, &statbuf) != 0 || !S_ISFIFO(statbuf.st_mode)) {
        unlink(namePipe);
        ret = mkfifo(namePipe, 0666);
        if ((ret == -1) && (ret != EEXIST)) {
            PLT_LOGE("Unable to create pipe file.");
            return -1;
        }
    }

    pMapExtDev->platformPriv.mesh_pipe_fd = open(namePipe, O_RDWR);
    if (pMapExtDev->platformPriv.mesh_pipe_fd == -1) {
        PLT_LOGE("Unable to open pipe file.");
        return -1;
    }

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    pthread_create(&tid, &attr, MultiAP_Controller_pipe_event, pMapExtDev);
    return 0;
}

static int set_default_radio_config(MAPExt_Device_t* pMapExtDev)
{
    (void)pMapExtDev;
    char cmd[MAX_CMD_BUFFER];
    char buf[MAX_RES_BUFFER];

    for (int i = 0; i < MAX_RADIOS; i++) {
        snprintf(cmd, sizeof(cmd), "cfg80211tool wifi%d no_vlan 1", i);
        _syscmd(cmd, buf, sizeof(buf));
    }

    return 0;
}

static int platform_get_interface_vlans(char *iface, vlan_info_t *out, int *out_sz, int buf_sz)
{
    int itr = 0;
    char line[256];
    char iface_name[32], vlan_iface_name[32];
    int vlan_id;
    FILE *vlan_fp = NULL;

    vlan_fp = fopen("/proc/net/vlan/config", "r");
    if (vlan_fp == NULL)
    {
        PLT_LOGE("Error opening /proc/net/vlan/config");
        return -1;
    }

    // Skip the first line (header)
    if (fgets(line, sizeof(line), vlan_fp) == NULL) {
        PLT_LOGE("Error reading header from /proc/net/vlan/config");
    }
    while (fgets(line, sizeof(line), vlan_fp) != NULL) {
        if (sscanf(line, "%s | %d | %s", vlan_iface_name, &vlan_id, iface_name) == 3) {
            PLT_LOGI("VLAN Interface: %s, VLAN ID: %d, Interface: %s",
                vlan_iface_name, vlan_id, iface_name);
            if(strcmp(iface, iface_name) == 0) {
                PLT_LOGI("Matched with iface name %s", iface);
                strlcpy(out[itr].vlan_iface_name, vlan_iface_name, sizeof(out[itr].vlan_iface_name));
                out[itr].vlan_id = vlan_id;
                strlcpy(out[itr].iface_name, iface_name, sizeof(out[itr].iface_name));
                itr++;
            }
            if(itr >= buf_sz)
                break;
        }
    }
    fclose(vlan_fp);
    *out_sz = itr;

    return 0;
}

static bool platform_isVlan(char* iface)
{
    FILE *vlan_fp;
    char line[256];
    char vlan_iface_name[32];
    int vlan_id;
    char base_iface[32];
    bool ret = false;

    vlan_fp = fopen("/proc/net/vlan/config", "r");
    if (vlan_fp == NULL) {
        PLT_LOGE("Error opening /proc/net/vlan/config");
        return 0;
    }
    // Skip the first line (header)
    if (fgets(line, sizeof(line), vlan_fp) == NULL) {
        PLT_LOGE("Error reading header from /proc/net/vlan/config");
        fclose(vlan_fp);
        return false;
    }

    while (fgets(line, sizeof(line), vlan_fp) != NULL) {
        if (sscanf(line, "%s | %d | %s", vlan_iface_name, &vlan_id, base_iface) == 3) {
            if (strcmp(iface, vlan_iface_name) == 0) {
                ret = true;
                break;
            }
        }
    }
    fclose(vlan_fp);

    return ret;
}

static int platform_get_iface_master(char* iface, char* master, int sz)
{
    // Get the bridge to which iface is enslaved
    char master_path[512];
    int len;
    char *base_name;

    snprintf(master_path, sizeof(master_path), "/sys/class/net/%s/master", iface);
    if(access(master_path, F_OK) != 0)
    {
        PLT_LOGE("%s does not exist", iface);
        return -1;
    }

    len = readlink(master_path, master, sz - 1);
    if (len == -1) {
        PLT_LOGE("Error reading symlink %s", master_path);
        return -1;
    }
    master[len] = '\0';

    PLT_LOGI("Master of %s is %s", iface, master);

    // Extract the master interface name from the path
    base_name = strrchr(master, '/');
    if (base_name) {
        memmove(master, base_name + 1, strlen(base_name));
    }

    PLT_LOGI("Base Name is %s", master);

    return 0;
}

static int qca_handle_wds_sta_iface(struct ifinfomsg *ifi)
{
    char wds_ifname[IFNAMSIZ + 1];
    char parent_ifname[IFNAMSIZ + 1];
    char master_bridge[IFNAMSIZ + 1] = {0};
    char cmd[MAX_CMD_BUFFER];
    char buf[MAX_RES_BUFFER] = {0};
    char buf2[MAX_RES_BUFFER] = {0};
    char *pos = NULL;
    vlan_info_t vlan_info_list[8] = {0};
    int ret;
    int vlans_sz = 0;
    int i;
    char *line;
    int backhaul_mld = 0;
    char *rest;

    if((if_indextoname (ifi->ifi_index, (char*)wds_ifname) != NULL)) {
        PLT_LOGI("Event for ifname:%s type:%d flags:%d change_mask:%d",
            wds_ifname, ifi->ifi_type, ifi->ifi_flags, ifi->ifi_change );
    } else {
        PLT_LOGE("if_indextoname Failed for sysindex:%d ", ifi->ifi_index );
        return -1;
    }
    strlcpy(parent_ifname, wds_ifname, sizeof(parent_ifname));
    pos = strstr(parent_ifname, ".sta");
    if(!pos) {
        PLT_LOGD(" %s is not WDS STA Interface ", wds_ifname );
        return 0;
    }
    *pos = '\0';

    if(platform_isVlan(wds_ifname)) {
        PLT_LOGI(" %s is a VLAN Interface. No need for WDS STA handling", wds_ifname );
        return 0;
    }

    if(!(ifi->ifi_change & IFF_UP)) {
        PLT_LOGD(" IFF_UP flag is not changed for %s", wds_ifname );
        return 0;
    }
    PLT_LOGI(" IFF_UP flag for %s is changed to %s", wds_ifname, (ifi->ifi_flags & IFF_UP)? "UP" : "DOWN" );
    if(!(ifi->ifi_flags & IFF_UP)) {
        PLT_LOGD(" %s went DOWN", wds_ifname );
        return 0;
    }

    if (strncmp(parent_ifname, "mld", strlen("mld")) == 0) {
        snprintf(cmd, sizeof(cmd), "syscfg show | grep MapBSSType=72 | cut -d . -f 2");
        memset(buf, 0, sizeof(buf));
        ret = _syscmd(cmd, buf, sizeof(buf));
        if ((ret != 0) && (strlen(buf) == 0)) {
            PLT_LOGE(" Error in executing cmd %s and output buff is %s", cmd, buf);
            return -1;
        }
        PLT_LOGI(" backhaul interfaces are %s", parent_ifname, buf );
        rest = buf;
        line = strtok_r(rest, "\n", &rest);
        while(line) {
            if(strlen(line) > 0) {
                snprintf(cmd, sizeof(cmd), "syscfg get wireless.%s.mld", line);
                ret = _syscmd(cmd, buf2, sizeof(buf2));
                if ((ret != 0) && (strlen(buf2) == 0)) {
                    PLT_LOGE(" Error in executing cmd %s and output buff is %s", cmd, buf2);
                    return -1;
                }
                PLT_LOGI(" interface %s is attached to mld %s", line, buf2);
                if (strncmp(buf2, parent_ifname, strlen(parent_ifname)) == 0) {
                    PLT_LOGI(" wds sta intf on Backhaul MLD detected %s", parent_ifname);
                    backhaul_mld = 1;
                    break;
                }
            }
            line = strtok_r(rest, "\n", &rest);
        }
        if (backhaul_mld != 1) {
            PLT_LOGI("%s is not backhaul AP MLD intf. No need for wds sta handling",  parent_ifname);
            return 0;
        }
    } else if (strncmp(parent_ifname, "ath", strlen("ath")) == 0) {
        snprintf(cmd, sizeof(cmd), "syscfg get wireless.%s.network", parent_ifname);
        ret = _syscmd(cmd, buf, sizeof(buf));
        if ((ret != 0) && (strlen(buf) == 0)) {
            PLT_LOGE(" Error in executing cmd %s and output buff is %s", cmd, buf);
            return -1;
        }
        PLT_LOGI("wireless.%s.network = %s", parent_ifname, buf );

        if (strncmp(buf, "backhaul", 8) != 0) {
            PLT_LOGI("WDS STA on FrontHaul doesn't require VLAN tagging");
            return 0;
        }
    } else {
        PLT_LOGE("Invalid parent interface %s", parent_ifname);
        return -1;
    }

   // Get all VLANs created for backhaul interface from /proc/net/vlan/config
    ret = platform_get_interface_vlans(parent_ifname, vlan_info_list, &vlans_sz, sizeof(vlan_info_list)/ sizeof(vlan_info_list[0]));
    if (ret != 0) {
        PLT_LOGE(" Error reading vlans for %s", parent_ifname);
        return -1;
    }

   // Create the same VLANs for WDS interface and add to the respective bridge
   for(i=0; i<vlans_sz; i++) {
        snprintf(cmd, sizeof(cmd), "ip link add link %s name %s.%d type vlan id %d;"
            "ip link set up %s.%d", wds_ifname, wds_ifname, vlan_info_list[i].vlan_id, vlan_info_list[i].vlan_id,
            wds_ifname, vlan_info_list[i].vlan_id);
        ret = _syscmd(cmd, buf, sizeof(buf));
        if (ret != 0) {
            PLT_LOGE(" Error creating vlan interface %s.%d",
                wds_ifname, vlan_info_list[i].vlan_id);
            continue;
        }
        PLT_LOGI(" Created vlan interface %s.%d",
            wds_ifname, vlan_info_list[i].vlan_id);

        // Add newly created VLAN interfaces to the corresponding bridges
        if(platform_get_iface_master(vlan_info_list[i].vlan_iface_name, master_bridge, sizeof(master_bridge)) != 0) {
            PLT_LOGE(" Error getting master bridge for %s", __func__,
                __LINE__, vlan_info_list[i].vlan_iface_name);
            continue;
        }
        PLT_LOGI(" Master Bridge for %s is %s",
            vlan_info_list[i].vlan_iface_name, master_bridge);

        snprintf(cmd, sizeof(cmd), "ip link set dev %s.%d master %s", wds_ifname, vlan_info_list[i].vlan_id, master_bridge);
        ret = _syscmd(cmd, buf, sizeof(buf));
        if (ret != 0) {
            PLT_LOGE(" Error adding %s.%d to bridge %s",
                wds_ifname, vlan_info_list[i].vlan_id, master_bridge);
            continue;
        }
        PLT_LOGI("Added %s.%d to bridge %s",
            wds_ifname, vlan_info_list[i].vlan_id, master_bridge);

        PLT_LOGI("delete %s from bridge %s", wds_ifname, master_bridge);
        snprintf(cmd, sizeof(cmd), "brctl delif %s %s", master_bridge, wds_ifname);
        ret = _syscmd(cmd, buf, sizeof(buf));
        if (ret != 0) {
            PLT_LOGE(" Error deleting %s from bridge %s", wds_ifname, master_bridge);
        } else {
            PLT_LOGI("Deleted %s from bridge %s", wds_ifname, master_bridge);
        }
   }

   return 0;
}

static void handle_rtm_newlink(struct nlmsghdr *hdr)
{
    struct ifinfomsg *ifi = NLMSG_DATA(hdr);

    if (hdr->nlmsg_type!= RTM_NEWLINK)
        return;
    qca_handle_wds_sta_iface(ifi);
}

static void handle_netlink_events(MAPExt_Device_t* pMapExtDev)
{
    char buff[8192] = {0};
    struct nlmsghdr *nlhdr;
    int max_events = 10, left;
    socklen_t fromlen;
    struct sockaddr_nl from;

try_again:
    fromlen = sizeof(from);
    left = recvfrom(pMapExtDev->platformPriv.nl_sock_fd, buff, sizeof(buff), MSG_DONTWAIT,
        (struct sockaddr *) &from, &fromlen);

    if (left < 0) {
        if (errno != EINTR && errno != EAGAIN) {
            PLT_LOGE("Netlink Recieve Error");
            return;
        }
    }

    nlhdr = (struct nlmsghdr *)buff;

    while (NLMSG_OK(nlhdr, left)) {
        switch(nlhdr->nlmsg_type) {
            case RTM_NEWLINK:
                handle_rtm_newlink(nlhdr);
                break;
            default:
                break;
        }
        nlhdr = NLMSG_NEXT(nlhdr, left);
    }

    if (left > 0) {
        PLT_LOGE("%d extra Bytes in the end of Netlink message", left);
    }

    if (--max_events > 0) {
        /*
        * Try to receive all events in one eloop call in order to
        * limit race condition on cases where AssocInfo event, Assoc
        * event, etc.. are received more or less at the
        * same time.
        **/
        goto try_again;
    }
}

static void *nl_event_handler_thread(void *arg)
{
    MAPExt_Device_t* pMapExtDev = arg;
    fd_set readFd;
    int rc = -1;

    while (1) {
        FD_ZERO(&readFd);
        FD_SET(pMapExtDev->platformPriv.nl_sock_fd, &readFd);
        rc = select(pMapExtDev->platformPriv.nl_sock_fd + 1, &readFd, NULL, NULL, NULL);
        if (rc < 0) {
            PLT_LOGE("Netlink select error");
            continue;
        }

        if (FD_ISSET(pMapExtDev->platformPriv.nl_sock_fd, &readFd)) {
            handle_netlink_events(pMapExtDev);
        }
    }

    return NULL;
}

static int platform_nl_event_listener_init(MAPExt_Device_t* pMapExtDev)
{
    pthread_t tid;
    pMapExtDev->platformPriv.nl_sock_fd = socket (PF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
    if (pMapExtDev->platformPriv.nl_sock_fd <= 0) {
        PLT_LOGE("Failed to create Netlink Socket");
        return -1;
    }

    if (fcntl(pMapExtDev->platformPriv.nl_sock_fd, F_SETFL, fcntl(pMapExtDev->platformPriv.nl_sock_fd, F_GETFL) | O_NONBLOCK)) {
        PLT_LOGE("Failed to set Non-Blocking flag on Netlink Socket");
        close(pMapExtDev->platformPriv.nl_sock_fd);
        return -1;
    }

    memset (&pMapExtDev->platformPriv.nl_sock_addr, 0, sizeof(pMapExtDev->platformPriv.nl_sock_addr));
    pMapExtDev->platformPriv.nl_sock_addr.nl_family = AF_NETLINK;
    pMapExtDev->platformPriv.nl_sock_addr.nl_pid = 0;
    pMapExtDev->platformPriv.nl_sock_addr.nl_groups = RTMGRP_LINK;

    if (bind(pMapExtDev->platformPriv.nl_sock_fd, (struct sockaddr *)&pMapExtDev->platformPriv.nl_sock_addr,
        sizeof(pMapExtDev->platformPriv.nl_sock_addr)) <0) {
        PLT_LOGE("NL event sock bind failure");
        close(pMapExtDev->platformPriv.nl_sock_fd);
        return -1;
    }

    if ( pthread_create(&tid, NULL, nl_event_handler_thread, pMapExtDev) != 0 ) {
        PLT_LOGE("Error creating thread for nl_event_handler_thread");
        close(pMapExtDev->platformPriv.nl_sock_fd);
        return -1;
    }

    return 0;
}

int MAPExt_platform_init(MAPExt_Device_t* pMapExtDev)
{
    FILE *fp;

    PLT_LOGI("Initializing platform...");

    if (get_radio_ifname(pMapExtDev) != 0) {
        PLT_LOGE("Error retrieving radio names");
        return -1;
    }

    if (platform_mesh_pipe_listener_init(pMapExtDev) != 0) {
        PLT_LOGE("Error initializing Mesh Pipe");
        return -1;
    }

    if (set_default_radio_config(pMapExtDev) != 0) {
        PLT_LOGE("Error while setting default radio configs");
    }

    if (platform_nl_event_listener_init(pMapExtDev) != 0) {
        PLT_LOGE("Error initializing netlink route listener");
        return -1;
    }

    fp = fopen("/tmp/wifi_initialized","w+");
    if (fp == NULL) {
        PLT_LOGE("Error creating /tmp/wifi_initialized");
        return -1;
    }
    fclose(fp);

    return 0;
}

