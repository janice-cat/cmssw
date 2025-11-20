### Tracker-ZS run (399471)
cmsRun dump_rawprime.py n=500 \
inputFiles=/store/hidata/HIRun2025A/HIPhysicsRawPrime0/RAW/v1/000/399/471/00000/0940d8bd-2dd9-4fa2-8450-3adeac2b7127.root \
outputFile=/eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawprime_run399471.root

# cmsRun dump_rawsecond.py n=5 \
# inputFiles=/store/hidata/HIRun2025A/HIPhysicsRawSecond/RAW/v1/000/399/471/00000/6417a807-a315-40e9-8435-f569278c77da.root \
# outputFile=/eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawsecond_run399471.root

### Hyrbid run (choose 399543)
cmsRun dump_rawprime.py n=500 \
inputFiles=/store/hidata/HIRun2025A/HIPhysicsRawPrime0/RAW/v1/000/399/543/00000/0003df2e-46ff-4566-a935-5b7ac258f76e.root \
outputFile=/eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawprime_run399543.root

# cmsRun dump_rawsecond.py n=5 \
# inputFiles=/store/hidata/HIRun2025A/HIPhysicsRawSecond/RAW/v1/000/399/543/00000/0ccae0bf-69d7-493c-92de-046f1e630be2.root \
# outputFile=/eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawsecond_run399543.root


cd test/plottingMacro/
mkdir -p img/
g++ `root-config --cflags --glibs` plotCluster.cc -o plotCluster
./plotCluster /eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawprime_run399471.root \
              dump_rawprime rawprime_run399471
# ./plotCluster /eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawsecond_run399471.root \
#               dump_rawsecond rawsecond_run399471

./plotCluster /eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawprime_run399543.root \
              dump_rawprime rawprime_run399543
# ./plotCluster /eos/cms/store/group/phys_heavyions/yuchenc/localProduction/dump_rawsecond_run399543.root \
#               dump_rawsecond rawsecond_run399543

