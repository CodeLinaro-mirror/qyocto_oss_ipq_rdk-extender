#!/bin/sh
# Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
# SPDX-License-Identifier: ISC

IFNAME=$(syscfg get extender.sta_vap)
EVENT=$2
shift
shift
EXTRA_ARGS="$@"
map_version=$(syscfg get ezmesh.MultiAP.MapVersion)

if [ "$map_version" -gt 2 ]; then
    parent=$(syscfg get extender.bsta_links)
else
    parent=$(syscfg get extender.sta_radio)
fi

hex2string()
{
    I=0
    while [ $I -lt ${#1} ]; do
        echo -en "\x"${1:$I:2}
        let "I += 2"
    done
}

get_pairwise() {
        if [ -f /sys/class/net/$parent/ciphercaps ]
        then
                cat /sys/class/net/$parent/ciphercaps | grep -i "gcmp"
                if [ $? -eq 0 ]
                then
                        pairwise="CCMP CCMP-256 GCMP GCMP-256"
                else
                        pairwise="CCMP"
                fi
        elif [ $ker_ver -ge 6 ]
        then
                pairwise="CCMP CCMP-256 GCMP GCMP-256"
        fi
}


case "$EVENT" in
    DPP-CONF-RECEIVED)
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME remove_network all
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME add_network
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 scan_ssid 1
        get_pairwise
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 pairwise $pairwise
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 group "CCMP"
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 proto "RSN"
        ;;
    DPP-CONFOBJ-AKM)
        CONFIG=$EXTRA_ARGS
        encryption=
        sae=
        dpp=
        sae_require_mfp=
        ieee80211w=
        key_mgmt=
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 multi_ap_profile $map_version
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 multi_ap_backhaul_sta 1

            case "$CONFIG" in
            dpp+psk+sae)
                key_mgmt="DPP SAE WPA-PSK"
                encryption="psk2+ccmp"
                sae=1
                dpp=1
                ieee80211w=1
                sae_require_mfp=1
                ;;
            dpp+sae)
                key_mgmt="DPP SAE"
                encryption="ccmp"
                sae=1
                ieee80211w=2
                dpp=1
                ;;
            dpp)
                key_mgmt="DPP"
                encryption="dpp"
                ieee80211w=2
                dpp=1
                sae=0
                ;;
            sae)
                key_mgmt="SAE"
                encryption="ccmp"
                sae=1
                ieee80211w=2
                dpp=0
                ;;
            psk+sae)
                key_mgmt="SAE WPA-PSK"
                encryption="psk2+ccmp"
                sae=1
                ieee80211w=1
                sae_require_mfp=1
                dpp=0
                ;;
            psk)
                key_mgmt="WPA-PSK"
                encryption="psk2"
                ieee80211w=1
                dpp=0
                sae=0
                ;;
        esac
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 ieee80211w $ieee80211w
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 key_mgmt $key_mgmt
        ;;
    DPP-CONFOBJ-SSID)
        SSID=$EXTRA_ARGS
        echo "Unhandled event: $EVENT" "\"$SSID\"" >> /tmp/dhanu.txt
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 ssid "\"$SSID\""
        ;;
    DPP-CONFOBJ-PASS)
        PASS_STR=$(hex2string $EXTRA_ARGS)
        echo " event: $EVENT  inside $PASS_STR " >> /tmp/dhanu.txt
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 psk \"${PASS_STR}\"
        get_pairwise
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME set_network 0 pairwise $pairwise
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME enable_network 0
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME save_config
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME disable
        wpa_cli -i $IFNAME -p /var/run/wpa_supplicant-$IFNAME enable
        ##DPP conf EXT
        syscfg set ezmesh.MultiAP.Enable1905Security 0
        syscfg set ezmesh.MAPConfigSettings.MapConfigDumpToFile 1
        syscfg set ezmesh.MAPConfigSettings.DebugLevel 2
        syscfg set ezmesh.MAPConfigSettings.RoleAgent 1
        syscfg set ezmesh.MAPConfigSettings.MapOnboardingType dpp
        syscfg set wsplcd.config.MapOnboardingType dpp
        syscfg commit
        ;;
    *)
        ;;
esac
