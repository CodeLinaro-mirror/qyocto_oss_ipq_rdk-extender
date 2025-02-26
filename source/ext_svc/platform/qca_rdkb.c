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

void *MultiAP_Controller_pipe_event(void *fd)
{
    char buff[256];
    int rc = -1, len;
    fd_set ReadFd;
    int Fd = *(int *)fd;

    while (1)
    {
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
                qca_mapAgentRestart();
            } else {
                PLT_LOGE("Unknown command received on PIPE %s", buff);
            }
        }
    }
    return NULL;
}

int platform_mesh_pipe_listener_init() {
    pthread_t tid;
    pthread_attr_t attr;
    struct stat statbuf;
    char namePipe[128];
    int Fd;
    int ret;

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

    Fd = open(namePipe, O_RDWR);
    if (Fd == -1) {
        PLT_LOGE("Unable to open pipe file.");
        return -1;
    }

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    pthread_create(&tid, &attr, MultiAP_Controller_pipe_event, &Fd);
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

int MAPExt_platform_init(MAPExt_Device_t* pMapExtDev)
{
    FILE *fp;

    PLT_LOGI("Initializing platform...");

    if (get_radio_ifname(pMapExtDev) != 0) {
        PLT_LOGE("Error retrieving radio names");
        return -1;
    }

    if (platform_mesh_pipe_listener_init() != 0) {
        PLT_LOGE("Error initializing Mesh Pipe");
        return -1;
    }

    if (set_default_radio_config(pMapExtDev) != 0) {
        PLT_LOGE("Error while setting default radio configs");
    }

    fp = fopen("/tmp/wifi_initialized","w+");
    if (fp == NULL) {
        PLT_LOGE("Error creating /tmp/wifi_initialized");
        return -1;
    }
    fclose(fp);

    return 0;
}
