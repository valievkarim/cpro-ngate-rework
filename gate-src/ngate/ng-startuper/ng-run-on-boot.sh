#!/bin/bash

echo "Running on-boot scenarios..."
/bin/run-parts --report /opt/ngate/ng-startuper/run-on-boot.d
echo "On-boot done"
