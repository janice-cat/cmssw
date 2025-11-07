#!/bin/bash

mkdir -p script
for i in {0..25}; do
    cp hlt_cfg_template.py "script/hlt_cfg_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/hlt_cfg_PhysicsVRZeroBias${i}.py"
    cmsRun "script/hlt_cfg_PhysicsVRZeroBias${i}.py"
done