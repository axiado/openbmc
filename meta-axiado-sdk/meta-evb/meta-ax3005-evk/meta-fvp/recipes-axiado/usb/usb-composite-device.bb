LICENSE = "Apache-2.0"
LIC_FILES_CHKSUM = "file://${COREBASE}/meta/files/common-licenses/Apache-2.0;md5=89aea4e17d99a7cacdbeed46a0096b10"

FILESEXTRAPATHS:append := "${THISDIR}/${PN}"
SRC_URI += "file://usb-composite-device.sh \
           file://usb-composite-device.service"

inherit allarch systemd

DEPENDS += "systemd"
RDEPENDS:${PN} += "libsystemd bash"

do_install() {
    install -d ${D}/${sbindir}
    install -m 0755 ${UNPACKDIR}/usb-composite-device.sh ${D}/${sbindir}

    install -d ${D}${systemd_unitdir}/system/
    install -m 0644 ${UNPACKDIR}/usb-composite-device.service ${D}${systemd_unitdir}/system
}

SYSTEMD_SERVICE:${PN} = "usb-composite-device.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"
