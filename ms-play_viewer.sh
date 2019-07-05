#!/bin/bash
if [ -z $1 ]; then
printf "usage: \n %s <directory name> <filename base> <file number (<PAR2PAR3.bag>)\n" $0
exit 1
fi

declare -i CNT_GOOD=0
declare -i CNT_BAD=0
declare FL1=$1$2$3.bag
echo file FL1 = "$FL1"
echo "$FL1" | cut -f 5 -d / | cut -f 2 -d _ | cut -f 1 -d .

#for FL in $1/* ; do FNA=$(echo "$FL" | cut -f 1 -d '.'); ms-record-play -p$FNA; done
for FL in `ls -f $1*.bag` ; do
echo "FL="$FL" ,FL1="$FL1
if [[ $FL < $FL1 ]] ; then
continue
fi
echo "ms-record_play -p $FL"
realsense-viewer $FL
if [[ $? -eq 0 ]]; then
CNT_GOOD=$CNT_GOOD+1
else
CNT_BAD=$CNT_BAD+1
fi
echo "CNT_GOOD="$CNT_GOOD ",CNT_BAD="$CNT_BAD
done
