#!/bin/bash
while echo "$0" > /dev/null; do LAST=`cat /var/opt/order.txt`; ONE=1; LAST=$(($LAST+$ONE));
FL=video_$LAST; sudo ms-record-play -r/mnt/bigflash/$FL; echo "$LAST" > /var/opt/order.txt;
sleep 1; done
