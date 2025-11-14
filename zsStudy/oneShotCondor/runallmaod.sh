#!/bin/bash
set -e

# Arguments from condor submit file
INFILE="$1"    # input file for a.py (e.g. root://... or file:/eos/...)
INDEX="$2"     # index to tag the output, e.g. 001, 002, ...
OUTPUT="$3"

echo "Running on host: $(hostname)"
echo "INFILE = $INFILE"
echo "INDEX  = $INDEX"
echo "PWD    = $(pwd)"

############################
#  Setup CMSSW environment #
############################

# Standard CMS setup on lxplus
export VO_CMS_SW_DIR=/cvmfs/cms.cern.ch
source $VO_CMS_SW_DIR/cmsset_default.sh

# EDIT THIS: use your actual CMSSW release and path
CMSSW_RELEASE=CMSSW_15_1_0_patch3
CMSSW_DIR=/afs/cern.ch/user/y/yuchenc/rawprime_zsStudy2025/CMSSW_15_1_0_patch3/src

cd "$CMSSW_DIR"
eval `scram runtime -sh`

# Go to Condor scratch directory (where input files are)
cd "$_CONDOR_SCRATCH_DIR"
echo "Now in $_CONDOR_SCRATCH_DIR"

####################################
#  Run the three cmsRun commands   #
####################################

# 1) a.py: produces a.root
cmsRun test_pset.py --infile="$INFILE" 

# 2) b.py: a.root -> b.root
cmsRun reco_step1_RAW2DIGI_L1Reco_RECO_PAT.py 

# 3) b.py again: a.root -> c.root
cmsRun reco_step2_RAW2DIGI_L1Reco_RECO_PAT.py --outputdir="$OUTPUT" --index="$INDEX"

# Rename c.root to carry the index
#mv reco_step1.root "reco_${INDEX}.root"

echo "Finished. Produced c_${INDEX}.root"
