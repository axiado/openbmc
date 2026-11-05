require provision.inc

PV = "1.0+dev"

SRCREV = "dd558d6a1cdb8bf413e9ab96ef4bda65f4f19d76"
SRCBRANCH = "release/release-0.18.0"
SRC_URI = "git://bitbucket.org/ax-engg/provision.git;protocol=https;branch=${SRCBRANCH}"
SRC_URI += "file://sign.txt"
# Make sure the mapping.txt is up-to-date
SRC_URI += "file://mapping.txt"
