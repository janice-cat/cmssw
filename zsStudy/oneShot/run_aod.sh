mkdir -p script
mkdir -p log

for i in {0..25}; do
    cp hlt_cfg_step1_template.py "script/hlt_cfg_step1_PhysicsVRZeroBias${i}.py"
    cp hlt_cfg_step2_template.py "script/hlt_cfg_step2_PhysicsVRZeroBias${i}.py"
    cp reco_step1_RAW2DIGI_L1Reco_RECO_template.py "script/reco_step1_RAW2DIGI_L1Reco_RECO_PhysicsVRZeroBias${i}.py"
    cp reco_step2_RAW2DIGI_L1Reco_RECO_template.py "script/reco_step2_RAW2DIGI_L1Reco_RECO_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/hlt_cfg_step1_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/hlt_cfg_step2_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/reco_step1_RAW2DIGI_L1Reco_RECO_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/reco_step2_RAW2DIGI_L1Reco_RECO_PhysicsVRZeroBias${i}.py"
    
    cmd="cmsRun script/hlt_cfg_step1_PhysicsVRZeroBias${i}.py && \
         cmsRun script/hlt_cfg_step2_PhysicsVRZeroBias${i}.py && \
         cmsRun script/reco_step1_RAW2DIGI_L1Reco_RECO_PhysicsVRZeroBias${i}.py && \
         cmsRun script/reco_step2_RAW2DIGI_L1Reco_RECO_PhysicsVRZeroBias${i}.py"
    echo $cmd > log/PhysicsVRZeroBias${i}.log
    ( eval "$cmd" >> log/PhysicsVRZeroBias${i}.log 2>&1 ) &

done