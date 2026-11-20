# Overridable settings for the AxImgGen (caliptra-image-tool) configuration
# TOMLs. Set any of these in machine.conf / local.conf to change a value
# without adding a new TOML file.

# Signing mode, set it in local.conf, site.conf or a distro / machine
# configuration (not a bbappend, image_types_ax3005 reads it too):
# "1" AxImgGen signs through the HSM, the key names below are PKCS#11 labels
#     (see pkcs11.toml below)
# "0" offline signing: AxImgGen writes digests, they are signed outside the
#     build and a second AxImgGen run embeds the signatures. The key names
#     below are the public key files <name>.pem in CALIPTRA_OFFLINE_KEY_DIR
#     (see offline signing below)
CALIPTRA_PKCS11_ENABLE ?= "1"

# ax-flash.toml
CALIPTRA_FLASH_OUT ?= "artifacts/flash.bin"

# [ax_device_metadata]
CALIPTRA_DEVICE_MAGIC ?= "0x42434647"
CALIPTRA_DEVICE_BLOB_VERSION ?= "100"
CALIPTRA_DEVICE_BOARD_ID ?= "9"
CALIPTRA_DEVICE_BOARD_VERSION ?= "1"
CALIPTRA_DEVICE_BOARD_SUFFIX ?= "0"
CALIPTRA_DEVICE_BOARD_BOM_REV ?= "1"

# caliptra-fw.toml
CALIPTRA_FW_IMAGE ?= "images/image-bundle.bin"
CALIPTRA_FW_OUT ?= "artifacts/image-bundle.bin"
CALIPTRA_FW_VENDOR_ECC_INDEX ?= "0"
CALIPTRA_FW_VENDOR_LMS_INDEX ?= "31"
CALIPTRA_FW_HEADER_FLAGS ?= "0xFFFFFFFF"
CALIPTRA_FW_HEADER_PL0_PAUSER ?= "0x41584930"
CALIPTRA_FW_FMC_SVN ?= "11"
CALIPTRA_FW_RT_SVN ?= "11"

# caliptra-auth.toml
CALIPTRA_AUTH_MANIFEST_VERSION ?= "1"
CALIPTRA_AUTH_FLAGS ?= "1"
CALIPTRA_AUTH_OUT ?= "artifacts/auth-manifest.bin"
# Directory for file based keys, relative to the workspace. AxImgGen requires
# it to exist: HSM signing reads nothing from it, offline signing copies the
# public keys to "keys".
CALIPTRA_AUTH_KEY_DIR ?= "${@'.' if d.getVar('CALIPTRA_PKCS11_ENABLE') == '1' else 'keys'}"
CALIPTRA_AUTH_PATCH_SVN ?= "true"
CALIPTRA_AUTH_DEBUG_FLIPPING ?= "false"
CALIPTRA_AUTH_VENDOR_PAYLOAD_EXCL_OFFSET ?= "0x74"
CALIPTRA_AUTH_VENDOR_PAYLOAD_EXCL_LENGTH ?= "40"

# key-config.toml
CALIPTRA_KEY_FLIPPING ?= "keys signatures"
CALIPTRA_KEY_FLIPPING_ALG ?= "ecc"

# Vendor key sets. The FMC/RT key hint is taken from
# CALIPTRA_FW_VENDOR_ECC_INDEX / CALIPTRA_FW_VENDOR_LMS_INDEX.
CALIPTRA_VND_ECC_PUB_KEYS ?= "${@' '.join('fw-vendor-ecc-%d' % i for i in range(4))}"
CALIPTRA_VND_ECC_PRIV_KEYS ?= "${CALIPTRA_VND_ECC_PUB_KEYS}"
CALIPTRA_VND_LMS_PUB_KEYS ?= "${@' '.join('fw-vendor-lms-%d' % i for i in range(32))}"
CALIPTRA_VND_LMS_PRIV_KEYS ?= "${CALIPTRA_VND_LMS_PUB_KEYS}"

# Key selections below are shared by key-config.toml and caliptra-auth.toml.
# For revocation testing never revoke "fw-vendor-ecc-0" / "fw-vendor-lms-31"
# and "fw-owner-ecc-0" / "fw-owner-lms-0", they are the dev golden keys.

