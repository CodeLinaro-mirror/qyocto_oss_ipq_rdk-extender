/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "nl80211_utils.h"
#include "mesh_ext_platform.h"
#include "mapext_utils.h"

#include <sys/ioctl.h>
#include <unistd.h>
#include <arpa/inet.h>

static void get_eth_links(struct nl_object *link_obj, void *arg)
{
    MAPExt_Device_t *pMAPExt_Dev = (MAPExt_Device_t *)arg;
    struct rtnl_link *link = (struct rtnl_link *)link_obj;
    const char *name = rtnl_link_get_name(link);
    MAPExt_Interface_t *new_node = NULL;
    MAPExt_Interface_t *current = NULL;

    if (strncmp(name, PLATFORM_ETHERNET_IF_PREFIX, strlen(PLATFORM_ETHERNET_IF_PREFIX)) == 0) {
        EXTSVC_LOGD("Found eth link: %s", name);
        if (pMAPExt_Dev->ethIntfList == NULL) {
            pMAPExt_Dev->ethIntfList = malloc(sizeof(MAPExt_Interface_t));
            strlcpy(pMAPExt_Dev->ethIntfList->ifname, name, IFNAMSIZ);
            pMAPExt_Dev->ethIntfList->flags = rtnl_link_get_flags(link);
            pMAPExt_Dev->ethIntfList->next = NULL;
            EXTSVC_LOGI("Added first eth interface %s with flags %d", name, pMAPExt_Dev->ethIntfList->flags);
        } else {
            // check if ifname is already present
            current = pMAPExt_Dev->ethIntfList;
            while (current != NULL) {
                if (strcmp(current->ifname, name) == 0) {
                    break;
                }
                current = current->next;
            }

            if (current == NULL) { // ifname not found in the list
                new_node = malloc(sizeof(MAPExt_Interface_t));
                new_node->next = pMAPExt_Dev->ethIntfList;
                pMAPExt_Dev->ethIntfList = new_node;
                strlcpy(new_node->ifname, name, IFNAMSIZ);
                new_node->flags = rtnl_link_get_flags(link);
                EXTSVC_LOGI("Found eth interface %s with flags %d", name, new_node->flags);
            } else {
                // update flags
                current->flags = rtnl_link_get_flags(link);
                EXTSVC_LOGI("Updated eth interface %s with flags %d", name, current->flags);
            }
        }
    } else {
        EXTSVC_LOGD("Not an eth link: %s", name);
    }
}


void map_nl80211_get_eth_link_info(MAPExt_Device_t *pMAPExt_Dev)
{
    struct nl_cache *link_cache;

    rtnl_link_alloc_cache(pMAPExt_Dev->Data.rtnlInfo.sock, AF_UNSPEC, &link_cache);
    nl_cache_foreach(link_cache, get_eth_links, pMAPExt_Dev);
    nl_cache_free(link_cache);
    return;
}

int map_nl80211_init(MAPExt_Device_t *pMAPExt_Dev)
{
    pMAPExt_Dev->Data.rtnlInfo.sock = nl_socket_alloc();
    if (!pMAPExt_Dev->Data.rtnlInfo.sock) {
        EXTSVC_LOGE("Error allocating netlink socket.");
        return -1;
    }

    if (nl_connect(pMAPExt_Dev->Data.rtnlInfo.sock, NETLINK_ROUTE) < 0) {
        EXTSVC_LOGE("Error connecting to netlink socket.");
        nl_socket_free(pMAPExt_Dev->Data.rtnlInfo.sock);
        return -1;
    }

    return 0;
}

int get_interface_ip4_address(const char *iface, char *ip_buffer, int size)
{
    int fd;
    struct ifreq ifr;

    memset(&ifr, 0, sizeof(ifr));
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        EXTSVC_LOGE("Error opening socket %d:%s", errno, strerror(errno));
        return -1;
    }

    ifr.ifr_addr.sa_family = AF_INET;
    strlcpy(ifr.ifr_name, iface, IFNAMSIZ);

    if (ioctl(fd, SIOCGIFADDR, &ifr) == -1) {
        EXTSVC_LOGE("ioctl error %d:%s", errno, strerror(errno));
        close(fd);
        return -1;
    }

    close(fd);
    strlcpy(ip_buffer, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr), size);

    return 0;
}


#define BUFFER_SIZE 8192

