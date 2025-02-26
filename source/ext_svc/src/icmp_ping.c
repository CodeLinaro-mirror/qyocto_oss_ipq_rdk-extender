/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <bits/ioctls.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <net/ethernet.h>
#include <errno.h>
#include <stdbool.h>
#include <net/if.h>
#include <fcntl.h>

#include "extender_services.h"
#include "map_logger.h"
#include "mapext_utils.h"

#define ETH_HDR_LEN 14
#define IP4_HDR_LEN 20
#define ICMP_HDR_LEN 8

int pingSequenceCnt = 0;

static unsigned short calculate_checksum(unsigned short *buf, int32_t bytes)
{
    unsigned long sum = 0;
    while (bytes > 1) {
        sum += *buf;
        buf++;
        bytes -=2;
    }

    if (bytes == 1) {
        sum += *(unsigned char *)buf;
    }

    sum = (sum & 0xffff) + (sum >> 16);
    sum = (sum & 0xffff) + (sum >> 16);

    return ~sum;
}

static uint16_t icmp4_checksum (struct icmp *icmphdr, uint8_t *payload, int payloadlen)
{

    char buf[IP_MAXPACKET];
    char *ptr;
    int chksumlen = 0;

    ptr = &buf[0];

    memcpy(ptr, &icmphdr->icmp_type, sizeof (icmphdr->icmp_type));
    ptr += sizeof (icmphdr->icmp_type);
    chksumlen += sizeof (icmphdr->icmp_type);

    memcpy(ptr, &icmphdr->icmp_code, sizeof (icmphdr->icmp_code));
    ptr += sizeof (icmphdr->icmp_code);
    chksumlen += sizeof (icmphdr->icmp_code);

    *ptr = 0; ptr++;
    *ptr = 0; ptr++;
    chksumlen += 2;

    memcpy(ptr, &icmphdr->icmp_id, sizeof (icmphdr->icmp_id));
    ptr += sizeof (icmphdr->icmp_id);
    chksumlen += sizeof (icmphdr->icmp_id);

    memcpy(ptr, &icmphdr->icmp_seq, sizeof (icmphdr->icmp_seq));
    ptr += sizeof (icmphdr->icmp_seq);
    chksumlen += sizeof (icmphdr->icmp_seq);

    memcpy(ptr, payload, payloadlen);
    ptr += payloadlen;
    chksumlen += payloadlen;

    return calculate_checksum((uint16_t *) buf, chksumlen);
}

bool get_interface_mac(char *iface, char *mac)
{
    int sockfd;
    struct ifreq ifr;

    sockfd = socket(PF_INET, SOCK_DGRAM, IPPROTO_IP);
    if (sockfd < 0) {
        EXTSVC_LOGE("Socket creation failed");
        return false;
    }

    memset(&ifr, 0, sizeof(ifr));
    strlcpy(ifr.ifr_name, iface, IFNAMSIZ);

    if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) < 0) {
        EXTSVC_LOGE("ioctl(SIOCGIFHWADDR) failed. %d:%s", errno, strerror(errno));
        close(sockfd);
        return false;
    }
    memcpy(mac, ifr.ifr_hwaddr.sa_data, 6);
    close(sockfd);

    return true;
}

bool fill_ip_header(struct ip *iphdr, char *srcIP, char *dstIP, int datalen)
{
    int  ip_flags[4] = {0};
    memset(iphdr, 0, sizeof (*iphdr));
    iphdr->ip_hl = IP4_HDR_LEN / sizeof(uint32_t);
    iphdr->ip_v = 4;
    iphdr->ip_tos = 0;
    iphdr->ip_len = htons(IP4_HDR_LEN + ICMP_HDR_LEN + datalen);
    iphdr->ip_id = htons(0);
    iphdr->ip_off = htons((ip_flags[0] << 15)+(ip_flags[1] << 14)+(ip_flags[2] << 13)+ip_flags[3]);
    iphdr->ip_ttl = 255;
    iphdr->ip_p = IPPROTO_ICMP;
    if ((inet_pton(AF_INET, srcIP, &(iphdr->ip_src))) != 1) {
        EXTSVC_LOGE("inet_pton() failed for source address. %d:%s", errno, strerror(errno));
        return false;
    }
    if ((inet_pton(AF_INET, dstIP, &(iphdr->ip_dst))) != 1) {
        EXTSVC_LOGE("inet_pton() failed for destination address. %d:%s", errno, strerror(errno));
        return false;
    }
    iphdr->ip_sum = calculate_checksum((uint16_t *) iphdr, IP4_HDR_LEN);

    return true;
}