# Vendor firmware keys. Must be one of CALIPTRA_VND_{ECC,LMS}_PRIV_KEYS.
CALIPTRA_VND_FW_ECC_PUB ?= "fw-vendor-ecc-0"
CALIPTRA_VND_FW_ECC_PRIV ?= "fw-vendor-ecc-0"
CALIPTRA_VND_FW_LMS_PUB ?= "fw-vendor-lms-31"
CALIPTRA_VND_FW_LMS_PRIV ?= "fw-vendor-lms-31"

# Vendor manifest keys, endorsed by the vendor firmware keys for IMC
# verification.
CALIPTRA_VND_MAN_ECC_PUB ?= "fw-vendor-ecc-2"
CALIPTRA_VND_MAN_ECC_PRIV ?= "fw-vendor-ecc-2"
CALIPTRA_VND_MAN_LMS_PUB ?= "fw-vendor-lms-20"
CALIPTRA_VND_MAN_LMS_PRIV ?= "fw-vendor-lms-20"

# Owner firmware keys. Owner keys range from 0 to 4 and come in pairs, use
# the same index for ECC and LMS.
CALIPTRA_OWN_FW_ECC_PUB ?= "fw-owner-ecc-0"
CALIPTRA_OWN_FW_ECC_PRIV ?= "fw-owner-ecc-0"
CALIPTRA_OWN_FW_LMS_PUB ?= "fw-owner-lms-0"
CALIPTRA_OWN_FW_LMS_PRIV ?= "fw-owner-lms-0"

# Owner manifest keys, endorsed by the owner firmware keys for IMC
# verification.
CALIPTRA_OWN_MAN_ECC_PUB ?= "fw-owner-ecc-2"
CALIPTRA_OWN_MAN_ECC_PRIV ?= "fw-owner-ecc-2"
CALIPTRA_OWN_MAN_LMS_PUB ?= "fw-owner-lms-2"
CALIPTRA_OWN_MAN_LMS_PRIV ?= "fw-owner-lms-2"

# ax-images.toml
# Per-image settings. Each image groups its file, SVN and source together.
CALIPTRA_AX_IGNORE_AUTH_CHECK ?= "true"
# Image ids covered by the Caliptra auth manifest, empty selects all images
CALIPTRA_AUTH_IMAGE_IDS ?= ""

CALIPTRA_AX_IMG_SBL ?= "images/sbl.bin"
CALIPTRA_AX_SVN_SBL ?= "1"
CALIPTRA_AX_SOURCE_SBL ?= "0"

CALIPTRA_AX_IMG_SECMC ?= "images/secmc.img.ebin"
CALIPTRA_AX_SVN_SECMC ?= "1"
CALIPTRA_AX_SOURCE_SECMC ?= "0"

CALIPTRA_AX_IMG_SYSMGR ?= "images/sysmgr.bin"
CALIPTRA_AX_SVN_SYSMGR ?= "1"
CALIPTRA_AX_SOURCE_SYSMGR ?= "1"

CALIPTRA_AX_IMG_ATF ?= "images/bl31.bin"
CALIPTRA_AX_SVN_ATF ?= "1"
CALIPTRA_AX_SOURCE_ATF ?= "1"

CALIPTRA_AX_IMG_TEE ?= "images/tee-pager_v2.bin"
CALIPTRA_AX_SVN_TEE ?= "1"
CALIPTRA_AX_SOURCE_TEE ?= "1"

CALIPTRA_AX_IMG_UBOOT ?= "images/u-boot.bin"
CALIPTRA_AX_SVN_UBOOT ?= "1"
CALIPTRA_AX_SOURCE_UBOOT ?= "1"

CALIPTRA_AX_IMG_FITIMAGE ?= "images/fitImage"
CALIPTRA_AX_SVN_FITIMAGE ?= "1"
CALIPTRA_AX_SOURCE_FITIMAGE ?= "1"

CALIPTRA_AX_IMG_ROOTFS ?= "images/rootfs.bin"
CALIPTRA_AX_SVN_ROOTFS ?= "1"
CALIPTRA_AX_SOURCE_ROOTFS ?= "1"

