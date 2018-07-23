#!/bin/bash
#systemctl start watchdog
mount | grep bigflash
if [ $? != 0 ]; then
	mount /dev/sda1 /mnt/bigflash
fi
while echo "$0" > /dev/null; do LAST=`cat /var/opt/order.txt`; ONE=1; LAST=$(($LAST+$ONE));
FL=video_$LAST; ms-record-play -r/mnt/bigflash/$FL; echo "$LAST" > /var/opt/order.txt;
umount /mnt/bigflash/;mount /dev/sda1 /mnt/bigflash/; done
