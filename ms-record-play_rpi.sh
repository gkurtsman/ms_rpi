#!/bin/bash
ONE=1
if [ -z $1 ]
then
	BAG_DIR_NAME=/mnt/bigflash
else
	echo "Parm 1="$1
	BAG_DIR_NAME = $1
fi
BASE_BAG_DIR=(`basename $BAG_DIR_NAME`)
mount | grep $BASE_BAG_DIR 2>> /home/bor/Desktop/ms-record-play.log.txt
if [ $? != 0 ]; then
	mount /dev/sda1 $BAG_DIR_NAME 2>> /home/bor/Desktop/ms-record-play.log.txt
	if [ $? != 0 ]; then
		mount /dev/sda1 $BAG_DIR_NAME 2>> /home/bor/Desktop/ms-record-play.log.txt
		if [ $? != 0 ]; then
			echo "cannot mount $BAG_DIR_NAME" >> /home/bor/Desktop/ms-record-play.log.txt
			exit
		fi
	fi
fi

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
#umount $BAG_DIR_NAME;

vcgencmd measure_temp > /tmp/temperature.txt;
TMPR=(`cat /tmp/temperature.txt`)
TMPR=$(echo "$TMPR" | cut -f 1 -d "'")
TMPR=$(echo "$TMPR" | cut -f 2 -d "=")
LIM_TMPR=90
if [ $TMPR \< $LIM_TMPR ]; then
echo "temp is low" $TMPR $LIM_TMPR >> /home/bor/Desktop/ms-record-play.log.txt
else
echo "temp is high" >> /home/bor/Desktop/ms-record-play.log.txt
echo "1" > /sys/class/gpio/gpio27/value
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
