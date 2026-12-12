#!/bin/bash

OUTPUT_DIR=/data/config/ngate/ng-snmp/metrics
mkdir -p "${OUTPUT_DIR}"

update_values() {
    FILE_NAME=${OUTPUT_DIR}/$1.txt
    TMP_NAME=${OUTPUT_DIR}/$1.txt.tmp
    echo "$2" > "$TMP_NAME"
    mv -f "${TMP_NAME}" "${FILE_NAME}"
}

HUGE_PAGES_KB=$(($(cat /proc/$(pgrep charon-fstack)/smaps 2>/dev/null | sed -n -e "s/AnonHugePages:[^0-9]\+\([1-9][0-9]*\)[^0-9]\+$/+\1/p" | paste -s -d "")))
FF_TOP_MAIN_CORE=$(ff_top -n1 2>/dev/null)
FF_TRAFFIC_PERSEC=$(ff_traffic -n1 2>/dev/null)
FF_TRAFFIC_TOTAL=$(ff_traffic -s 2>/dev/null)
SWANCTL_LIST_SAS=$(swanctl --list-sas --pretty 2>/dev/null)

update_values ng_ipsec_bps_total $(($(echo "${FF_TRAFFIC_PERSEC}" | sed -n 's/^|[^|]*|[^0-9]*\([0-9]\+\)|.*$/\1/p')))
update_values ng_ipsec_pps_total $(($(echo "${FF_TRAFFIC_PERSEC}" | sed -n 's/^|[^0-9]*\([0-9]\+\)|.*$/\1/p')))

TOP_LOAD=$(echo "${FF_TOP_MAIN_CORE}" | sed -n 's/^|[^0-9]\+\([0-9]\+\)\.[0-9]\+.*$/\1/p')
if [ ! -z "$TOP_LOAD" ];
then
    update_values ng_ipsec_main_core_load $((100-TOP_LOAD))
else
    update_values ng_ipsec_main_core_load 0
fi

update_values ng_ipsec_bytes_total $(($(echo "${FF_TRAFFIC_TOTAL}" | sed -n 's/^[0-9]\+,\([0-9]\+\),.*$/\1/p')))
update_values ng_ipsec_packets_total $(($(echo "${FF_TRAFFIC_TOTAL}" | sed -n 's/^\([0-9]\+\),.*$/\1/p')))
update_values ng_ipsec_esp_conn_total $(echo "${SWANCTL_LIST_SAS}" | grep -c "state = INSTALLED")
update_values ng_ipsec_ike_conn_total $(echo "${SWANCTL_LIST_SAS}" | grep -c "state = ESTABLISHED")

TOTAL=0
while read CNT
do
    TOTAL=$((TOTAL + CNT))
done <<< "$(echo \"${SWANCTL_LIST_SAS}\" | sed -n 's/failed-packets-in = \([0-9]\+\)$/\1/p')"

update_values ng_ipsec_failed_packets_total $TOTAL

TOTAL=0
while read CNT1
do
    read CNT2
    CNT1=$((CNT1))
    CNT2=$((CNT2))
    if [ $CNT1 -ne 0 ] || [ $CNT2 -ne 0 ];
    then
        SUBSUM=$((CNT1 + CNT2))
        if [ $SUBSUM -gt 0 ];
        then
            TOTAL=$((TOTAL + SUBSUM))
        fi
    fi
done <<< "$(echo \"${SWANCTL_LIST_SAS}\" | sed -n -e 's/sequence-number-in = \([0-9]\+\)$/\1/p' -e 's/ packets-in = \([0-9]\+\)$/-\1/p')"

update_values ng_ipsec_missed_total $TOTAL

update_values ng_ipsec_hugepages_kb_used $HUGE_PAGES_KB
