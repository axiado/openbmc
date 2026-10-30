#!/bin/bash

GADGET_BASE=/sys/kernel/config/usb_gadget

function which_dev()
{
    local in_use
    in_use="$(cat $GADGET_BASE/*/UDC)"
    cd /sys/class/udc
    for D in *; do
        case "$in_use" in
            *"$D"*) ;;
            *) echo "$D"; return 0 ;;
        esac
    done
    return 1
}

cd /sys/kernel/config/usb_gadget/

mkdir axiado
cd axiado/

echo 0x0955 > idVendor
echo 0xCF11 > idProduct
echo 0x0100 > bcdDevice
echo 0x0200 > bcdUSB
echo high-speed > max_speed

echo 0xEF > bDeviceClass
echo 0x02 > bDeviceSubClass
echo 0x01 > bDeviceProtocol

mkdir -p strings/0x0409
echo "40dcefac78a2" > strings/0x0409/serialnumber
echo "OpenBMC" > strings/0x0409/manufacturer
echo "OpenBMC ECM + LSTP Device" > strings/0x0409/product

mkdir configs/c.1
mkdir -p configs/c.1/strings/0x0409
echo "ECM + LSTP" > configs/c.1/strings/0x0409/configuration
echo 120 > configs/c.1/MaxPower
echo 0xc0 > configs/c.1/bmAttributes

mkdir functions/lstp.0
ln -s functions/lstp.0 configs/c.1/lstp.0

mkdir functions/ecm.usbnet
echo 72:45:77:AA:F7:88 > functions/ecm.usbnet/dev_addr
echo 72:45:77:AA:F7:89 > functions/ecm.usbnet/host_addr
ln -s functions/ecm.usbnet configs/c.1

dev=$(which_dev)
echo "$dev" > UDC
