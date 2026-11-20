SUMMARY = "Craton HSM PKCS#11 proxy module"
DESCRIPTION = "Client-side PKCS#11 module forwarding operations over mTLS gRPC \
to a remote craton-hsm-daemon, loaded by AxImgGen for HSM signing"

LICENSE = "Apache-2.0"
LIC_FILES_CHKSUM = "file://LICENSE;md5=91a349dbd0bee460be7422b8f200e621"

SRCREV = "b673b8ee403465b2345fc7123ef22fef090179e7"
SRC_URI = "git://git@github.com/axiado/craton-hsm-proxy;protocol=ssh;branch=develop"

inherit cargo native

export RUSTFLAGS += " -C linker=${BUILD_CC}"

# Using cargo to download packages
CARGO_DISABLE_BITBAKE_VENDORING = "1"

# Enable network for the compile task allowing cargo to download dependencies
do_compile[network] = "1"

do_configure[noexec] = "1"

do_compile() {
    cd ${S}
    cargo build --release --locked
}

do_install() {
    install -d ${D}${libdir}
    install -m 0755 ${S}/target/release/libcraton_pkcs11_proxy.so ${D}${libdir}
}
