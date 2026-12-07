require recipes-bsp/images/bmc-pb.inc

# BU2A-567
SRCREV = "d13924581bf27f2f948f52154103cc6db710de90"
SRCBRANCH = "master"
SRC_URI = "git://bitbucket.org/ax-engg/ax-bsp-prebuild.git;protocol=https;branch=${SRCBRANCH}"

PV = "1.0+dev"

do_install:append() {
    cp -r ${S}/ax3005/* ${D}${datadir}/axiado
}

do_deploy:append() {
# image-bundle.bin is deployed by caliptra-sw recipe
# sbl.bin is deployed by sbl recipe
    install -m 0644 ${S}/ax3005/images/secmc.img.ebin ${DEPLOYDIR}
# sysmgr.bin is deployed by irot recipe
# bl31.bin is deployed by truested-firmware-a recipe
# tee-pager_v2.bin is deployed by optee-os recipe
}