# pkcs11.toml, used with CALIPTRA_PKCS11_ENABLE = "1"
# Signing goes through the HSM behind the Craton PKCS#11 proxy. The endpoint
# and the mTLS directory have no default: set them, together with anything
# else below that differs, where CALIPTRA_PKCS11_ENABLE is set. Without them
# the signed SPI flash image is not built.
CALIPTRA_PKCS11_PROXY_ENDPOINT ?= ""
CALIPTRA_PKCS11_PROXY_DOMAIN ?= "craton-hsm.hsm.svc"
# Directory holding the mTLS files named below, outside the build tree. The
# files are referenced by absolute path and never copied into the build.
CALIPTRA_PKCS11_DIR ?= ""
CALIPTRA_PKCS11_CLIENT_CERT ?= "client.crt"
CALIPTRA_PKCS11_CLIENT_KEY ?= "client.key"
CALIPTRA_PKCS11_CA_CERT ?= "ca.crt"
# Directory holding CALIPTRA_PKCS11_MODULE, built by craton-hsm-proxy-native
CALIPTRA_PKCS11_MODULE_DIR ?= "${STAGING_LIBDIR_NATIVE}"
CALIPTRA_PKCS11_SLOT_ID ?= "0"
CALIPTRA_PKCS11_DEBUG ?= "false"
CALIPTRA_PKCS11_MODULE ?= "libcraton_pkcs11_proxy.so"

# Offline signing, used with CALIPTRA_PKCS11_ENABLE = "0"
# Directory with the public keys, one <name>.pem for each key name above.
# Only those files are copied into the build, keep private keys elsewhere.
# Without it the signed SPI flash image is not built.
CALIPTRA_OFFLINE_KEY_DIR ?= ""
# Directory with the digests of this build signed offline: the *.hex files
# do_generate_digest wrote, with CALIPTRA_OFFLINE_SIGNATURES next to them.
# Until it is set do_generate_signatures stops and says what to sign.
CALIPTRA_OFFLINE_SIG_DIR ?= ""
# Signature files AxImgGen reads, <digest>.<role>.<ecc|lms>.sig
CALIPTRA_OFFLINE_SIGNATURES = "\
    vendor_digest.fw-vendor.ecc.sig \
    vendor_digest.fw-vendor.lms.sig \
    owner_digest.fw-owner.ecc.sig \
    owner_digest.fw-owner.lms.sig \
    auth_vendor_pubkeys_digest.auth-vendor-fw.ecc.sig \
    auth_vendor_pubkeys_digest.auth-vendor-fw.lms.sig \
    auth_owner_pubkeys_digest.auth-owner-fw.ecc.sig \
    auth_owner_pubkeys_digest.auth-owner-fw.lms.sig \
    auth_imc_digest.auth-vendor-man.ecc.sig \
    auth_imc_digest.auth-vendor-man.lms.sig \
    auth_imc_digest.auth-owner-man.ecc.sig \
    auth_imc_digest.auth-owner-man.lms.sig \
"

# Print a space separated list as a multi-line TOML string array
cptra_toml_array() {
    echo "["
    for item in "$@"; do
        echo "  \"${item}\","
    done
    echo "]"
}

# Print a space separated list as a single-line TOML string array
cptra_toml_inline_array() {
    local sep=""

    printf "["
    for item in "$@"; do
        printf '%s"%s"' "${sep}" "${item}"
        sep=", "
    done
    printf "]"
}

cptra_generate_ax_flash_config() {
    local out="$1"

    cat << EOF > ${out}
caliptra_fw_config = "caliptra-fw.toml"
caliptra_auth_config = "caliptra-auth.toml"
ax_image_config = "ax-images.toml"
out = "${CALIPTRA_FLASH_OUT}"

[ax_device_metadata]
magic = ${CALIPTRA_DEVICE_MAGIC}
blob_version = ${CALIPTRA_DEVICE_BLOB_VERSION}
board_id = ${CALIPTRA_DEVICE_BOARD_ID}
board_version = ${CALIPTRA_DEVICE_BOARD_VERSION}
board_suffix = ${CALIPTRA_DEVICE_BOARD_SUFFIX}
board_bom_rev = ${CALIPTRA_DEVICE_BOARD_BOM_REV}
EOF
}

