#!/bin/bash
ONE=1
if [ -z $1 ]
then
	BAG_DIR_NAME=/mnt/bigflash
else
	BAG_DIR_NAME = $1
fi
BASE_BAG_DIR=(`basename BAG_DIR_NAME`)
mount | grep $BASE_BAG_DIR > /dev/null
if [ $? != 0 ]; then
	mount /dev/sda1 /mnt/bigflash
fi
function fname_create
{
	LAST=(`cat /var/opt/order.txt`)
	LAST=$(($LAST+$ONE))
	echo "LAST="$LAST
	echo "$LAST" > /var/opt/order.txt
	FL=video_$LAST
}
if [ ! -e /var/opt/rb.txt ];
then
	echo "0" > /var/opt/rb.txt
else
	RB=(`cat /var/opt/rb.txt`)
	RB=$(($RB + $ONE))
	echo "$RB" > /var/opt/rb.txt
fi
fname_create
echo "27" > /sys/class/gpio/export
echo "out" > /sys/class/gpio/gpio27/direction
echo "0" > /sys/class/gpio/gpio27/value
while ms-record-play -r$BAG_DIR_NAME/$FL; do
umount $BAG_DIR_NAME;

while ms_ping_wdt; do
vcgencmd measure_temp > /tmp/temperature.txt;
TMPR=(`cat /tmp/temperature.txt`)
TMPR=$(echo "$TMPR" | cut -f 1 -d "'")
TMPR=$(echo "$TMPR" | cut -f 2 -d "=")
LIM_TMPR=40
if [ $TMPR \< $LIM_TMPR ]; then
break;
fi
echo "1" > /sys/class/gpio/gpio27/value
done
echo "0" > /sys/class/gpio/gpio27/value

mount /dev/sda1 $BAG_DIR_NAME; fname_create;
done
