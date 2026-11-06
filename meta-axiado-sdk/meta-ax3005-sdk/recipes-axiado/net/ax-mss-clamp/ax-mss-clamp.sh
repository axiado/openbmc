#!/bin/sh
# Copyright (c) 2021-26 Axiado Corporation (or its affiliates). All rights reserved.
#
# Clamp the TCP MSS advertised on the Host-FIFO interface.
#
# Usage: ax-mss-clamp [interface] [mss]

set -eu

IFACE="${1:-eth0}"
MSS="${2:-560}"

# Idempotent: only append when an identical rule is not already installed, so
# the unit can be restarted safely.
if ! iptables -t mangle -C OUTPUT -o "$IFACE" -p tcp \
        --tcp-flags SYN,RST SYN -j TCPMSS --set-mss "$MSS" 2>/dev/null; then
        iptables -t mangle -A OUTPUT -o "$IFACE" -p tcp \
                --tcp-flags SYN,RST SYN -j TCPMSS --set-mss "$MSS"
fi
