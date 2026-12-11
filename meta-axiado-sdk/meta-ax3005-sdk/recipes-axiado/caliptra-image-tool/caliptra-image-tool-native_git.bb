SUMMARY = "Axiado Caliptra flash image tool"
DESCRIPTION = "Axiado flash tool for Caliptra image generation"

LICENSE = "CLOSED"

SRCREV = "49036347f777a3771c63c44c1f7f657b23f98fad"
SRC_URI = "git://git@github.com/axiado/caliptra_img_gen;protocol=ssh;branch=develop"

inherit cargo native

export RUSTFLAGS += " -C linker=${BUILD_CC}"

# Using cargo to download packages
CARGO_DISABLE_BITBAKE_VENDORING = "1"

# Enable network for the compile task allowing cargo to download dependencies
do_compile[network] = "1"

do_configure[noexec] = "1"

do_compile() {
    cd ${S}
    # The pinned openssl-sys (0.9.112) only supports OpenSSL 1.1.x/3.x, but the
    # system openssl-native is 4.x. Build the vendored OpenSSL 3.x
    unset OPENSSL_NO_VENDOR
    cargo build --release --features openssl/vendored
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${S}/target/release/AxImgGen ${D}${bindir}
}
