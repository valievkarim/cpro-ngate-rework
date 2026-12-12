#!/bin/sh
#
# Script to setup a system's static routes based on the
# /etc/opt/ngate/network/routes definitions for routes,
# /etc/opt/ngate/network/defactions definitions for default actions.
#
# This file includes a list of routes for different networks and follows
# the format:
# Network Netmask Gateway Interface Routing-table
#
# Example:
# 172.1.1.0 255.255.255.0 192.168.0.1 -           -
# 172.2.1.0 255.255.255.0 192.168.0.1 tunhub0     -
# 10.0.1.0  255.255.255.0 10.0.11.2   enp4s2.1001 NGRT_1001
# 10.0.2.0  255.255.255.0 -           enp4s2.1002 NGRT_1002
#
# /etc/opt/ngate/network/defactions
# Routing-table [continue | prohibit | unreachable | blackhole]
#
# Example:
# NGRT_1001 continue
# NGRT_1002 unreachable
#


ROUTEFILE="/etc/opt/ngate/network/routes"
DEFACTIONFILE="/etc/opt/ngate/network/defactions"

# Default value
VERBOSITY=${VERBOSITY:-0}
MODE=$1

del_static_routes() {
        # Abort (without error) if the configuration file does not exist
        [ ! -r "$ROUTEFILE" ] && return

        # NOTE: We actually don't have to remove routes if downing an interface
        # since they will be removed nevertheless.
        cat $ROUTEFILE | egrep "^[^#].*$" |
        while read network netmask gateway interface rtable ; do
            if [ -n "$interface" ] && [ -n "$network" ] && [ -n "$netmask" ] && [ -n "$gateway" ] && [ -n "$rtable" ] ; then
                if [ "$interface" != "-" ] ; then
                    if [ "$rtable" != "-" ] ; then
                        if [ "$gateway" != "-" ] ; then
                            [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Deleting route for $network / $netmask through gateway $gateway at $interface in $rtable"
                            ip route delete $network/$netmask via $gateway dev $interface table $rtable
                        else
                            [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Deleting route for $network / $netmask at $interface in $rtable"
                            ip route delete $network/$netmask dev $interface table $rtable
                        fi
                    else
                        [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Deleting route for $network / $netmask through gateway $gateway at $interface"
                        ip route delete $network/$netmask via $gateway dev $interface
                    fi
                else
                    [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Deleting route for $network / $netmask through gateway $gateway"
                    ip route delete $network/$netmask via $gateway
                fi
            else
                echo "ERROR: Incorrect line in $ROUTEFILE: '$network $netmask $gateway $interface $rtable'"
            fi
        done
}

add_static_routes() {
        # Abort (without error) if the configuration file does not exist
        [ ! -r "$ROUTEFILE" ] && return

        cat $ROUTEFILE | egrep "^[^#].*$" |
        while read network netmask gateway interface rtable ; do
            if [ -n "$interface" ] && [ -n "$network" ] && [ -n "$netmask" ] && [ -n "$gateway" ] && [ -n "$rtable" ] ; then
                if [ "$interface" != "-" ] ; then
                    if [ "$rtable" != "-" ] ; then
                        if [ "$gateway" != "-" ] ; then
                            [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Adding route for $network / $netmask through gateway $gateway at $interface in $rtable"
                            ip route add $network/$netmask via $gateway dev $interface table $rtable
                        else
                            [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Adding route for $network / $netmask at $interface in $rtable"
                            ip route add $network/$netmask dev $interface table $rtable
                        fi
                    else
                        [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Adding route for $network / $netmask through gateway $gateway at $interface"
                        ip route add $network/$netmask via $gateway dev $interface
                    fi
                else
                    [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Adding route for $network / $netmask through gateway $gateway"
                    ip route add $network/$netmask via $gateway
                fi
            else
                echo "ERROR: Incorrect line in $ROUTEFILE: '$network $netmask $gateway $interface $rtable'"
            fi
        done
}


del_default_actions() {
    [ ! -r "$DEFACTIONFILE" ] && return

    cat $DEFACTIONFILE | egrep "^[^#].*$" |
    while read rtable defaction; do
        if [ -n "$rtable" ] && [ -n "$defaction" ] ; then
            [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Deleting default action for $rtable $defaction"
            if [ "$defaction" != "continue" ] ; then
                # ip route delete prohibit default table NGRT_1001
                ip route delete $defaction default table $rtable
            fi
        else
            echo "ERROR: Incorrect line in $DEFACTIONFILE: '$rtable $defaction'"
        fi
    done

}


add_default_actions() {
    [ ! -r "$DEFACTIONFILE" ] && return

    cat $DEFACTIONFILE | egrep "^[^#].*$" |
    while read rtable defaction; do
        if [ -n "$rtable" ] && [ -n "$defaction" ] ; then
            [ "$VERBOSITY" -eq 1 ] && echo "DEBUG: Adding default action for $rtable $defaction"
            if [ "$defaction" != "continue" ] ; then
                # ip route add prohibit default table NGRT_1001
                ip route add $defaction default table $rtable
            fi
        else
            echo "ERROR: Incorrect line in $DEFACTIONFILE: '$rtable $defaction'"
        fi
    done

}


case "$MODE" in
        start)
            add_static_routes
            add_default_actions
        ;;
        stop)
            del_static_routes
            del_default_actions
        ;;
        restart)
            del_default_actions
            del_static_routes
            add_static_routes
            add_default_actions
        ;;
        *)     ;;
esac

exit 0
