#!/bin/sh -e

mount /dev/sda1 /mnt/bigflash
FL=file-$(date +%Y%m%d_%H%M%S)
while ms-record-play -r$FL; do FL=file-$(date +%Y%m%d_%H%M%S); done

