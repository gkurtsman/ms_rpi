#!/bin/bash
#systemctl start watchdog
if [(`mount | grep bigflash`)]; then
	mount /dev/sdc1 /mnt/bigflash
fi
while echo "$0" > /dev/null; do LAST=`cat /var/opt/order.txt`; ONE=1; LAST=$(($LAST+$ONE));
FL=video_$LAST; ms-record-play -r/mnt/bigflash/$FL; echo "$LAST" > /var/opt/order.txt;
umount /mnt/bigflash/;mount /mnt/bigflash/; done
