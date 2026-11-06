# Copyrigt (c) 2021-26 Axiado Corporation (or its affiliates). All rights reserved.

SUMMARY = "Clamp the advertised TCP MSS on the Host-FIFO interface"
DESCRIPTION = "The Host-FIFO accepts only about two frames back-to-back, \
which pins a peer's TCP congestion window at roughly three packets and \
makes fast retransmit unreachable. Advertising a smaller MSS restores the \
window in packet terms and halves the frames destroyed per FIFO overflow."

LICENSE = "CLOSED"

inherit obmc-phosphor-systemd

RDEPENDS:${PN} += "iptables"

S = "${UNPACKDIR}"

SRC_URI = "file://ax-mss-clamp.sh \
           file://ax-mss-clamp.service \
           "

do_install() {
        install -d ${D}${sbindir}
        install -m 0755 ${UNPACKDIR}/ax-mss-clamp.sh ${D}${sbindir}/ax-mss-clamp
}
