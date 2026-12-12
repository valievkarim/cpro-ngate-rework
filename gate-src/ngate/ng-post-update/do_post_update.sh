#!/bin/bash

if [ $# -lt 1 ]; then
  echo "$0: not enough arguments"
  echo "Usage: $0 (early|late)"
  exit 2
elif [ $# -gt 1 ]; then
  echo "$0: too many arguments"
  echo "Usage: $0 (early|late)"
  exit 2
elif [ "$1" != "early" ] && [ "$1" != "late" ]; then
  echo "$0: wrong post update stage"
  echo "Usage: $0 (early|late)"
  exit 2
fi

STAGE=$1
CUR_DATETIME=`/bin/date '+%Y%m%d%H%M%S'`

if [ -f /opt/ngate/version.txt ]; then
  VERSION=$(cat /opt/ngate/version.txt)
else
  echo "Could not find current software version"
  exit 3
fi

if [ ! -d /data/config/post-update/ ]; then
  mkdir -p /data/config/post-update/
fi

if [ ! -f /data/config/post-update/applied-$STAGE.txt ]; then
  touch /data/config/post-update/applied-$STAGE.txt
fi

if [ -z $(grep $VERSION /data/config/post-update/applied-$STAGE.txt) ]; then
  if [ -d /opt/ngate/ng-post-update/$STAGE.d ]; then
    echo "Running $STAGE post update scripts"
    mkdir -p /var/log/ngate/post-update/
    /bin/run-parts --report /opt/ngate/ng-post-update/$STAGE.d > /var/log/ngate/post-update/update-$VERSION-applied-$STAGE-$CUR_DATETIME.txt 2>&1
  fi

  echo "$VERSION" >> /data/config/post-update/applied-$STAGE.txt
fi

