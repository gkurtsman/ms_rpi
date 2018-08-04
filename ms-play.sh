#!/bin/bash
if [ -z $1 ]; then
printf "usage: \n %s <directory name>\n" $0
exit 1
fi

#for FL in $1/* ; do FNA=$(echo "$FL" | cut -f 1 -d '.'); ms-record-play -p$FNA; done
for FL in $1/* ; do echo "realsense-viewer "$FL; realsense-viewer $FL; done
