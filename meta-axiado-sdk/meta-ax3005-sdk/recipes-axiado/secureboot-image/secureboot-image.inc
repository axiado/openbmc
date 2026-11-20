SUMMARY = "Axiado flash image tool"
DESCRIPTION = "Recipe to generate flash image for ax3005 SoC"

LICENSE = "CLOSED"

inherit deploy image_version python3native

require caliptra-image-config.inc

DEPENDS += "u-boot virtual/kernel linux-yocto-fitimage bmc-pb caliptra-image-tool-native python3-build-native python3-bitarray-native pldm"

CALIPTRA_PKCS11_DEPENDS = "${@'craton-hsm-proxy-native' if d.getVar('CALIPTRA_PKCS11_ENABLE') == '1' else ''}"
DEPENDS += "${CALIPTRA_PKCS11_DEPENDS}"

SRC_URI = "file://flash.json"

S = "${UNPACKDIR}"

do_configure[dirs] = "${S}/images"
do_configure[depends] += "bmc-pb:do_populate_sysroot \
                          virtual/kernel:do_deploy \
                          linux-yocto-fitimage:do_deploy \
                          u-boot:do_deploy \
                          obmc-phosphor-image:do_image_complete \
                          "
do_configure() {
    # Axiado pre-built binaries
    cp ${RECIPE_SYSROOT}${datadir}/axiado/images/image-bundle.bin ${S}/images/
    cp ${RECIPE_SYSROOT}${datadir}/axiado/images/sbl.bin ${S}/images/
    cp ${RECIPE_SYSROOT}${datadir}/axiado/images/secmc.img.ebin ${S}/images/
    cp ${RECIPE_SYSROOT}${datadir}/axiado/images/sysmgr.bin ${S}/images/
    cp ${RECIPE_SYSROOT}${datadir}/axiado/images/bl31.bin ${S}/images/
    cp ${RECIPE_SYSROOT}${datadir}/axiado/images/tee-pager_v2.bin ${S}/images/

    # BMC images
    cp ${DEPLOY_DIR_IMAGE}/u-boot.bin ${S}/images/
    cp ${DEPLOY_DIR_IMAGE}/fitImage ${S}/images/
    cp ${DEPLOY_DIR_IMAGE}/obmc-phosphor-image-${MACHINE}.squashfs-xz ${S}/images/rootfs.bin
}

do_prepare_keys[depends] += "${@'${CALIPTRA_PKCS11_DEPENDS}:do_populate_sysroot' if d.getVar('CALIPTRA_PKCS11_DEPENDS') else ''}"
do_prepare_keys() {
    # Configurations
    cptra_generate_ax_flash_config ${S}/ax-flash.toml
    cptra_generate_fw_config ${S}/caliptra-fw.toml
    cptra_generate_auth_config ${S}/caliptra-auth.toml
    cptra_generate_key_config ${S}/key-config.toml
    cptra_generate_ax_images_config ${S}/ax-images.toml

    # AxImgGen signs through the HSM when pkcs11.toml is in the workspace
    rm -rf ${S}/pkcs11.toml ${S}/keys
    if [ "${CALIPTRA_PKCS11_ENABLE}" = "1" ]; then
        # The mTLS files stay in CALIPTRA_PKCS11_DIR, referenced from there
        for f in ${CALIPTRA_PKCS11_CLIENT_CERT} \
                 ${CALIPTRA_PKCS11_CLIENT_KEY} \
                 ${CALIPTRA_PKCS11_CA_CERT}; do
            if [ ! -r "${CALIPTRA_PKCS11_DIR}/${f}" ]; then
                bbfatal "HSM mTLS file ${CALIPTRA_PKCS11_DIR}/${f} not found, check CALIPTRA_PKCS11_DIR"
            fi
        done
        cptra_generate_pkcs11_config ${S}/pkcs11.toml
        cp ${CALIPTRA_PKCS11_MODULE_DIR}/${CALIPTRA_PKCS11_MODULE} ${S}/
    else
        # Offline signing: public keys only, named after the key names
        mkdir -p ${S}/keys
        for name in ${CALIPTRA_VND_ECC_PUB_KEYS} ${CALIPTRA_VND_LMS_PUB_KEYS} \
                    ${CALIPTRA_VND_FW_ECC_PUB} ${CALIPTRA_VND_FW_LMS_PUB} \
                    ${CALIPTRA_VND_MAN_ECC_PUB} ${CALIPTRA_VND_MAN_LMS_PUB} \
                    ${CALIPTRA_OWN_FW_ECC_PUB} ${CALIPTRA_OWN_FW_LMS_PUB} \
                    ${CALIPTRA_OWN_MAN_ECC_PUB} ${CALIPTRA_OWN_MAN_LMS_PUB}; do
            if [ ! -r "${CALIPTRA_OFFLINE_KEY_DIR}/${name}.pem" ]; then
                bbfatal "Public key ${CALIPTRA_OFFLINE_KEY_DIR}/${name}.pem not found, check CALIPTRA_OFFLINE_KEY_DIR"
            fi
            cp ${CALIPTRA_OFFLINE_KEY_DIR}/${name}.pem ${S}/keys/
        done
    fi
}

