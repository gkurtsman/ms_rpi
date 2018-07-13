#!/bin/sh -e

mount /dev/sda1 /mnt/bigflash
FL=file-$(date +%Y%m%d_%H%M%S)
while date; do FL=file-$(date +%Y%m%d_%H%M%S); ms-record-play -r/mnt/bigflash/$FL; done
umount /dev/sda1

