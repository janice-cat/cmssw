#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include <functional>
#include <cassert>

#include "TFile.h"
#include "TDirectoryFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TH1F.h"
#include "TH2F.h"
#include "TGraphErrors.h"
#include "TStopwatch.h"
#include "TMath.h"

#include "TCanvas.h"
#include "TStyle.h"
#include "TLegend.h"
#include "TLatex.h"
#include "TLine.h"
#include "TError.h"

using namespace std;

template<class T>
void PlotStyle(T* h)
{
	//fonts
    int defaultFont       = 43;
    float x_title_size    = 28;
    float y_title_size    = 28;

    float x_title_offset  = 1.5;
    float y_title_offset  = 2.1;

    float label_size      = 28;
    float label_offset    = 0.013;

	h->GetXaxis()->SetLabelFont(defaultFont);
	h->GetXaxis()->SetTitleFont(defaultFont);
	h->GetYaxis()->SetLabelFont(defaultFont);
	h->GetYaxis()->SetTitleFont(defaultFont);
	h->GetZaxis()->SetLabelFont(defaultFont);
	h->GetZaxis()->SetTitleFont(defaultFont);

	// gStyle->SetTitleFontSize(16);
	h->SetTitleOffset  (0);


	h->GetYaxis()->SetTitleOffset  (y_title_offset);
	h->GetYaxis()->CenterTitle();
	h->GetYaxis()->SetTitleSize    (x_title_size);
	h->GetYaxis()->SetLabelOffset  (label_offset);
	h->GetYaxis()->SetLabelSize    (label_size);
	h->GetYaxis()->SetNdivisions(508);

	h->GetXaxis()->SetTitleOffset  (1.2);
	h->GetXaxis()->CenterTitle();
	h->GetXaxis()->SetTitleSize    (x_title_size);
	h->GetXaxis()->SetLabelOffset  (label_offset);
	h->GetXaxis()->SetLabelSize    (label_size);
	h->GetXaxis()->SetNdivisions(508);

	h->GetZaxis()->SetTitleOffset  (1.2);
	h->GetZaxis()->CenterTitle();
	h->GetZaxis()->SetTitleSize    (x_title_size);
	h->GetZaxis()->SetLabelOffset  (label_offset);
	h->GetZaxis()->SetLabelSize    (label_size);
	h->GetZaxis()->SetNdivisions(508);

	h->SetLineWidth(2);
	// h->SetMinimum(-0.001);

}


void formatLegend(TLegend* leg, double textsize=27)
{
        leg->SetBorderSize(0);
        leg->SetTextFont(43);
        leg->SetTextSize(textsize);
        leg->SetFillStyle(0);
        leg->SetFillColor(0);
        leg->SetLineColor(0);
}

struct cluster{
	int idx;
	unsigned int event;
	int run;
	int lumi;

	// for approxCluster
	uint32_t    detId;
	uint16_t    firstStrip;
	uint16_t    endStrip;
	float       barycenter;
	uint16_t    size;
	int         charge;

	int      	matchLevel; // 1: exact 
							// 2: having overlap

	cluster(): idx(0), event(0), run(0), lumi(0), detId(0), 
		  firstStrip(0), endStrip(0), barycenter(0.), size(0), charge(0),
		  matchLevel(-1) {};
	cluster(int in_idx,
			unsigned int in_event,
			int in_run,
			int in_lumi,
			// for approxCluster
			uint32_t    in_detId,
			uint16_t    in_firstStrip,
			uint16_t    in_endStrip,
			float       in_barycenter,
			uint16_t    in_size,
			int in_charge) :
			idx(in_idx),
			event(in_event),
			run(in_run),
			lumi(in_lumi),
			  // for approxCluster
			detId(in_detId),
			firstStrip(in_firstStrip),
			endStrip(in_endStrip),
			barycenter(in_barycenter),
			size(in_size),
			charge(in_charge),
			matchLevel(-1) {};

	void print()
	{
		cout << "idx: " << idx <<
				", event: " << event <<
				", run: " << run <<
				", lumi: " << lumi <<

				", detId: " << detId <<
				", firstStrip: " << firstStrip <<
				", endStrip: " << endStrip <<
				", barycenter: " << barycenter <<
				", size: " << size <<
				", charge: " << charge << 
				", matchLevel: " << matchLevel << endl;
	}

};