cptra_generate_fw_config() {
    local out="$1"

    cat << EOF > ${out}
caliptra_image = "${CALIPTRA_FW_IMAGE}"
fw_key_config = "key-config.toml"
output = "${CALIPTRA_FW_OUT}"
vendor_ecc_index = ${CALIPTRA_FW_VENDOR_ECC_INDEX}
vendor_lms_index = ${CALIPTRA_FW_VENDOR_LMS_INDEX}

[header]
flags = ${CALIPTRA_FW_HEADER_FLAGS}
pl0_pauser = ${CALIPTRA_FW_HEADER_PL0_PAUSER}

[fmc_toc]
image_svn = ${CALIPTRA_FW_FMC_SVN}

[rt_toc]
image_svn = ${CALIPTRA_FW_RT_SVN}
EOF
}

cptra_generate_auth_config() {
    local out="$1"

    cat << EOF > ${out}
manifest_version = ${CALIPTRA_AUTH_MANIFEST_VERSION}
flags = ${CALIPTRA_AUTH_FLAGS}
out = "${CALIPTRA_AUTH_OUT}"
key_dir = "${CALIPTRA_AUTH_KEY_DIR}"
ax_image_config = "ax-images.toml"
patch_svn = ${CALIPTRA_AUTH_PATCH_SVN}

debug_flipping = ${CALIPTRA_AUTH_DEBUG_FLIPPING}

vendor-payload-header-exclusion = { offset = ${CALIPTRA_AUTH_VENDOR_PAYLOAD_EXCL_OFFSET}, length = ${CALIPTRA_AUTH_VENDOR_PAYLOAD_EXCL_LENGTH} }
EOF

    cptra_toml_key_section vendor_fw_key_config \
        ${CALIPTRA_VND_FW_ECC_PUB} ${CALIPTRA_VND_FW_LMS_PUB} \
        ${CALIPTRA_VND_FW_ECC_PRIV} ${CALIPTRA_VND_FW_LMS_PRIV} \
        artifacts/auth_vendor_pubkeys_digest.auth-vendor-fw >> ${out}
    cptra_toml_key_section vendor_man_key_config \
        ${CALIPTRA_VND_MAN_ECC_PUB} ${CALIPTRA_VND_MAN_LMS_PUB} \
        ${CALIPTRA_VND_MAN_ECC_PRIV} ${CALIPTRA_VND_MAN_LMS_PRIV} \
        artifacts/auth_imc_digest.auth-vendor-man >> ${out}
    cptra_toml_key_section owner_fw_key_config \
        ${CALIPTRA_OWN_FW_ECC_PUB} ${CALIPTRA_OWN_FW_LMS_PUB} \
        ${CALIPTRA_OWN_FW_ECC_PRIV} ${CALIPTRA_OWN_FW_LMS_PRIV} \
        artifacts/auth_owner_pubkeys_digest.auth-owner-fw >> ${out}
    cptra_toml_key_section owner_man_key_config \
        ${CALIPTRA_OWN_MAN_ECC_PUB} ${CALIPTRA_OWN_MAN_LMS_PUB} \
        ${CALIPTRA_OWN_MAN_ECC_PRIV} ${CALIPTRA_OWN_MAN_LMS_PRIV} \
        artifacts/auth_imc_digest.auth-owner-man >> ${out}
}

# Print one caliptra-auth.toml key section. HSM signing names the keys by
# PKCS#11 label. Offline signing names the public key files, relative to
# key_dir, and the signatures of the digest instead of the private keys.
# $1 section, $2/$3 ECC/LMS public key, $4/$5 ECC/LMS private key,
# $6 signature path without .<alg>.sig
cptra_toml_key_section() {
    echo
    echo "[$1]"
    if [ "${CALIPTRA_PKCS11_ENABLE}" = "1" ]; then
        echo "ecc_pub_key = \"$2\""
        echo "lms_pub_key = \"$3\""
        echo "ecc_priv_key = \"$4\""
        echo "lms_priv_key = \"$5\""
    else
        echo "ecc_pub_key = \"$2.pem\""
        echo "lms_pub_key = \"$3.pem\""
        echo "ecc_signature = \"$6.ecc.sig\""
        echo "lms_signature = \"$6.lms.sig\""
    fi
}