bool fill_icmp_header(struct icmp *icmphdr, char* data, int datalen)
{
    memset(icmphdr, 0, sizeof(*icmphdr));
    icmphdr->icmp_type = ICMP_ECHO;
    icmphdr->icmp_code = 0;
    icmphdr->icmp_id = getpid();

    if ( pingSequenceCnt >= 65534) {
        pingSequenceCnt = 0;
    }

    icmphdr->icmp_seq = htons(pingSequenceCnt);
    icmphdr->icmp_cksum = icmp4_checksum(icmphdr, data, datalen);

    return true;
}

bool fill_ethernet_frame (char* ether_frame, unsigned char *dest, unsigned char *src,
    int vlan, struct ip *iphdr, struct icmp *icmphdr, unsigned char *data, int datalen)
{
    int eth_hdrlen = ETH_HDR_LEN + (vlan == -1 ? 0 : 4); // Add 4 more bytes for 802.1q
    memset(ether_frame, 0, IP_MAXPACKET * sizeof (char));
    memcpy (ether_frame, dest, 6);
    memcpy (ether_frame + 6, src, 6);
    if (vlan != -1) {
        memcpy (ether_frame + 12, "\x81\x00", 2);
        *((uint16_t*)(ether_frame + 14)) = htons(vlan);
    }
    ether_frame[eth_hdrlen - 2] = ETH_P_IP / 256;
    ether_frame[eth_hdrlen - 1] = ETH_P_IP % 256;

    memcpy (ether_frame + eth_hdrlen, iphdr, IP4_HDR_LEN);
    memcpy (ether_frame + eth_hdrlen + IP4_HDR_LEN, icmphdr, ICMP_HDR_LEN);
    memcpy (ether_frame + eth_hdrlen + IP4_HDR_LEN + ICMP_HDR_LEN, data, datalen);

    return true;
}

