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
	US1=`df $DEV_DISK | sed '/Filesystem/d' | awk {'print $5'} | cut -d% -f1`
	LIM1=87
	if [ $US1 \> $LIM1 ]; then
		echo "disk_space ret=1"
		return 1
	fi
	echo "disk_space ret=0"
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

<<<<<<< HEAD
disk_space
if [ $? \= 1 ];
then
	echo "overloading"
	exit 1
fi

if [ ! -e $RB_COUNTER ];
=======
function fname_create
{
	LAST=(`cat /var/opt/order.txt`)
	LAST=$(($LAST+$ONE))
	echo "$LAST" > /var/opt/order.txt
	FL=video_$LAST
}

function disk_space
{
	US1=`df /dev/sda1 | sed '/Filesystem/d' | awk {'print $5'} | cut -d% -f1`
	LIM1=87
	echo "LIM1="$LIM1 "US1="$US1
	if [ $US1 \> $LIM1 ]; then
		echo "return 1"
		exit;
	fi
}

disk_space;
#if [ $? ] ; then
#	exit 1;
#fi
echo "yy"
if [ ! -e /var/opt/rb.txt ];
>>>>>>> a29f75ef71bacd2a9e9ffa69df4b9a0ae5a805c4
then
	echo "0" > $RB_COUNTER
else
	RB=(`cat $RB_COUNTER`)
	RB=$(($RB + $ONE))
	echo "$RB" > $RB_COUNTER
fi
fname_create
echo "$LED_GPIO" > /sys/class/gpio/export
echo "out" > /sys/class/gpio/gpio$LED_GPIO/direction
echo "0" > /sys/class/gpio/gpio$LED_GPIO/value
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
echo "1" > /sys/class/gpio/gpio$LED_GPIO/value
fi

#mount /dev/sda1 $BAG_DIR_NAME;
sleep 12
fname_create;
disk_space;
if [ $? ] ; then
	echo "disk overloaded" > $LOG_F
	break;
fi
done
umount $BAG_DIR_NAME