cptra_generate_key_config() {
    local out="$1"

    if [ "${CALIPTRA_PKCS11_ENABLE}" != "1" ]; then
        cptra_generate_key_config_offline ${out}
        return
    fi

    cat << EOF > ${out}
flipping = $(cptra_toml_inline_array ${CALIPTRA_KEY_FLIPPING})
flipping_alg = $(cptra_toml_inline_array ${CALIPTRA_KEY_FLIPPING_ALG})

[vendor]
ecc_pub_keys = $(cptra_toml_array ${CALIPTRA_VND_ECC_PUB_KEYS})

ecc_priv_keys = $(cptra_toml_array ${CALIPTRA_VND_ECC_PRIV_KEYS})

lms_pub_keys = $(cptra_toml_array ${CALIPTRA_VND_LMS_PUB_KEYS})

lms_priv_keys = $(cptra_toml_array ${CALIPTRA_VND_LMS_PRIV_KEYS})

[owner]
ecc_pub_key = "${CALIPTRA_OWN_FW_ECC_PUB}"
lms_pub_key = "${CALIPTRA_OWN_FW_LMS_PUB}"
ecc_priv_key = "${CALIPTRA_OWN_FW_ECC_PRIV}"
lms_priv_key = "${CALIPTRA_OWN_FW_LMS_PRIV}"

[vendor_fw]
ecc_priv_key = "${CALIPTRA_VND_FW_ECC_PRIV}"
lms_priv_key = "${CALIPTRA_VND_FW_LMS_PRIV}"

[vendor_man]
ecc_pub_key = "${CALIPTRA_VND_MAN_ECC_PUB}"
lms_pub_key = "${CALIPTRA_VND_MAN_LMS_PUB}"
ecc_priv_key = "${CALIPTRA_VND_MAN_ECC_PRIV}"
lms_priv_key = "${CALIPTRA_VND_MAN_LMS_PRIV}"

[owner_fw]
ecc_priv_key = "${CALIPTRA_OWN_FW_ECC_PRIV}"
lms_priv_key = "${CALIPTRA_OWN_FW_LMS_PRIV}"

[owner_man]
ecc_pub_key = "${CALIPTRA_OWN_MAN_ECC_PUB}"
lms_pub_key = "${CALIPTRA_OWN_MAN_LMS_PUB}"
ecc_priv_key = "${CALIPTRA_OWN_MAN_ECC_PRIV}"
lms_priv_key = "${CALIPTRA_OWN_MAN_LMS_PRIV}"
EOF
}
# The helpers are only called from command substitutions inside the heredoc,
# which BitBake's shell parser does not scan, so they would not be emitted
# into the task script without being listed explicitly
cptra_generate_key_config[vardeps] += "cptra_toml_array cptra_toml_inline_array"

# Offline key-config.toml: public key files, relative to the workspace, and
# the signatures of the firmware digests instead of HSM private key labels
cptra_generate_key_config_offline() {
    local out="$1"

    cat << EOF > ${out}
flipping = $(cptra_toml_inline_array ${CALIPTRA_KEY_FLIPPING})
flipping_alg = $(cptra_toml_inline_array ${CALIPTRA_KEY_FLIPPING_ALG})

[vendor]
ecc_pub_keys = $(cptra_toml_array $(cptra_key_files keys/ ${CALIPTRA_VND_ECC_PUB_KEYS}))

lms_pub_keys = $(cptra_toml_array $(cptra_key_files keys/ ${CALIPTRA_VND_LMS_PUB_KEYS}))

ecc_signature = "artifacts/vendor_digest.fw-vendor.ecc.sig"
lms_signature = "artifacts/vendor_digest.fw-vendor.lms.sig"

[owner]
ecc_pub_key = "keys/${CALIPTRA_OWN_FW_ECC_PUB}.pem"
lms_pub_key = "keys/${CALIPTRA_OWN_FW_LMS_PUB}.pem"
ecc_signature = "artifacts/owner_digest.fw-owner.ecc.sig"
lms_signature = "artifacts/owner_digest.fw-owner.lms.sig"
EOF
}
cptra_generate_key_config_offline[vardeps] += "cptra_toml_array cptra_toml_inline_array cptra_key_files"

