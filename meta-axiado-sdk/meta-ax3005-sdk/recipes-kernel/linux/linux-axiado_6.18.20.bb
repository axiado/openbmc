# BU2A-567
SRCREV = "e7e86ff1ecdbf276ea1d900fa4bfee4f5d78107c"
SRCBRANCH = "release/release-u-0.2.0"
SRC_URI = "git://bitbucket.org/ax-engg/kernel-6.18.git;protocol=https;branch=${SRCBRANCH}"
SRC_URI += "file://iptables.cfg"

LINUX_VERSION = "6.18.20"
PV = "${LINUX_VERSION}+dev"

require recipes-kernel/linux/linux-axiado.inc