do_generate_digest[network] = "${CALIPTRA_PKCS11_ENABLE}"
do_generate_digest[depends] += "caliptra-image-tool-native:do_populate_sysroot"
do_generate_digest() {
    export PKCS11_USER_PIN="${PKCS11_USER_PIN}"
    export CALIPTRA_PKCS11_DIR="${CALIPTRA_PKCS11_DIR}"
    # Generate digest
    AxImgGen ax-flash-image -c ax-flash.toml -s -w ${S}
}

# Offline signing: bring in the signatures of the digests do_generate_digest
# wrote. A bbappend can replace this task to sign through its own signing
# host, writing CALIPTRA_OFFLINE_SIGNATURES to ${S}/artifacts.
do_generate_signatures[file-checksums] += "${@'%s/*:True' % d.getVar('CALIPTRA_OFFLINE_SIG_DIR') if d.getVar('CALIPTRA_PKCS11_ENABLE') != '1' and d.getVar('CALIPTRA_OFFLINE_SIG_DIR') else ''}"
do_generate_signatures() {
    if [ "${CALIPTRA_PKCS11_ENABLE}" = "1" ]; then
        return
    fi

    local sigdir="${CALIPTRA_OFFLINE_SIG_DIR}"
    local todo="sign the digests in ${S}/artifacts offline, put the *.hex \
files and their signatures (CALIPTRA_OFFLINE_SIGNATURES) in one directory \
and set CALIPTRA_OFFLINE_SIG_DIR to it"

    if [ -z "${sigdir}" ]; then
        bbfatal "Offline signing: CALIPTRA_OFFLINE_SIG_DIR is not set, ${todo}"
    fi
    # Signatures of an earlier build must not be embedded
    for digest in ${S}/artifacts/*.hex; do
        if ! cmp -s ${digest} ${sigdir}/$(basename ${digest}); then
            bbfatal "Offline signing: $(basename ${digest}) in ${sigdir} is missing or not from this build, ${todo}"
        fi
    done
    for sig in ${CALIPTRA_OFFLINE_SIGNATURES}; do
        if [ ! -r "${sigdir}/${sig}" ]; then
            bbfatal "Offline signing: ${sigdir}/${sig} not found, ${todo}"
        fi
        cp ${sigdir}/${sig} ${S}/artifacts/
    done
}

do_compile[network] = "${CALIPTRA_PKCS11_ENABLE}"
do_compile() {
    export PKCS11_USER_PIN="${PKCS11_USER_PIN}"
    export CALIPTRA_PKCS11_DIR="${CALIPTRA_PKCS11_DIR}"
    # Generate flash.bin
    AxImgGen ax-flash-image -c ax-flash.toml -w ${S}
}

do_generate_fwpkg[depends] += "pldm:do_populate_sysroot"
python do_generate_fwpkg() {
    import json
    import subprocess

    version_id = do_get_version(d)

    flash_json = d.expand("${UNPACKDIR}/flash.json")

    with open(flash_json, "r") as f:
        data = json.load(f)

    data["ComponentImageInformationArea"][0]["ComponentVersionString"] = version_id

    with open(flash_json, "w") as f:
        json.dump(data, f, indent=4)

    cmd = [
        d.getVar("PYTHON"),
        d.expand("${RECIPE_SYSROOT}${datadir}/pldm/pldm_fwup_pkg_creator.py"),
        d.expand("${B}/flash.fwpkg"),
        d.expand("${UNPACKDIR}/flash.json"),
        d.expand("${S}/${CALIPTRA_FLASH_OUT}"),
    ]
    subprocess.check_call(cmd)
}

do_deploy() {
    install -m 0644 ${S}/${CALIPTRA_FLASH_OUT} ${DEPLOYDIR}/axiado-flash-${MACHINE}.bin
    install -m 0644 ${B}/flash.fwpkg ${DEPLOYDIR}/axiado-flash-${MACHINE}.fwpkg
}

addtask do_prepare_keys after do_configure
addtask do_generate_digest after do_prepare_keys
addtask do_generate_signatures after do_generate_digest
addtask do_compile after do_generate_signatures
addtask do_generate_fwpkg after do_compile
addtask do_deploy after do_generate_fwpkg before do_build