# Print the public key file of each key name, with the given path prefix
cptra_key_files() {
    local dir="$1"
    shift
    for name in "$@"; do
        echo "${dir}${name}.pem"
    done
}

cptra_generate_ax_images_config() {
    local out="$1"

    cat << EOF > ${out}
[ax]

[[ax.images]]
id = 0
path = "${CALIPTRA_AX_IMG_SBL}"
svn = ${CALIPTRA_AX_SVN_SBL}
source = ${CALIPTRA_AX_SOURCE_SBL}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 1
path = "${CALIPTRA_AX_IMG_SECMC}"
svn = ${CALIPTRA_AX_SVN_SECMC}
source = ${CALIPTRA_AX_SOURCE_SECMC}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 2
path = "${CALIPTRA_AX_IMG_SYSMGR}"
svn = ${CALIPTRA_AX_SVN_SYSMGR}
source = ${CALIPTRA_AX_SOURCE_SYSMGR}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 3
path = "${CALIPTRA_AX_IMG_ATF}"
svn = ${CALIPTRA_AX_SVN_ATF}
source = ${CALIPTRA_AX_SOURCE_ATF}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 4
path = "${CALIPTRA_AX_IMG_TEE}"
svn = ${CALIPTRA_AX_SVN_TEE}
source = ${CALIPTRA_AX_SOURCE_TEE}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 5
path = "${CALIPTRA_AX_IMG_UBOOT}"
svn = ${CALIPTRA_AX_SVN_UBOOT}
source = ${CALIPTRA_AX_SOURCE_UBOOT}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 6
path = "${CALIPTRA_AX_IMG_FITIMAGE}"
svn = ${CALIPTRA_AX_SVN_FITIMAGE}
source = ${CALIPTRA_AX_SOURCE_FITIMAGE}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}

[[ax.images]]
id = 7
path = "${CALIPTRA_AX_IMG_ROOTFS}"
svn = ${CALIPTRA_AX_SVN_ROOTFS}
source = ${CALIPTRA_AX_SOURCE_ROOTFS}
ignore_auth_check = ${CALIPTRA_AX_IGNORE_AUTH_CHECK}
EOF

    if [ -n "${CALIPTRA_AUTH_IMAGE_IDS}" ]; then
        cat << EOF >> ${out}

[caliptra-auth]
image_ids = [$(echo ${CALIPTRA_AUTH_IMAGE_IDS} | sed 's/ /, /g')]
EOF
    fi
}

cptra_generate_pkcs11_config() {
    local out="$1"

    cat << EOF > ${out}
slot_id = ${CALIPTRA_PKCS11_SLOT_ID}
proxy_endpoint = "${CALIPTRA_PKCS11_PROXY_ENDPOINT}"
proxy_domain = "${CALIPTRA_PKCS11_PROXY_DOMAIN}"
client_cert = "${CALIPTRA_PKCS11_DIR}/${CALIPTRA_PKCS11_CLIENT_CERT}"
client_key = "${CALIPTRA_PKCS11_DIR}/${CALIPTRA_PKCS11_CLIENT_KEY}"
ca_cert = "${CALIPTRA_PKCS11_DIR}/${CALIPTRA_PKCS11_CA_CERT}"
debug = ${CALIPTRA_PKCS11_DEBUG}

[target.'cfg(target_os = "linux")'.dependencies]
module_path = "${CALIPTRA_PKCS11_MODULE}"
EOF
}
# The mTLS directory is often a per-job temporary path in CI, keep it out of
# task signatures so it does not force a re-sign
cptra_generate_pkcs11_config[vardepsexclude] = "CALIPTRA_PKCS11_DIR"
