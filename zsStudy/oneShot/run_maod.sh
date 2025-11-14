mkdir -p script
mkdir -p log

for i in {0..25}; do
    cp maod_step1_RAW2DIGI_L1Reco_RECO_PAT_template.py "script/maod_step1_RAW2DIGI_L1Reco_RECO_PAT_PhysicsVRZeroBias${i}.py"
    cp maod_step2_RAW2DIGI_L1Reco_RECO_PAT_template.py "script/maod_step2_RAW2DIGI_L1Reco_RECO_PAT_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/maod_step1_RAW2DIGI_L1Reco_RECO_PAT_PhysicsVRZeroBias${i}.py"
    sed -i "s/PhysicsVRZeroBias0/PhysicsVRZeroBias${i}/g" "script/maod_step2_RAW2DIGI_L1Reco_RECO_PAT_PhysicsVRZeroBias${i}.py"
    
    cmd="cmsRun script/maod_step1_RAW2DIGI_L1Reco_RECO_PAT_PhysicsVRZeroBias${i}.py && \
         cmsRun script/maod_step2_RAW2DIGI_L1Reco_RECO_PAT_PhysicsVRZeroBias${i}.py"
    echo $cmd > log/PhysicsVRZeroBias${i}_maod.log
    ( eval "$cmd" >> log/PhysicsVRZeroBias${i}_maod.log 2>&1 ) &

done