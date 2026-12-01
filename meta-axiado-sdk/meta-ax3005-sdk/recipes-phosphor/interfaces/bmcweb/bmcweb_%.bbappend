FILESEXTRAPATHS:append := ":${THISDIR}/files"

SRC_URI += "file://0001-Add-the-timeout-setting-for-update-task.patch"

EXTRA_OEMESON += "-Dupdate-service-task-timeout=10"