int get_default_gateway(char *gateway, int size, int timeout_sec)
{
    int sock;
    struct sockaddr_nl addr;
    struct nlmsghdr *nlh;
    struct rtmsg *rtm;
    char buffer[BUFFER_SIZE] = {0};
    int len;
    struct nlmsghdr *msg_ptr;
    struct rtmsg *route_entry;
    struct rtattr *route_attribute;
    int route_attribute_len;
    struct timeval timeout;

    sock = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
    if (sock < 0) {
        EXTSVC_LOGE("Error creating socket %d:%s", errno, strerror(errno));
        return -1;
    }

    // Set the receive timeout
    timeout.tv_sec = timeout_sec;
    timeout.tv_usec = 0;
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        EXTSVC_LOGE("Error setting receive timeout %d:%s", errno, strerror(errno));
        close(sock);
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.nl_family = AF_NETLINK;

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        EXTSVC_LOGE("Error binding socket %d:%s", errno, strerror(errno));
        close(sock);
        return -1;
    }

    nlh = (struct nlmsghdr *)buffer;
    rtm = (struct rtmsg *)NLMSG_DATA(nlh);

    rtm->rtm_family = AF_INET;
    rtm->rtm_table = RT_TABLE_MAIN;

    nlh->nlmsg_len = NLMSG_LENGTH(sizeof(struct rtmsg));
    nlh->nlmsg_type = RTM_GETROUTE;
    nlh->nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    nlh->nlmsg_seq = 1;
    nlh->nlmsg_pid = getpid();

    if (send(sock, nlh, nlh->nlmsg_len, 0) < 0) {
        EXTSVC_LOGE("Error sending request %d:%s", errno, strerror(errno));
        close(sock);
        return -1;
    }

    len = recv(sock, buffer, sizeof(buffer), 0);
    if (len < 0) {
        EXTSVC_LOGE("Error receiving response %d:%s", errno, strerror(errno));
        close(sock);
        return -1;
    }

    for (msg_ptr = (struct nlmsghdr *)buffer; NLMSG_OK(msg_ptr, len); msg_ptr = NLMSG_NEXT(msg_ptr, len)) {
        if (msg_ptr->nlmsg_type == NLMSG_DONE) {
            break;
        }

        if (msg_ptr->nlmsg_type == NLMSG_ERROR) {
            EXTSVC_LOGE("Received error message");
            close(sock);
            return -1;
        }

        route_entry = (struct rtmsg *)NLMSG_DATA(msg_ptr);
        if (route_entry->rtm_table != RT_TABLE_MAIN) {
            continue;
        }

        route_attribute = (struct rtattr *)RTM_RTA(route_entry);
        route_attribute_len = RTM_PAYLOAD(msg_ptr);

        for (; RTA_OK(route_attribute, route_attribute_len); route_attribute = RTA_NEXT(route_attribute, route_attribute_len)) {
            if (route_attribute->rta_type == RTA_GATEWAY) {
                inet_ntop(AF_INET, RTA_DATA(route_attribute), gateway, size);
                close(sock);

                EXTSVC_LOGI("Default gateway: %s", gateway);
                return 0;
            }
        }
    }

    close(sock);
    EXTSVC_LOGE("Failed to find default gateway");
    return -1;
}

bool check_bridge_exists(const char *bridge_name) {
    int fd;
    struct ifreq ifr;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        EXTSVC_LOGE("Error opening socket %d:%s", errno, strerror(errno));
        return false;
    }

    memset(&ifr, 0, sizeof(ifr));
    strlcpy(ifr.ifr_name, bridge_name, IFNAMSIZ);

    if (ioctl(fd, SIOCGIFFLAGS, &ifr) == -1) {
        close(fd);
        return false;
    }

    close(fd);
    return true;
}

int create_bridge(const char *bridge_name)
{
    struct nl_sock *sock;
    struct rtnl_link *link;
    int err;

    sock = nl_socket_alloc();
    if (!sock) {
        EXTSVC_LOGE("Failed to allocate netlink socket");
        return -1;
    }

    if (nl_connect(sock, NETLINK_ROUTE) < 0) {
        EXTSVC_LOGE("Failed to connect to netlink route socket");
        nl_socket_free(sock);
        return -1;
    }

    link = rtnl_link_alloc();
    if (!link) {
        EXTSVC_LOGE("Failed to allocate link object");
        nl_socket_free(sock);
        return -1;
    }

    rtnl_link_set_name(link, bridge_name);
    rtnl_link_set_type(link, "bridge");

    err = rtnl_link_add(sock, link, NLM_F_CREATE | NLM_F_EXCL);
    if (err < 0) {
        EXTSVC_LOGE("Failed to add bridge link: %s", nl_geterror(err));
        rtnl_link_put(link);
        nl_socket_free(sock);
        return -1;
    }

    rtnl_link_put(link);
    nl_socket_free(sock);

    EXTSVC_LOGD("Created bridge '%s'", bridge_name);
    return 0;
}

