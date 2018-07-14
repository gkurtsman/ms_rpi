#!/bin/bash
while echo "$0" > /dev/null; do sleep 2; FL=file-$(date +%Y%m%d_%H%M%S); sudo ms-record-play -r/mnt/bigflash/$FL; done
