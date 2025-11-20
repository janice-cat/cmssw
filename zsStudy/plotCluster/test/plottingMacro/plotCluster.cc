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

int main(int argc, char const *argv[])
{
	/* *******************************
	 * 0.2 Loading clusters & dead strips
	 * *******************************/
	TFile* f1   		    = TFile::Open(argv[1], "read");
	TDirectoryFile* _1  	= (TDirectoryFile*) f1->Get(argv[2]);
	TTree* clsTree= (TTree*) _1->Get("onlineClusterTree");
    string plotPrefix(argv[3]);

    const static int nMax = 80000;
	////// for rawprime
	unsigned int cls_event;
	int cls_run;
	int cls_lumi;

	// for approxCluster
	uint32_t    cls_detId;
	uint16_t    cls_firstStrip;
	uint16_t    cls_endStrip;
	float       cls_barycenter;
	uint16_t    cls_size;
	int         cls_charge;

	float       cls_hitX[nMax];
	float       cls_hitY[nMax];
	uint16_t    cls_channel[nMax];
	uint16_t    cls_adc[nMax];

	// for reference of approxCluster
	uint16_t    cls_ref_firstStrip;
	uint16_t    cls_ref_endStrip;
	float       cls_ref_barycenter;
	uint16_t    cls_ref_size;
	int         cls_ref_charge;

	float       cls_ref_hitX[nMax];
	float       cls_ref_hitY[nMax];
	uint16_t    cls_ref_channel[nMax];
	uint16_t    cls_ref_adc[nMax];

	clsTree->SetBranchAddress("event", &cls_event);
	clsTree->SetBranchAddress("run",   &cls_run);
	clsTree->SetBranchAddress("lumi",  &cls_lumi);

	clsTree->SetBranchAddress("detId", &cls_detId);
	clsTree->SetBranchAddress("firstStrip", &cls_firstStrip);
	clsTree->SetBranchAddress("endStrip", &cls_endStrip);
	clsTree->SetBranchAddress("barycenter", &cls_barycenter);
	clsTree->SetBranchAddress("size", &cls_size);
	clsTree->SetBranchAddress("charge", &cls_charge);

	clsTree->SetBranchAddress("x", cls_hitX);
	clsTree->SetBranchAddress("y", cls_hitY);
	clsTree->SetBranchAddress("channel", cls_channel);
	clsTree->SetBranchAddress("adc", cls_adc);

	clsTree->SetBranchAddress("ref_firstStrip", &cls_ref_firstStrip);
	clsTree->SetBranchAddress("ref_endStrip", &cls_ref_endStrip);
	clsTree->SetBranchAddress("ref_barycenter", &cls_ref_barycenter);
	clsTree->SetBranchAddress("ref_size", &cls_ref_size);
	clsTree->SetBranchAddress("ref_charge", &cls_ref_charge);

	clsTree->SetBranchAddress("ref_x", cls_ref_hitX);
	clsTree->SetBranchAddress("ref_y", cls_ref_hitY);
	clsTree->SetBranchAddress("ref_channel", cls_ref_channel);
	clsTree->SetBranchAddress("ref_adc", cls_ref_adc);

	TCanvas *canv0 = new TCanvas("canv0", "canv0", 600*3, 600*1);
	gStyle->SetOptTitle(0);
	gStyle->SetOptStat(0);
	gErrorIgnoreLevel = kWarning;
	canv0->Divide(3,1,0.001,0.001);

	TH1F * h_size_tot      = new TH1F( "h_size_tot", 
	                                    "; size; yield",  
	                                    135, 0., 135. );
	TH1F * h_charge_tot     = new TH1F( "h_charge_tot", 
	                                    "; charge; yield",  
	                                    100, 0., 700. );
	TH1F * h_barycenter_tot = new TH1F( "h_barycenter_tot", 
	                                    "; barycenter; yield",  
	                                    100, 0., 950. );

	const Int_t cls_nEntries = clsTree->GetEntries();
	for (int cls_idx = 0; cls_idx < cls_nEntries; ++cls_idx)
	{
		if(cls_idx%1000000 == 0) std::cout << "Scanning hybrid clusters: " << cls_idx << "/" << cls_nEntries << std::endl;
		clsTree->GetEntry(cls_idx);
		h_size_tot->Fill( cls_size );
		h_charge_tot->Fill( cls_charge );
		h_barycenter_tot->Fill( cls_barycenter );
	}

	/* *******************************
	 * 1.0 Plotting total cluster distributions (matched events)
	 * *******************************/
	canv0->cd(1);	
	canv0->GetPad(1)->SetMargin (0.18, 0.05, 0.15, 0.05);
	PlotStyle(h_size_tot); h_size_tot->SetLineColor(kBlue); 	h_size_tot->Draw("");
	gPad->SetLogy(1);
	canv0->cd(2);	
	canv0->GetPad(2)->SetMargin (0.18, 0.05, 0.15, 0.05);
	gPad->SetLogy(0);
	PlotStyle(h_charge_tot); h_charge_tot->SetLineColor(kBlue); 	h_charge_tot->Draw("");
	canv0->cd(3);	
	canv0->GetPad(3)->SetMargin (0.18, 0.05, 0.15, 0.05);
	PlotStyle(h_barycenter_tot); h_barycenter_tot->SetLineColor(kBlue); 	h_barycenter_tot->Draw("");
	
	canv0->SaveAs(("img/"+plotPrefix+"_TotalClusters.pdf").c_str());
	// system(("dropbox_uploader.sh upload img/"+plotPrefix+"_TotalClusters.pdf /tmp/").c_str());

	delete canv0;

	TLatex latex;

	TCanvas *canvSingle0 = new TCanvas("canvSingle0", "canvSingle0", 700, 600);
	gStyle->SetOptTitle(0);
	gErrorIgnoreLevel = kWarning;
	canvSingle0->GetPad(0)->SetMargin (0.18, 0.20, 0.12, 0.07);
	
	h_size_tot->Draw("");
	gPad->SetLogy(1);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+plotPrefix+"_TotalClusters_size.pdf").c_str());
	// system(("dropbox_uploader.sh upload img/"+plotPrefix+"_TotalClusters_size.pdf /tmp/").c_str());

    h_size_tot->GetXaxis()->SetRangeUser(55,120);
    h_size_tot->Draw("");
	gPad->SetLogy(1);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+plotPrefix+"_TotalClusters_size_zoom.pdf").c_str());
	// system(("dropbox_uploader.sh upload img/"+plotPrefix+"_TotalClusters_size_zoom.pdf /tmp/").c_str());

	h_charge_tot->Draw("");
	gPad->SetLogy(0);
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+plotPrefix+"_TotalClusters_charge.pdf").c_str());
	// system(("dropbox_uploader.sh upload img/"+plotPrefix+"_TotalClusters_charge.pdf /tmp/").c_str());

	h_barycenter_tot->Draw("");
	latex.SetTextFont(63);
	latex.SetTextSize(31);
	latex.DrawLatexNDC(0.51,0.94,"CMS");
	latex.SetTextFont(53);
	latex.SetTextSize(22);
	latex.DrawLatexNDC(0.61,0.94,"(preliminary)");
	canvSingle0->SaveAs(("img/"+plotPrefix+"_TotalClusters_barycenter.pdf").c_str());
	// system(("dropbox_uploader.sh upload img/"+plotPrefix+"_TotalClusters_barycenter.pdf /tmp/").c_str());
	
	delete canvSingle0;

	return 0;
}