int add_interface_to_bridge(const char *bridge_name, const char *interface_name)
{
    struct nl_sock *sock;
    struct rtnl_link *link;
    struct rtnl_link *bridge;
    int err;

    sock = nl_socket_alloc();
    if (!sock) {
        EXTSVC_LOGE("Failed to allocate netlink socket");
        return -1;
    }

    if (nl_connect(sock, NETLINK_ROUTE) < 0) {
        EXTSVC_LOGE("Failed to connect to netlink route socket");
        nl_socket_free(sock);
        return -1;
    }

    if (rtnl_link_get_kernel(sock, 0, bridge_name, &bridge) < 0) {
        EXTSVC_LOGE("Failed to get bridge link object");
        nl_socket_free(sock);
        return -1;
    }

    if (rtnl_link_get_kernel(sock, 0, interface_name, &link) < 0) {
        EXTSVC_LOGE("Failed to get interface link object");
        rtnl_link_put(bridge);
        nl_socket_free(sock);
        return -1;
    }

    err = rtnl_link_enslave(sock, bridge, link);
    if (err < 0) {
        EXTSVC_LOGE("Failed to enslave interface to bridge: %s", nl_geterror(err));
        rtnl_link_put(link);
        rtnl_link_put(bridge);
        nl_socket_free(sock);
        return -1;
    }

    rtnl_link_put(link);
    rtnl_link_put(bridge);
    nl_socket_free(sock);
    EXTSVC_LOGD("Enslaved interface '%s' to bridge '%s'", interface_name, bridge_name);

    return 0;
}

int set_interface_up(const char *interface_name)
{
    int fd;
    struct ifreq ifr;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        EXTSVC_LOGE("Error creating socket %d:%s", errno, strerror(errno));
        return -1;
    }

    strlcpy(ifr.ifr_name, interface_name, sizeof(ifr.ifr_name));

    if (ioctl(fd, SIOCGIFFLAGS, &ifr) == -1) {
        EXTSVC_LOGE("Error getting interface flags %d:%s", errno, strerror(errno));
        close(fd);
        return -1;
    }

    ifr.ifr_flags |= IFF_UP;
    if (ioctl(fd, SIOCSIFFLAGS, &ifr) == -1) {
        EXTSVC_LOGE("Error setting interface flags %d:%s", errno, strerror(errno));
        close(fd);
        return -1;
    }

    close(fd);

    EXTSVC_LOGI("Interface %s is set to UP", interface_name);
    return 0;
}

#if 0
int _syscmd(char *cmd, char *retBuf, int retBufSize)
{
    FILE *f;
    char *ptr = retBuf;
    int bufSize=retBufSize, bufbytes=0, readbytes=0;
    EXTSVC_LOGD("Executing command : %s", cmd);
    if ((f = popen(cmd, "r")) == NULL) {
        EXTSVC_LOGE("popen error: %s", cmd);
        return;
    }
    while (!feof(f)) {
        *ptr = 0;
        if(bufSize>=128) {
            bufbytes=128;
        } else {
            bufbytes=bufSize-1;
        }
        fgets(ptr,bufbytes,f);
        readbytes=strlen(ptr);
        if (!readbytes) {
            break;
        }
        bufSize-=readbytes;
        ptr += readbytes;
    }
    pclose(f);
    retBuf[retBufSize-1]=0;
    return cmd_ret >> 8;
}
#endif
int _syscmd(char *cmd, char *retBuf, int retBufSize)
{
    FILE *f;
    char *ptr = retBuf;
    int bufSize=retBufSize, bufbytes=0, readbytes=0, cmd_ret=0;
    EXTSVC_LOGD("Executing command : %s", cmd);
    if((f = popen(cmd, "r")) == NULL)
    {
        fprintf(stderr,"\npopen %s error\n", cmd);
        EXTSVC_LOGE("popen error: %s", cmd);
        return -1;
    }
    while(!feof(f))
    {
        *ptr = 0;
        if(bufSize>=128)
        {
            bufbytes=128;
        }
        else
        {
            bufbytes=bufSize-1;
        }
        fgets(ptr,bufbytes,f);
        readbytes=strlen(ptr);
        if(!readbytes)
        {
            break;
        }
        bufSize-=readbytes;
        ptr += readbytes;
    }

    cmd_ret = pclose(f);
    retBuf[retBufSize-1]=0;
    return cmd_ret >> 8;
}

int restart_udhcpc(char* bridge)
{
    char udhcpc_pid_path[256];
    FILE *udhcpc_pid_fd;
    int curr_pid = -1;
    char cmd[MAX_CMD_BUFFER];

    snprintf(udhcpc_pid_path, sizeof(udhcpc_pid_path), "/var/run/udhcpc-%s.pid", bridge);
    udhcpc_pid_fd = fopen(udhcpc_pid_path, "r");
    if (udhcpc_pid_fd == NULL) {
        EXTSVC_LOGW("Cannot open udhcpc PID file at path %s", udhcpc_pid_path);
    } else {
        if (fscanf(udhcpc_pid_fd, "%d", &curr_pid) == 1) {
            EXTSVC_LOGI("Killing existing udhcpc instance with PID %d", curr_pid);
            if (kill(curr_pid, SIGTERM) == 0) {
                EXTSVC_LOGI("Existing udhcpc instance %d on bridge %s is killed", curr_pid, bridge);
            }
        }
        fclose(udhcpc_pid_fd);
    }

    snprintf(cmd, sizeof(cmd), "ifconfig %s 0; udhcpc -p /var/run/udhcpc-%s.pid -t 0 -i %s -x hostname:RDK-Extender"
        " -C -R -O 212 -O 121 &", bridge, bridge, bridge);

    EXTSVC_LOGI("Executing %s", cmd);
    system(cmd);

    return 0;
}
