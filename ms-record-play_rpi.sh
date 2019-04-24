#!/bin/bash

LOG_F=/home/bor/Desktop/ms-record-play.log.txt
echo "======================== RPI ===============================" >> $LOG_F
date >> $LOG_F
NUM_FL=/var/opt/order.txt
RB_COUNTER=/var/opt/rb.txt
DEV_DISK=/dev/sda1
PROG_DIR=/home/bor/Develop/ms_rpi/ms_record_play
HEAT_GPIO_PIN=18
echo 'cd = '`ls $PROG_DIR/../../ms_rpi -ld | cut -d\> -f2` >> $LOG_F 
declare RB

function fname_create
{
	LAST=(`cat $NUM_FL`)
	LAST=$(($LAST+$ONE))
	echo "$LAST" > $NUM_FL
	FL="videoRPI_$LAST"_$RB
}

function disk_space
{
#	US1=`df $DEV_DISK | sed '/Filesystem/d' | awk {'print $5'} | cut -d% -f1`
	US1=`df $DEV_DISK | sed '/Filesystem/d' | awk {'print $4'}`
	declare -i UI1=$US1
	declare -i LIM1=1048576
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
	echo "Parm 1="$1 >> $LOG_F
	BAG_DIR_NAME=$1
fi
BASE_BAG_DIR=(`basename $BAG_DIR_NAME`)
mount | grep $BASE_BAG_DIR >> $LOG_F
if [ $? != 0 ]; then
	sleep 2
	mount $DEV_DISK $BAG_DIR_NAME 2>> $LOG_F
	if [ $? != 0 ]; then
		sleep 2
		mount $DEV_DISK $BAG_DIR_NAME 2>> $LOG_F
		if [ $? != 0 ]; then
			echo "cannot mount $BAG_DIR_NAME" >> $LOG_F
			exit
		fi
	fi
fi

disk_space;
if [ $? != 0 ] ; then
	exit 1 ;
fi
echo "df first" >> $LOG_F
df $DEV_DISK >> $LOG_F

if [ ! -e $RB_COUNTER ];
then
	echo "0" > $RB_COUNTER
else
	RB=(`cat $RB_COUNTER`)
	RB=$(($RB + $ONE))
	echo "$RB" > $RB_COUNTER
fi
fname_create
cp $LOG_F $BAG_DIR_NAME 
echo $HEAT_GPIO_PIN > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio$HEAT_GPIO_PIN/direction
while ms-record-play -r$BAG_DIR_NAME/$FL.bag 1>>$LOG_F 2>&1; do
echo "ms-record-play ret int="$? >> $LOG_F

disk_space;
if [ $? != 0 ] ; then
	echo "disk overloaded" >> $LOG_F
	echo "ms-record-play_rpi.sh, disk overloaded"
	exit 1
fi

vcgencmd measure_temp > /tmp/temperature.txt;
TMPR=(`cat /tmp/temperature.txt`)
TMPR=$(echo "$TMPR" | cut -f 1 -d "'")
TMPR=$(echo "$TMPR" | cut -f 2 -d "=")
TMPR=$(echo "$TMPR" | cut -f 1 -d ".")
declare -i TMPRI=$TMPR
declare -i LIM_TMPR=90
if [ $TMPRI -gt $LIM_TMPR ]; then
	echo "temp is high" >> $LOG_F
fi

# cp $LOG_F $BAG_DIR_NAME 
fname_create;
done
echo "ms-record-play ret ext="$? >> $LOG_F
df $DEV_DISK >> $LOG_F
cp $LOG_F $BAG_DIR_NAME 
