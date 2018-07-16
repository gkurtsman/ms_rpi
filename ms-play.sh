#!/bin/bash
for FL in $1/* ; do FNA=$(echo "$FL" | cut -f 1-5 -d '.'); ms-record-play -p$FNA; done