bool pingll2(char *srcIP, char *dstIP, char *iface, int vlan, double timeout, int trylim)
{
    int i, send_sd, recv_sd, datalen, frame_len;
    struct ip send_iphdr, *recv_iphdr;
    struct icmp send_icmphdr, *recv_icmphdr;
    char interface[IFNAMSIZ], src_ip[INET_ADDRSTRLEN], dst_ip[INET_ADDRSTRLEN], rec_ip[INET_ADDRSTRLEN];
    unsigned char send_ether_frame[IP_MAXPACKET], recv_ether_frame[IP_MAXPACKET];
    unsigned char data[IP_MAXPACKET] = {0};
    unsigned char src_mac[6];
    unsigned char dst_mac[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
    struct sockaddr_ll dest_sockaddr;
    struct sockaddr from;
    socklen_t fromlen;
    bool ping_ret = false;
    int sleep_interval = timeout * 1000000 / trylim; // get the time to wait between each ICMP request
    int eth_hdrlen = ETH_HDR_LEN + (vlan == -1 ? 0 : 4); // Add 4 more bytes for 802.1q

    strlcpy(interface, iface, IFNAMSIZ);

    if (get_interface_mac(iface, src_mac) == false) {
        EXTSVC_LOGE("Failed to get mac address.");
        return false;
    }

    EXTSVC_LOGD("MAC address for interface %s is " MACSTR, interface, MAC2STR(src_mac));

    memset(&dest_sockaddr, 0, sizeof (dest_sockaddr));
    if ((dest_sockaddr.sll_ifindex = if_nametoindex(interface)) == 0) {
        EXTSVC_LOGE("Failef to get interface index.  %d:%s", errno, strerror(errno));
        return false;
    }
    dest_sockaddr.sll_family = AF_PACKET;
    memcpy(dest_sockaddr.sll_addr, src_mac, 6);
    dest_sockaddr.sll_halen = 6;

    strlcpy(src_ip, srcIP, sizeof(src_ip));
    strlcpy(dst_ip, dstIP, sizeof(dst_ip));

    datalen = 6;
    data[0] = 'R';
    data[1] = 'D';
    data[2] = 'K';
    data[3] = 'E';
    data[4] = 'X';
    data[5] = 'T';

    if (fill_ip_header(&send_iphdr, src_ip, dst_ip, datalen) == false) {
        EXTSVC_LOGE ("Failed to fill ip header.");
        return false;
    }

    if (fill_icmp_header(&send_icmphdr, data, datalen) == false) {
        EXTSVC_LOGE("Failed to fill icmp header.");
        return false;
    }

    if (fill_ethernet_frame(send_ether_frame, dst_mac, src_mac, vlan, &send_iphdr,
            &send_icmphdr, data, datalen) == false) {
        EXTSVC_LOGE("Failed to fill ethernet frame.");
        return false;
    }

    if ((send_sd = socket(PF_PACKET, SOCK_RAW, htons (ETH_P_IP))) < 0) {
        EXTSVC_LOGE("Failed to get socket descriptor. %d:%s", errno, strerror(errno));
        return false;
    }

    if ((recv_sd = socket(AF_INET, SOCK_RAW, (IPPROTO_ICMP))) < 0) {
        EXTSVC_LOGE("Failed to obtain a receive socket descriptor.  %d:%s", errno, strerror(errno));
        close(send_sd);
        return false;
    }

    if (fcntl(recv_sd, F_SETFL, O_NONBLOCK) != 0 ) {
        EXTSVC_LOGE("fcntl error: %d:%s", errno, strerror(errno));
        close(send_sd);
        close(recv_sd);
        return false;
    }

    frame_len = eth_hdrlen + IP4_HDR_LEN + ICMP_HDR_LEN + datalen;
    recv_iphdr = (struct ip *)(recv_ether_frame);
    recv_icmphdr = (struct icmp *)(recv_ether_frame + IP4_HDR_LEN);

    for (i = 0; i < trylim; ++i) {
        if (sendto(send_sd, send_ether_frame, frame_len, 0, (struct sockaddr *)&dest_sockaddr, sizeof(dest_sockaddr)) <= 0) {
            EXTSVC_LOGE("sendto failed.. %d:%s", errno, strerror(errno));
            break;
        }

        if (recvfrom(recv_sd, recv_ether_frame, IP_MAXPACKET, 0, (struct sockaddr *)&from, &fromlen) > 0) {
            if (recv_iphdr->ip_p == IPPROTO_ICMP &&
                recv_icmphdr->icmp_type == ICMP_ECHOREPLY &&
                recv_icmphdr->icmp_code == 0) {

                if (inet_ntop (AF_INET, &(recv_iphdr->ip_src.s_addr), rec_ip, INET_ADDRSTRLEN) == NULL) {
                    EXTSVC_LOGE("inet_ntop() failed. %s", strerror (errno));
                    continue;
                }
                if (recv_icmphdr->icmp_seq != htons(pingSequenceCnt)) {
                    EXTSVC_LOGI("Ping sequence mismatch. Try again");
                    continue;
                }
                if (!strcmp(dstIP, rec_ip)) {
                    EXTSVC_LOGD("Received ICMP echo from %s", rec_ip);
                    ping_ret = true;
                    break;
                }
            }
        }
        usleep(sleep_interval);
    }

    close(send_sd);
    close(recv_sd);
    pingSequenceCnt++;

    return ping_ret;
}