int main(int argc, char const *argv[])
{
	string expTag(argv[1]);
	// bool faster = (argc<=2)? true: atoi(argv[2]);

	/* *******************************
	 * 0.2 Loading clusters & dead strips
	 * *******************************/
	TFile* f1   		= TFile::Open("/eos/cms/store/group/phys_heavyions/yuchenc/TrackZS/2025trackerZSCommissioning/oneShot/dump_rawprime_hybridZS_PhysicsHITrackerNZS0.root", "read");
	TDirectoryFile* _1  	= (TDirectoryFile*) f1->Get("sep19_2_1_dump_rawprime");
	TTree* hybTree= (TTree*) _1->Get("onlineClusterTree");

	TFile* f2   		= TFile::Open("/eos/cms/store/group/phys_heavyions/yuchenc/TrackZS/2025trackerZSCommissioning/oneShot/dump_rawprime_FEDlikeZS_PhysicsHITrackerNZS0.root", "read");
	TDirectoryFile* _2  	= (TDirectoryFile*) f2->Get("sep19_2_1_dump_rawprime");
	TTree* fedTree= (TTree*) _2->Get("onlineClusterTree");

	// TFile* f3   		= TFile::Open("/afs/cern.ch/user/y/yuchenc/rawprime_zsStudy/CMSSW_14_1_4/src/AnalysisTools/TrackerReadout/hybridZS/baselines_hltSiStripRawToDigi_ZeroSuppressed.root", "read");
	// TDirectoryFile* hyb_RawToDigi       = (TDirectoryFile*) f3->Get("hybridAna/Digis");
	// TFile* f4   		= TFile::Open("/afs/cern.ch/user/y/yuchenc/rawprime_zsStudy/CMSSW_14_1_4/src/AnalysisTools/TrackerReadout/hybridZS/baselines_hltSiStripZeroSuppression_ZeroSuppressed.root", "read");
	// TDirectoryFile* hyb_ZeroSuppression = (TDirectoryFile*) f4->Get("hybridAna/Digis");

	// TFile* f5   		= TFile::Open("/afs/cern.ch/user/y/yuchenc/rawprime_zsStudy/CMSSW_14_1_4/src/AnalysisTools/TrackerReadout/FEDlikeZS/baselines_hltSiStripRawToDigi_ZeroSuppressed.root", "read");
	// TDirectoryFile* fed_RawToDigi       = (TDirectoryFile*) f5->Get("hybridAna/Digis");
	// TFile* f6   		= TFile::Open("/afs/cern.ch/user/y/yuchenc/rawprime_zsStudy/CMSSW_14_1_4/src/AnalysisTools/TrackerReadout/FEDlikeZS/baselines_hltSiStripZeroSuppression_ZeroSuppressed.root", "read");
	// TDirectoryFile* fed_ZeroSuppression = (TDirectoryFile*) f6->Get("hybridAna/Digis");

    int plotEvent = 57219271;
    // int plotDetId = 369125773;
    // int plotDetId = 369137030;
    // int plotDetId = 369137145;
    // int plotDetId = 369142365;
    // int plotDetId = 369174804;
    // int plotDetId = 402664206;
    // int plotDetId = 436229334;
    // int plotDetId = 436282628;
    // int plotDetId = 436294296;
    int plotDetId = 470115141;

    const static int nMax = 80000;
	////// for rawprime
	unsigned int hyb_event;
	int hyb_run;
	int hyb_lumi;

	// for approxCluster
	uint32_t    hyb_detId;
	uint16_t    hyb_firstStrip;
	uint16_t    hyb_endStrip;
	float       hyb_barycenter;
	uint16_t    hyb_size;
	int         hyb_charge;

	float       hyb_hitX[nMax];
	float       hyb_hitY[nMax];
	uint16_t    hyb_channel[nMax];
	uint16_t    hyb_adc[nMax];

	// for reference of approxCluster
	uint16_t    hyb_ref_firstStrip;
	uint16_t    hyb_ref_endStrip;
	float       hyb_ref_barycenter;
	uint16_t    hyb_ref_size;
	int         hyb_ref_charge;

	float       hyb_ref_hitX[nMax];
	float       hyb_ref_hitY[nMax];
	uint16_t    hyb_ref_channel[nMax];
	uint16_t    hyb_ref_adc[nMax];

	////// for raw
	unsigned int fed_event;
	int fed_run;
	int fed_lumi;

	// for stripCluster
	uint32_t    fed_detId;
	uint16_t    fed_firstStrip;
	uint16_t    fed_endStrip;
	float       fed_barycenter;
	uint16_t    fed_size;
	int         fed_charge;

	float       fed_hitX[nMax];
	float       fed_hitY[nMax];
	uint16_t    fed_channel[nMax];
	uint16_t    fed_adc[nMax];

	// for reference of approxCluster
	uint16_t    fed_ref_firstStrip;
	uint16_t    fed_ref_endStrip;
	float       fed_ref_barycenter;
	uint16_t    fed_ref_size;
	int         fed_ref_charge;

	float       fed_ref_hitX[nMax];
	float       fed_ref_hitY[nMax];
	uint16_t    fed_ref_channel[nMax];
	uint16_t    fed_ref_adc[nMax];


	hybTree->SetBranchAddress("event", &hyb_event);
	hybTree->SetBranchAddress("run",   &hyb_run);
	hybTree->SetBranchAddress("lumi",  &hyb_lumi);

	hybTree->SetBranchAddress("detId", &hyb_detId);
	hybTree->SetBranchAddress("firstStrip", &hyb_firstStrip);
	hybTree->SetBranchAddress("endStrip", &hyb_endStrip);
	hybTree->SetBranchAddress("barycenter", &hyb_barycenter);
	hybTree->SetBranchAddress("size", &hyb_size);
	hybTree->SetBranchAddress("charge", &hyb_charge);

	hybTree->SetBranchAddress("x", hyb_hitX);
	hybTree->SetBranchAddress("y", hyb_hitY);
	hybTree->SetBranchAddress("channel", hyb_channel);
	hybTree->SetBranchAddress("adc", hyb_adc);

	hybTree->SetBranchAddress("ref_firstStrip", &hyb_ref_firstStrip);
	hybTree->SetBranchAddress("ref_endStrip", &hyb_ref_endStrip);
	hybTree->SetBranchAddress("ref_barycenter", &hyb_ref_barycenter);
	hybTree->SetBranchAddress("ref_size", &hyb_ref_size);
	hybTree->SetBranchAddress("ref_charge", &hyb_ref_charge);

	hybTree->SetBranchAddress("ref_x", hyb_ref_hitX);
	hybTree->SetBranchAddress("ref_y", hyb_ref_hitY);
	hybTree->SetBranchAddress("ref_channel", hyb_ref_channel);
	hybTree->SetBranchAddress("ref_adc", hyb_ref_adc);


	fedTree->SetBranchAddress("event", &fed_event);
	fedTree->SetBranchAddress("run",   &fed_run);
	fedTree->SetBranchAddress("lumi",  &fed_lumi);

	fedTree->SetBranchAddress("detId", &fed_detId);
	fedTree->SetBranchAddress("firstStrip", &fed_firstStrip);
	fedTree->SetBranchAddress("endStrip", &fed_endStrip);
	fedTree->SetBranchAddress("barycenter", &fed_barycenter);
	fedTree->SetBranchAddress("size", &fed_size);
	fedTree->SetBranchAddress("charge", &fed_charge);

	fedTree->SetBranchAddress("x", fed_hitX);
	fedTree->SetBranchAddress("y", fed_hitY);
	fedTree->SetBranchAddress("channel", fed_channel);
	fedTree->SetBranchAddress("adc", fed_adc);

    fedTree->SetBranchAddress("ref_firstStrip", &fed_ref_firstStrip);
	fedTree->SetBranchAddress("ref_endStrip", &fed_ref_endStrip);
	fedTree->SetBranchAddress("ref_barycenter", &fed_ref_barycenter);
	fedTree->SetBranchAddress("ref_size", &fed_ref_size);
	fedTree->SetBranchAddress("ref_charge", &fed_ref_charge);

	fedTree->SetBranchAddress("ref_x", fed_ref_hitX);
	fedTree->SetBranchAddress("ref_y", fed_ref_hitY);
	fedTree->SetBranchAddress("ref_channel", fed_ref_channel);
	fedTree->SetBranchAddress("ref_adc", fed_ref_adc);

	map< int, map< int, map<int, cluster> > > fed_dict; 	// event, detId, idx
	map< int, map< int, map<int, cluster> > > hyb_dict; 	// event, detId, idx
	map<int, int> 	matched_fedcl2hybcl;
	vector<cluster>  	unmatched_fedcls;
	vector<cluster>  	unmatched_hybcls;

	TCanvas *canv0 = new TCanvas("canv0", "canv0", 600*3, 600*1);
	gStyle->SetOptTitle(0);
	gStyle->SetOptStat(0);
	gErrorIgnoreLevel = kWarning;
	canv0->Divide(3,1,0.001,0.001);

	TH1F * h_size_tot_fed      = new TH1F( "FED-like", 
	                                    "; size; yield",  
	                                    135, 0., 135. );
	TH1F * h_charge_tot_fed     = new TH1F( "FED-like", 
	                                    "; charge; yield",  
	                                    100, 0., 700. );
	TH1F * h_barycenter_tot_fed = new TH1F( "FED-like", 
	                                    "; barycenter; yield",  
	                                    100, 0., 950. );

	TH1F * h_size_tot_hyb      = new TH1F( "Hybrid", 
	                                    "; size; yield",  
	                                    135, 0., 135. );
	TH1F * h_charge_tot_hyb     = new TH1F( "Hybrid", 
	                                    "; charge; yield",  
	                                    100, 0., 700. );
	TH1F * h_barycenter_tot_hyb = new TH1F( "Hybrid", 
	                                    "; barycenter; yield",  
	                                    100, 0., 950. );

	const Int_t fed_nEntries = fedTree->GetEntries();
	for (int fed_idx = 0; fed_idx < fed_nEntries; ++fed_idx)
	{
		if(fed_idx%1000000 == 0) std::cout << "Scanning FED-like clusters: " << fed_idx << "/" << fed_nEntries << std::endl;
		fedTree->GetEntry(fed_idx);

		fed_dict[ fed_event ][ fed_detId ][ fed_idx ] = cluster( fed_idx, fed_event, fed_run, fed_lumi,
												fed_detId, fed_firstStrip, fed_endStrip, fed_barycenter,
												fed_size, fed_charge );
	}


	const Int_t hyb_nEntries = hybTree->GetEntries();
	for (int hyb_idx = 0; hyb_idx < hyb_nEntries; ++hyb_idx)
	{
		if(hyb_idx%1000000 == 0) std::cout << "Scanning hybrid clusters: " << hyb_idx << "/" << hyb_nEntries << std::endl;
		hybTree->GetEntry(hyb_idx);

		if (fed_dict.find(hyb_event)==fed_dict.end()) continue;

		hyb_dict[ hyb_event ][ hyb_detId ][ hyb_idx ] = cluster( hyb_idx, hyb_event, hyb_run, hyb_lumi,
												hyb_detId, hyb_firstStrip, hyb_endStrip, hyb_barycenter,
												hyb_size, hyb_charge );
		h_size_tot_hyb->Fill( hyb_size );
		h_charge_tot_hyb->Fill( hyb_charge );
		h_barycenter_tot_hyb->Fill( hyb_barycenter );
	}

    int count_event = 0;
	for (auto it = fed_dict.cbegin(); it != fed_dict.cend() /* not hoisted */; /* no increment */)
	{
		if (hyb_dict.find(it->first)==hyb_dict.end())
		{
			// printf("[Error] Unexpected, found unmatched event in raw!\n"); // temp, only for 09/21
			fed_dict.erase(it++);    // or "it = m.erase(it)" since C++11
		}
		else
		{
			for (auto& _fedcls_perEvt_perDetId: it->second) 
			{
				for (auto& _fedcl: _fedcls_perEvt_perDetId.second) 
				{
					cluster fedcl(_fedcl.second);
					h_size_tot_fed->Fill( fedcl.size );
					h_charge_tot_fed->Fill( fedcl.charge );
					h_barycenter_tot_fed->Fill( fedcl.barycenter);
				}
			}

            count_event++;
			++it;
		}
	}

    printf("[Summary] Collected total %d matched events!\n", count_event);

	/* *******************************
	 * 1.0 Plotting total cluster distributions (matched events)
	 * *******************************/
	canv0->cd(1);	
	canv0->GetPad(1)->SetMargin (0.18, 0.05, 0.15, 0.05);
	PlotStyle(h_size_tot_hyb); h_size_tot_hyb->SetLineColor(kBlue); 	h_size_tot_hyb->Draw("");
	PlotStyle(h_size_tot_fed); h_size_tot_fed->SetLineWidth(0); h_size_tot_fed->SetFillColorAlpha(kBlack, 0.5); h_size_tot_fed->SetLineColorAlpha(kBlack, 0.5);  	h_size_tot_fed->Draw("same");
	gPad->SetLogy(1);
    TLegend* leg0 = canv0->GetPad(1)->BuildLegend(.4, .6, .85, .8);
	formatLegend(leg0);
	canv0->cd(2);	
	canv0->GetPad(2)->SetMargin (0.18, 0.05, 0.15, 0.05);
	gPad->SetLogy(0);
	PlotStyle(h_charge_tot_hyb); h_charge_tot_hyb->SetLineColor(kBlue); 	h_charge_tot_hyb->Draw("");
	PlotStyle(h_charge_tot_fed); h_charge_tot_fed->SetLineWidth(0); h_charge_tot_fed->SetFillColorAlpha(kBlack, 0.5); h_charge_tot_fed->SetLineColorAlpha(kBlack, 0.5); 	h_charge_tot_fed->Draw("same");
	canv0->cd(3);	
	canv0->GetPad(3)->SetMargin (0.18, 0.05, 0.15, 0.05);
	PlotStyle(h_barycenter_tot_hyb); h_barycenter_tot_hyb->SetLineColor(kBlue); 	h_barycenter_tot_hyb->Draw("");
	PlotStyle(h_barycenter_tot_fed); h_barycenter_tot_fed->SetLineWidth(0); h_barycenter_tot_fed->SetFillColorAlpha(kBlack, 0.5); h_barycenter_tot_fed->SetLineColorAlpha(kBlack, 0.5); 	h_barycenter_tot_fed->Draw("same");
	
	canv0->SaveAs(("img/"+expTag+"_TotalClusters.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_TotalClusters.pdf /tmp/").c_str());

	delete canv0;

	TLatex latex;

	TCanvas *canvSingle0 = new TCanvas("canvSingle0", "canvSingle0", 700, 600);
	gStyle->SetOptTitle(0);
	gErrorIgnoreLevel = kWarning;
	canvSingle0->GetPad(0)->SetMargin (0.18, 0.20, 0.12, 0.07);
	
	h_size_tot_hyb->Draw("");
	h_size_tot_fed->Draw("same");
	gPad->SetLogy(1);
	leg0 = canvSingle0->GetPad(0)->BuildLegend(.62, .6, .87, .8);
	formatLegend(leg0);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+expTag+"_TotalClusters_size.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_TotalClusters_size.pdf /tmp/").c_str());

    h_size_tot_hyb->GetXaxis()->SetRangeUser(55,120);
    h_size_tot_hyb->Draw("");
	h_size_tot_fed->Draw("same");
	gPad->SetLogy(1);
	leg0 = canvSingle0->GetPad(0)->BuildLegend(.62, .6, .87, .8);
	formatLegend(leg0);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+expTag+"_TotalClusters_size_zoom.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_TotalClusters_size_zoom.pdf /tmp/").c_str());

	h_charge_tot_hyb->Draw("");
	h_charge_tot_fed->Draw("same");
	gPad->SetLogy(0);
	leg0 = canvSingle0->GetPad(0)->BuildLegend(.62, .6, .87, .8);
	formatLegend(leg0);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+expTag+"_TotalClusters_charge.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_TotalClusters_charge.pdf /tmp/").c_str());

	h_barycenter_tot_hyb->Draw("");
	h_barycenter_tot_fed->Draw("same");
	leg0 = canvSingle0->GetPad(0)->BuildLegend(.62, .6, .87, .8);
	formatLegend(leg0);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+expTag+"_TotalClusters_barycenter.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_TotalClusters_barycenter.pdf /tmp/").c_str());
	
	delete canvSingle0;


	/*
	cout << "map of raw clusters: " << endl;
	for(auto& _cs_perEvt: fed_dict) 
	{
		cout << "event: " << _cs_perEvt.first << endl;
		for (auto& _cs_perEvt_perDetId: _cs_perEvt.second) 
		{
			cout << "detId: " << _cs_perEvt_perDetId.first << endl;
			for (auto& _c: _cs_perEvt_perDetId.second) 
			{
				cout << "idx: " << _c.first << endl;
				_c.second.print();
			}
		}
	}
	cout << "map of rawprime clusters: " << endl;
	for(auto& _cs_perEvt: hyb_dict) 
	{
		cout << "event: " << _cs_perEvt.first << endl;
		for (auto& _cs_perEvt_perDetId: _cs_perEvt.second) 
		{
			cout << "detId: " << _cs_perEvt_perDetId.first << endl;
			for (auto& _c: _cs_perEvt_perDetId.second) 
			{
				cout << "idx: " << _c.first << endl;
				_c.second.print();
			}
		}
	}
	*/

	/* *******************************
	 * 2. cluster matching
	 * *******************************/
	for(auto& _hybcls_perEvt: hyb_dict) 
	{
		unsigned int this_event = _hybcls_perEvt.first;
		for (auto& _hybcls_perEvt_perDetId: _hybcls_perEvt.second) 
		{
			int this_detId = _hybcls_perEvt_perDetId.first;
			for (auto& _hybcl: _hybcls_perEvt_perDetId.second) 
			{
				// int this_idx = _hybcl.first;

				cluster hybcl(_hybcl.second);
                float size_tolerance = 0.05;
				float distance(9999.);
				cluster closet_fedcl; closet_fedcl.idx = -999;

				for (auto& _fedcl: fed_dict[this_event][this_detId]) 
				{
					cluster fedcl(_fedcl.second);
                    // cluster matching: exact
					// if (hybcl.size == fedcl.size &&
					// 	std::max( hybcl.firstStrip, fedcl.firstStrip ) <= \
					// 	std::min( hybcl.endStrip,   fedcl.endStrip ) ) 

                    // check size with tolerance
					if (TMath::Abs(hybcl.size-fedcl.size) <= fedcl.size * size_tolerance &&
						std::max( hybcl.firstStrip, fedcl.firstStrip ) <= \
						std::min( hybcl.endStrip,   fedcl.endStrip ) ) 
					{
						if (std::abs(hybcl.barycenter - fedcl.barycenter) < distance) 
						{
							closet_fedcl 	= fedcl;
							distance 	= std::abs(hybcl.barycenter - fedcl.barycenter);
						}
					} // end exact matching scan
				} // end strip cluster loop

				if (closet_fedcl.idx!=-999) 
				{
					if ( matched_fedcl2hybcl.count( closet_fedcl.idx ) == 0 )
					{
						if (hybcl.firstStrip == closet_fedcl.firstStrip) {
							closet_fedcl.matchLevel = 1;
							hybcl.matchLevel = 1;
						} else {
							closet_fedcl.matchLevel = 2;
							hybcl.matchLevel = 2;
						}
						matched_fedcl2hybcl[ closet_fedcl.idx ] = hybcl.idx;
					} 
					else 
					{
						cluster prev_hybcl = hyb_dict[this_event][this_detId] \
												 [	matched_fedcl2hybcl[ closet_fedcl.idx ] ]; // extract previous hybcl that matches to fedcl, get its idx

						if (std::abs( hybcl.barycenter - closet_fedcl.barycenter ) < \
							std::abs( prev_hybcl.barycenter - closet_fedcl.barycenter ) ) {
							unmatched_hybcls.push_back(prev_hybcl);
							matched_fedcl2hybcl[ closet_fedcl.idx ] = hybcl.idx;
						}
					}
				}
				else 
				{
					unmatched_hybcls.push_back(hybcl);
				} 
			}
		}
	}


	for(auto& _fedcls_perEvt: fed_dict) 
	{
		for (auto& _fedcls_perEvt_perDetId: _fedcls_perEvt.second) 
		{
			for (auto& _fedcl: _fedcls_perEvt_perDetId.second) 
			{
				cluster fedcl(_fedcl.second);
				if ( matched_fedcl2hybcl.count(fedcl.idx)==0 ) unmatched_fedcls.push_back(fedcl);
			}
		}
	}

	printf("[Summary] matched_fedcl2hybcl.size(): %ld, unmatched_hybcls.size(): %ld, unmatched_fedcls.size(): %ld\n", 
	                matched_fedcl2hybcl.size(), unmatched_hybcls.size(), unmatched_fedcls.size());


	/* *******************************
	 * 3.1 plotting matched cluster pairs
	 * *******************************/
	TH2F * h_size      = new TH2F( "size", 
	                                    "; FED-like cluster size; hybrid cluster size",  
	                                    135, 0., 135.,
	                                    135, 0., 135. );
	TH2F * h_charge     = new TH2F( "charge", 
	                                    "; FED-like cluster charge; hybrid cluster charge",  
	                                    100, 0., 700.,
	                                    100, 0., 700. );
	TH2F * h_barycenter = new TH2F( "barycenter", 
	                                    "; FED-like cluster barycenter; hybrid cluster barycenter",  
	                                    100, 0., 950.,
	                                    100, 0., 950. );
	TH2F * h_barycenter_vs_charge = new TH2F( "barycenter_vs_charge", 
	                                    "; #Delta barycenter (Hybrid-FED); #Delta charge (Hybrid-FED)",  
	                                    100, -2., 2.,
	                                    100, -700, 300 );

	TH1F * h_size_res      = new TH1F( "size_res", 
	                                    "; size (Hybrid-FED)/FED; yield",
	                                    50, -.1, .1);
	TH1F * h_charge_res     = new TH1F( "chagre_res", 
	                                    "; charge (Hybrid-FED)/FED; yield",
	                                    50, -.1, .1);
	TH1F * h_barycenter_res = new TH1F( "barycenter_res", 
	                                    "; barycenter Hybrid-FED; yield",
	                                    50, -.1, .1);

	ofstream matched_fedcl2hybcl_txt;
	matched_fedcl2hybcl_txt.open(Form("log/%s_matched_fedcl2hybcl.txt", expTag.c_str()));
	matched_fedcl2hybcl_txt << "event detId fed_idx barycenter size charge firstStrip endStrip hyb_idx barycenter size charge firstStrip endStrip\n";
	for (auto& idx_pair: matched_fedcl2hybcl) 
	{
		// printf("[Debug] approxCluster %p, SiStripCluster %p\n", ac_ptr, sc_ptr);
		fedTree->GetEntry(idx_pair.first);
		hybTree->GetEntry( idx_pair.second);


		h_size     ->Fill( fed_size, hyb_size );
		h_charge    ->Fill( fed_charge, hyb_charge );
		h_barycenter->Fill( fed_barycenter, hyb_barycenter ); 
		h_barycenter_vs_charge->Fill( 	hyb_barycenter - fed_barycenter,
						hyb_charge - fed_charge ); 

		h_size_res     ->Fill( ( hyb_size - fed_size )/((float) fed_size) );
		h_charge_res    ->Fill( ( hyb_charge - fed_charge )/((float) fed_charge) );
		h_barycenter_res->Fill( hyb_barycenter - fed_barycenter );

		matched_fedcl2hybcl_txt << fed_event << " " << fed_detId << " " 
						  << idx_pair.first << " " << fed_barycenter << " " << fed_size << " " << fed_charge << " " << fed_firstStrip << " " << fed_endStrip << " "
						  << idx_pair.second << " " << hyb_barycenter << " " << hyb_size << " " << hyb_charge << " " << hyb_firstStrip << " " << hyb_endStrip << "\n";
	}
	matched_fedcl2hybcl_txt.close();


	TCanvas *canv = new TCanvas("canv", "canv", 700*4, 600*2);


	canv->Divide(4,2,0.001,0.001);

	canv->cd(1); canv->GetPad(1)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_size);  	h_size->Draw("COLZ");
	gPad->SetLogz(1);
	canv->cd(2); canv->GetPad(2)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_charge);  	h_charge->Draw("COLZ");
	gPad->SetLogz(0);
	canv->cd(3); canv->GetPad(3)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_barycenter);  	h_barycenter->Draw("COLZ");
	canv->cd(4); canv->GetPad(4)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_barycenter_vs_charge);  	h_barycenter_vs_charge->Draw("COLZ");
	
	canv->cd(5); canv->GetPad(5)->SetLogy(); canv->GetPad(5)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_size_res);  		h_size_res->Draw("");
	canv->cd(6); canv->GetPad(6)->SetLogy(); canv->GetPad(6)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_charge_res);  		h_charge_res->Draw("");
	canv->cd(7); canv->GetPad(7)->SetLogy(); canv->GetPad(7)->SetMargin (0.18, 0.20, 0.12, 0.07);
	PlotStyle(h_barycenter_res);  	h_barycenter_res->Draw("");


	canv->SaveAs(("img/"+expTag+"_MatchedClusters.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters.pdf /tmp/").c_str());

	delete canv;


	TCanvas *canvSingle = new TCanvas("canvSingle", "canvSingle", 700, 600);
	gStyle->SetOptTitle(0);
	gErrorIgnoreLevel = kWarning;
	canvSingle->GetPad(0)->SetMargin (0.18, 0.20, 0.12, 0.07);
	canvSingle->cd();
	h_size->Draw("COLZ");
	gPad->SetLogz(1);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_size_scat.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_size_scat.pdf /tmp/").c_str());

	h_charge->Draw("COLZ");
	gPad->SetLogz(0);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_charge_scat.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_charge_scat.pdf /tmp/").c_str());

	h_barycenter->Draw("COLZ");
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_barycenter_scat.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_barycenter_scat.pdf /tmp/").c_str());

	h_barycenter_vs_charge->Draw("COLZ");
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_del_barycenter_del_charge_scat.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_del_barycenter_del_charge_scat.pdf /tmp/").c_str());

	h_size_res->Draw("");
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	
	latex.SetTextFont(43);
	latex.DrawLatexNDC(0.60,0.80,Form("Mean=%.2f", h_size_res->GetMean()));
	latex.DrawLatexNDC(0.60,0.75,Form("Std Dev=%.2f", h_size_res->GetStdDev()));
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_size_res.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_size_res.pdf /tmp/").c_str());

	h_charge_res->Draw("");
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	latex.SetTextFont(43);
	latex.DrawLatexNDC(0.60,0.80,Form("Mean=%.2f", h_charge_res->GetMean()));
	latex.DrawLatexNDC(0.60,0.75,Form("Std Dev=%.2f", h_charge_res->GetStdDev()));
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_charge_res.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_charge_res.pdf /tmp/").c_str());

	h_barycenter_res->Draw("");
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	latex.SetTextFont(43);
	latex.DrawLatexNDC(0.60,0.80,Form("Mean=%.2f", h_barycenter_res->GetMean()));
	latex.DrawLatexNDC(0.60,0.75,Form("Std Dev=%.2f", h_barycenter_res->GetStdDev()));
	canvSingle->SaveAs(("img/"+expTag+"_MatchedClusters_barycenter_res.pdf").c_str());
	system(("dropbox_uploader.sh upload img/"+expTag+"_MatchedClusters_barycenter_res.pdf /tmp/").c_str());

	ofstream unmatched_fedcls_txt;
	unmatched_fedcls_txt.open(Form("log/%s_unmatched_fedcls.txt",expTag.c_str()));
	unmatched_fedcls_txt << "event detId fed_idx barycenter size charge firstStrip endStrip\n";
	for(auto& sc: unmatched_fedcls)
	{
		unmatched_fedcls_txt << sc.event << " " << sc.detId << " " 
						  << sc.idx << " " << sc.barycenter << " " << sc.size << " " << sc.charge << " "
						  << sc.firstStrip << " " << sc.endStrip << "\n";
	}
	unmatched_fedcls_txt.close();


	ofstream unmatched_hybcls_txt;
	unmatched_hybcls_txt.open(Form("log/%s_unmatched_hybcls.txt",expTag.c_str()));
	unmatched_hybcls_txt << "event detId hyb_idx barycenter size charge firstStrip endStrip\n";
	for(auto& ac: unmatched_hybcls)
	{
		unmatched_hybcls_txt << ac.event << " " << ac.detId << " " 
						  << ac.idx << " " << ac.barycenter << " " << ac.size << " " << ac.charge << " "
						  << ac.firstStrip << " " << ac.endStrip << "\n";
	}
	unmatched_hybcls_txt.close();

	// /* *******************************
	//  * 3.2 Plotting unmatched FED-like cluster
	//  * *******************************/
	// for(auto& sc: unmatched_fedcls)
	// {
	// 	fedTree->GetEntry(sc.idx);
	// 	if (!faster) sc.print();

	// 	// find ac
	// 	if( hyb_dict.find( sc.event ) == hyb_dict.end() ) continue;
	// 	if( hyb_dict[ sc.event ].find( sc.detId ) == hyb_dict[ sc.event ].end() ) {
	// 		printf("[Warning:1] no matched ac detId %d in event %d for sc\n", sc.detId, sc.event);
	// 		cout << "sc: " << endl;
	// 		sc.print();
	// 		cout << "offline dead strip (sc) " << endl;
	// 		for (auto& fed_ds: fed_d_dict[ sc.event ][ sc.detId ]) fed_ds.second.print();
	// 		cout << "online dead strip (sc) " << endl;
	// 		for (auto& hyb_ds: hyb_d_dict[ sc.event ][ sc.detId ]) hyb_ds.second.print();
	// 		continue;
	// 	}

    // // plot FED clusters
	// for(auto& _fedcls_perEvt: fed_dict) 
	// {
	// 	for (auto& _fedcls_perEvt_perDetId: _fedcls_perEvt.second) 
	// 	{   
	// 		for (auto& _fedcl: _fedcls_perEvt_perDetId.second) 
	// 		{
	// 			cluster fedcl(_fedcl.second);
    //             fedTree->GetEntry(fedcl.idx);
    //             if (fedcl.event!=plotEvent or fedcl.detId!=plotDetId) continue;
                
    //             TCanvas *canv2 = new TCanvas("canv2", "canv2", 600, 600);
    //             gStyle->SetOptStat(0);

    //             // TH1F * h_fed_RawToDigi       = (TH1F*) fed_RawToDigi->Get(Form("Id_%dl_run_%d_ev_%d", plotDetId, fedcl.run, plotEvent));
    //             // h_fed_RawToDigi->SetTitle("Input digis");
    //             // h_fed_RawToDigi->SetLineWidth(2);
    //             // h_fed_RawToDigi->SetLineStyle(kSolid);
    //             // h_fed_RawToDigi->SetFillColorAlpha(kGreen+1, 0.);
    //             // h_fed_RawToDigi->SetLineColorAlpha(kGreen+1, 0.7);
    //             // h_fed_RawToDigi->GetYaxis()->SetRangeUser(0, h_fed_RawToDigi->GetMaximum()*1.8);
    //             // h_fed_RawToDigi->DrawClone("hist");
                
    //             // TH1F * h_fed_ZeroSuppression = (TH1F*) fed_ZeroSuppression->Get(Form("Id_%dl_run_%d_ev_%d", plotDetId, fedcl.run, plotEvent));
    //             // h_fed_ZeroSuppression->SetTitle("Suppressed digis");
    //             // h_fed_ZeroSuppression->SetLineWidth(2);
    //             // h_fed_ZeroSuppression->SetLineStyle(kSolid);
    //             // h_fed_ZeroSuppression->SetFillColorAlpha(kRed, 0.);
    //             // h_fed_ZeroSuppression->SetLineColorAlpha(kRed, 0.7);
    //             // h_fed_ZeroSuppression->GetYaxis()->SetRangeUser(0, h_fed_ZeroSuppression->GetMaximum()*1.8);
    //             // h_fed_ZeroSuppression->DrawClone("hist same");

    //             TH1F * h_fedcl = new TH1F( Form("fedcl%d", fedcl.idx), Form("RAW' (%d-%d); strip; ADC",fedcl.firstStrip,fedcl.endStrip), 800,0,800 );

    //             for(uint16_t i=0; i < fed_size; ++i) h_fedcl->Fill(fed_channel[i], fed_adc[i]);
    //             // PlotStyle(h_fedcl);  	
    //             h_fedcl->SetLineWidth(2);
    //             h_fedcl->SetFillColorAlpha(kBlue, 0.);
    //             h_fedcl->SetLineColorAlpha(kBlue, 0.7);
    //             h_fedcl->GetYaxis()->SetRangeUser(0, h_fedcl->GetMaximum()*3);
    //             h_fedcl->DrawClone("hist same");

    //             TH1F * h_ref_fedcl = new TH1F( Form("fedcl_ref%d", fedcl.idx), Form("RAW (%d-%d); strip; ADC",fed_ref_firstStrip,fed_ref_endStrip), 800,0,800 );

    //             for(uint16_t i=0; i < fed_ref_size; ++i) h_ref_fedcl->Fill(fed_ref_channel[i], fed_ref_adc[i]);
    //             // PlotStyle(h_ref_fedcl);  	
    //             h_ref_fedcl->SetLineWidth(0);
    //             h_ref_fedcl->SetFillColorAlpha(kBlack, 0.7);
    //             h_ref_fedcl->SetLineColorAlpha(kBlack, 0.7);
    //             h_ref_fedcl->GetYaxis()->SetRangeUser(0, h_ref_fedcl->GetMaximum()*3);
    //             h_ref_fedcl->DrawClone("hist same");
                
    //             TLegend* leg2 = canv2->BuildLegend(.4, .6, .85, .8);

    //             TLine l(128, 0, 128, h_fed_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*2, 0, 128*2, h_fed_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*3, 0, 128*3, h_fed_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*4, 0, 128*4, h_fed_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*5, 0, 128*5, h_fed_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");

    //             canv2->SaveAs(Form("img/fedcls_evt%d_detId%d_cluster%d.pdf", fedcl.event, fedcl.detId, fedcl.idx));
    //             system(Form("dropbox_uploader.sh upload img/fedcls_evt%d_detId%d_cluster%d.pdf /tmp/", fedcl.event, fedcl.detId, fedcl.idx));
    //             delete h_fed_RawToDigi; delete h_fed_ZeroSuppression;
	// 		}
	// 	}
	// }

    // // plot hybrid clusters
	// for(auto& _hybcls_perEvt: hyb_dict) 
	// {
	// 	for (auto& _hybcls_perEvt_perDetId: _hybcls_perEvt.second) 
	// 	{
	// 		for (auto& _hybcl: _hybcls_perEvt_perDetId.second) 
	// 		{
	// 			cluster hybcl(_hybcl.second);
    //             hybTree->GetEntry(hybcl.idx);
    //             if (hybcl.event!=plotEvent or hybcl.detId!=plotDetId) continue;
                
    //             TCanvas *canv2 = new TCanvas("canv2", "canv2", 600, 600);
    //             gStyle->SetOptStat(0);

    //             // TH1F * h_hyb_RawToDigi       = (TH1F*) hyb_RawToDigi->Get(Form("Id_%dl_run_%d_ev_%d", plotDetId, hybcl.run, plotEvent));
    //             // h_hyb_RawToDigi->SetTitle("Input digis");
    //             // h_hyb_RawToDigi->SetLineWidth(2);
    //             // h_hyb_RawToDigi->SetLineStyle(kSolid);
    //             // h_hyb_RawToDigi->SetFillColorAlpha(kGreen+1, 0.);
    //             // h_hyb_RawToDigi->SetLineColorAlpha(kGreen+1, 0.7);
    //             // h_hyb_RawToDigi->GetYaxis()->SetRangeUser(0, h_hyb_RawToDigi->GetMaximum()*1.8);
    //             // h_hyb_RawToDigi->DrawClone("hist");
                
    //             // TH1F * h_hyb_ZeroSuppression = (TH1F*) hyb_ZeroSuppression->Get(Form("Id_%dl_run_%d_ev_%d", plotDetId, hybcl.run, plotEvent));
    //             // h_hyb_ZeroSuppression->SetTitle("Suppressed digis");
    //             // h_hyb_ZeroSuppression->SetLineWidth(2);
    //             // h_hyb_ZeroSuppression->SetLineStyle(kSolid);
    //             // h_hyb_ZeroSuppression->SetFillColorAlpha(kRed, 0.);
    //             // h_hyb_ZeroSuppression->SetLineColorAlpha(kRed, 0.7);
    //             // h_hyb_ZeroSuppression->GetYaxis()->SetRangeUser(0, h_hyb_ZeroSuppression->GetMaximum()*1.8);
    //             // h_hyb_ZeroSuppression->DrawClone("hist same");

    //             TH1F * h_hybcl = new TH1F( Form("hybcl%d", hybcl.idx), Form("RAW' (%d-%d); strip; ADC",hybcl.firstStrip,hybcl.endStrip), 800,0,800 );

    //             for(uint16_t i=0; i < hyb_size; ++i) h_hybcl->Fill(hyb_channel[i], hyb_adc[i]);
    //             // PlotStyle(h_hybcl);  	
    //             h_hybcl->SetLineWidth(2);
    //             h_hybcl->SetFillColorAlpha(kBlue, 0.);
    //             h_hybcl->SetLineColorAlpha(kBlue, 0.7);
    //             h_hybcl->GetYaxis()->SetRangeUser(0, h_hybcl->GetMaximum()*3);
    //             h_hybcl->DrawClone("hist same");

    //             TH1F * h_ref_hybcl = new TH1F( Form("hybcl_ref%d", hybcl.idx), Form("RAW (%d-%d); strip; ADC",hyb_ref_firstStrip,hyb_ref_endStrip), 800,0,800 );

    //             for(uint16_t i=0; i < hyb_ref_size; ++i) h_ref_hybcl->Fill(hyb_ref_channel[i], hyb_ref_adc[i]);
    //             // PlotStyle(h_ref_hybcl);  	
    //             h_ref_hybcl->SetLineWidth(0);
    //             h_ref_hybcl->SetFillColorAlpha(kBlack, 0.7);
    //             h_ref_hybcl->SetLineColorAlpha(kBlack, 0.7);
    //             h_ref_hybcl->GetYaxis()->SetRangeUser(0, h_ref_hybcl->GetMaximum()*3);
    //             h_ref_hybcl->DrawClone("hist same");
                
    //             TLegend* leg2 = canv2->BuildLegend(.4, .6, .85, .8);

    //             TLine l(128, 0, 128, h_hyb_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*2, 0, 128*2, h_hyb_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*3, 0, 128*3, h_hyb_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*4, 0, 128*4, h_hyb_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");
    //             l = TLine(128*5, 0, 128*5, h_hyb_RawToDigi->GetMaximum()); l.SetLineColor(kGray); l.SetLineStyle(kDashed); l.DrawClone("same");

    //             canv2->SaveAs(Form("img/hybcls_evt%d_detId%d_cluster%d.pdf", hybcl.event, hybcl.detId, hybcl.idx));
    //             system(Form("dropbox_uploader.sh upload img/hybcls_evt%d_detId%d_cluster%d.pdf /tmp/", hybcl.event, hybcl.detId, hybcl.idx));
    //             delete h_hyb_RawToDigi; delete h_hyb_ZeroSuppression;
	// 		}
	// 	}
	// }
	// 	/* *******************************
	// 	 * 3.2.1 plot ac on the same detId
	// 	 * *******************************/
	// 	map<int, cluster> ac_map = hyb_dict[sc.event][sc.detId];
	// 	if (!faster) printf("found %ld ac in same event and same detId\n", ac_map.size());

	// 	bool foundOverlap(false);
	// 	// bool foundOverlap_ref(false);
	// 	for (auto& ac: ac_map) 
	// 	{

	// 		hybTree->GetEntry(ac.first);
	// 		if (!faster) ac.second.print();

	// 		if (!foundOverlap) {
	// 			foundOverlap =  std::max( ac.second.firstStrip, sc.firstStrip ) <= \
	// 			                std::min( ac.second.endStrip,   sc.endStrip );
	// 		}

	// 		// if (!foundOverlap_ref) {
	// 		// 	foundOverlap_ref =  std::max( hyb_ref_firstStrip, sc.firstStrip ) <= \
	// 		// 	                std::min( hyb_ref_endStrip,   sc.endStrip );
	// 		// }

	// 		TH1F * h_ac = new TH1F(Form("ac_%d_%d", sc.idx, ac.first), Form("RAW' (%d-%d); strip; ADC",hyb_firstStrip,hyb_endStrip), 800,0,800 );
	// 		for(uint16_t i=0; i < hyb_size; ++i) h_ac->Fill(hyb_channel[i], hyb_adc[i]);
	// 		// PlotStyle(h_ac);
	// 		h_ac->SetLineColor(kBlue);

	// 		// TH1F * h_ac_ref = new TH1F(Form("ac_ref_%d_%d", sc.idx, ac.first), Form("RAW' ref (%d); strip; ADC",ac.first), 800,0,800 );
	// 		// for(uint16_t i=0; i < hyb_ref_size; ++i) h_ac_ref->Fill(hyb_ref_channel[i], hyb_ref_adc[i]);
	// 		// // PlotStyle(h_ac_ref);
	// 		// h_ac_ref->SetLineColor(kRed);

	// 		h_ac->DrawClone("hist same");
	// 		// h_ac_ref->DrawClone("hist same");
			
	// 		delete h_ac; 
	// 		// delete h_ac_ref; 
	// 	}
		
	// 	string prefix("");
	// 	if (!foundOverlap)
	// 	{
	// 		printf("[Warning:2] no matched ac in event %d detId %d for sc\n", sc.event, sc.detId);
	// 		prefix = "Warning2_";
	// 		cout << "sc: " << endl;
	// 		sc.print();
	// 		cout << "ac: " << endl;
	// 		for (auto& ac: ac_map) {
	// 			cout << "approx: "; ac.second.print();
	// 			// hybTree->GetEntry(ac.first);
	// 			// cluster ac_ref = cluster( ac.first, hyb_event, hyb_run, hyb_lumi,
	// 			// 						  hyb_detId, hyb_ref_firstStrip, hyb_ref_endStrip, hyb_ref_barycenter,
	// 			// 						  hyb_ref_size, hyb_ref_charge );
	// 			// cout << "ref    : "; ac_ref.print();
	// 		}
	// 	}

	// 	// if (!foundOverlap_ref)
	// 	// {
	// 	// 	printf("[Warning:3] no matched ac ref in event %d detId %d for sc\n", sc.event, sc.detId);
	// 	// 	prefix = "Warning3_";
	// 	// 	cout << "sc: " << endl;
	// 	// 	sc.print();
	// 	// 	cout << "ac: " << endl;
	// 	// 	for (auto& ac: ac_map) {
	// 	// 		cout << "approx: "; ac.second.print();
	// 	// 		hybTree->GetEntry(ac.first);
	// 	// 		cluster ac_ref = cluster( ac.first, hyb_event, hyb_run, hyb_lumi,
	// 	// 								  hyb_detId, hyb_ref_firstStrip, hyb_ref_endStrip, hyb_ref_barycenter,
	// 	// 								  hyb_ref_size, hyb_ref_charge );
	// 	// 		cout << "ref    : "; ac_ref.print();
	// 	// 	}
	// 	// }

	// 	if (!faster || prefix=="Warning2_") printf("===========================================\n");

	// }

	return 0;
}

