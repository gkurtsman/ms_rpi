#!/bin/bash

LOG_F=/home/bor/Desktop/ms-record-play.log.txt
NUM_FL=/var/opt/order.txt
RB_COUNTER=/var/opt/rb.txt
DEV_DISK=/dev/sda1
LED_GPIO=27

function fname_create
{
	LAST=(`cat $NUM_FL`)
	LAST=$(($LAST+$ONE))
	echo "$LAST" > $NUM_FL
	FL=video_$LAST
}

function disk_space
{
#	US1=`df $DEV_DISK | sed '/Filesystem/d' | awk {'print $5'} | cut -d% -f1`
	US1=`df $DEV_DISK | sed '/Filesystem/d' | awk {'print $4'}`
	declare -i UI1=$US1
	declare -i LIM1=1048576	#1G
	echo "UI1="$UI1 ",LIM1="$LIM1 >> $LOG_F
	if [ $US1 -lt $LIM1 ]; then
		echo "disk_space ret=1" >> $LOG_F
		exit 1
	fi
	echo "disk_space ret=0" >> $LOG_F
	return 0
}

ONE=1
if [ -z $1 ]
then
	BAG_DIR_NAME=/mnt/bigflash
else
	echo "Parm 1="$1
	BAG_DIR_NAME = $1
fi
BASE_BAG_DIR=(`basename $BAG_DIR_NAME`)
mount | grep $BASE_BAG_DIR 2>> $LOG_F
if [ $? != 0 ]; then
	mount /dev/sda1 $BAG_DIR_NAME 2>> $LOG_F
	if [ $? != 0 ]; then
		mount /dev/sda1 $BAG_DIR_NAME 2>> $LOG_F
		if [ $? != 0 ]; then
			echo "cannot mount $BAG_DIR_NAME" >> $LOG_F
			systemctl reboot
			exit
		fi
	fi
fi

disk_space;
if [ $? -ne 0 ] ; then
	echo "overloading" "?="$? >> $LOG_F
	exit 1 ;
else
	echo "not overloading" >> $LOG_F
fi

if [ ! -e $RB_COUNTER ];
then
	echo "0" > $RB_COUNTER
else
	RB=(`cat $RB_COUNTER`)
	RB=$(($RB + $ONE))
	echo "$RB" > $RB_COUNTER
fi
fname_create
#echo "$LED_GPIO" > /sys/class/gpio/export
#echo "out" > /sys/class/gpio/gpio$LED_GPIO/direction
#echo "0" > /sys/class/gpio/gpio$LED_GPIO/value
while ms-record-play -r$BAG_DIR_NAME/$FL; do
#umount $BAG_DIR_NAME;

vcgencmd measure_temp > /tmp/temperature.txt;
TMPR=(`cat /tmp/temperature.txt`)
TMPR=$(echo "$TMPR" | cut -f 1 -d "'")
TMPR=$(echo "$TMPR" | cut -f 2 -d "=")
LIM_TMPR=90
if [ $TMPR \< $LIM_TMPR ]; then
echo "temp is low" $TMPR $LIM_TMPR >> $LOG_F
else
echo "temp is high" >> $LOG_F
#echo "1" > /sys/class/gpio/gpio$LED_GPIO/value
fi

sleep 12
disk_space;
if [ $? -ne 0 ] ; then
	echo "disk overloaded" >> $LOG_F
	umount $BAG_DIR_NAME
	exit 1
fi

#mount /dev/sda1 $BAG_DIR_NAME;
fname_create;
done
umount $BAG_DIR_NAME
