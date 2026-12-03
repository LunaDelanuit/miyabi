#!/bin/env bash
set -euo pipefail

IMAGE="build/miyabi.iso"
DRIVE="/dev/sdb"

echo "IMAGE:  $IMAGE"
echo "TARGET: $DRIVE"
echo

if [[ ! -b "$DRIVE" ]]; then
    echo "TARGET is not a block device: $DRIVE"
    exit 1
fi

echo "WARNING; ALL DATA ON $DRIVE WILL BE ERASED!"
echo
lsblk -o NAME,SIZE,MODEL,TRAN,MOUNTPOINTS "$DRIVE"
echo

read -r -p "Type $DRIVE to confirm: " CONFIRM

if [[ "$CONFIRM" != "$DRIVE" ]]; then
    echo "No match. Aborting..."
    exit 1
fi

echo
echo "Unmounting mounted partitions..."

while read -r PARTITON; do
    sudo umount "$PARTITION"
done < <(lsblk -lnpo NAME,MOUNTPOINT "$DRIVE" | awk '$2 != "" {print $1}')

echo
echo "Writing Miyabi to $DRIVE..."
sudo dd if="$IMAGE" of="$DRIVE" bs=4M status=progress conv=fsync

sync

echo
echo "Miyabi written. Let's hope you didn't do the wrong drive!"
