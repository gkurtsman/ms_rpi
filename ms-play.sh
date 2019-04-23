#!/bin/bash
if [ -z $1 ]; then
printf "usage: \n %s <directory name> <file number (video_PAR2.bag>)\n" $0
exit 1
fi

declare -i CNT_GOOD=0
declare -i CNT_BAD=0
declare FL1=$1video_$2.bag
echo "$FL1" | cut -f 5 -d / | cut -f 2 -d _ | cut -f 1 -d .

#for FL in $1/* ; do FNA=$(echo "$FL" | cut -f 1 -d '.'); ms-record-play -p$FNA; done
for FL in `ls -f $1*.bag` ; do
if [[ $FL < $FL1 ]] ; then
echo $FL
continue
fi
#FNA=$(echo "$FL" | cut -f 1 -d '.')
#echo "ms-record_play -p$FNA"
echo "ms-record_play -p $FL"
ms-record-play -p $FL
if [[ $? -eq 0 ]]; then
CNT_GOOD=$CNT_GOOD+1
else
CNT_BAD=$CNT_BAD+1
fi
echo "CNT_GOOD="$CNT_GOOD ",CNT_BAD="$CNT_BAD
done
