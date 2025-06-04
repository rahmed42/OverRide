#!/bin/bash

kvm=""

if [ $(arch) != "arm64" ]; then
	kvm="-enable-kvm -cpu host"
	echo "[$(arch)] kvm enabled"
else
	kvm="-accel tcg,tb-size=512"
	echo "[$(arch)] no kvm"
fi

ISO=""

if [ "$USER" = "rahmed" ]; then
	# Check if we are on macOS or Linux
	if [ "$(uname)" = "Darwin" ]; then
		echo "Running on macOS"
        ISO="/Users/rahmed/VMs/OverRide.iso"
    elif [ "$(uname)" = "Linux" ]; then
		echo "Running on Linux"
        ISO="/home/rahmed/Documents/Apps/OverRide.iso"
    else
        echo "Unsupported operating system."
        exit 1
    fi
elif [ "$USER" = "hboukhor" ]; then
	ISO="/goinfre/hboukhor/OverRide.iso"
else
	exit 1
fi

qemu-system-x86_64 \
	-machine q35 \
	-smp 4 \
	$kvm \
	-m 4G \
	-netdev user,id=vmnic,hostname=lfshost,hostfwd=tcp::42420-:4242 \
	-device virtio-net,netdev=vmnic \
	-device virtio-rng-pci \
	-cdrom "$ISO"

#	-net nic,model=virtio \