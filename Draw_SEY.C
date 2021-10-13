#include"TCanvas.h"
#include "TH1.h"
#include"TTree.h"
#include "TFile.h"
#include <iostream>
#include <fstream>
using namespace std;

int Draw_SEY()
{
	TTree * tr = 0;
	auto h1 = new TH1D("h1","h1",100,0,10000);
	auto h2 = new TH1D("h2","h2",100,0,10000);
	TFile f("platform_data.root");
	tr = (TTree * )f.Get("SEY");
	double energy;
	int num;
	tr->SetBranchAddress("PrimaryEnergy",&energy);
	tr->SetBranchAddress("Yield",&num);
	int entries = int(tr->GetEntries());
	for(int i=0;i<entries;++i)
	{
		tr->GetEntry(i);
		h1->Fill(energy*1e6,double(num));
	}
	ifstream infile;
	infile.open("../data/SEY/Total.txt",ios::in);
	double a ,b;
	for(;infile.good();)
	{
		infile >> a;
		infile >> b;
		h2->Fill(a,b);
	}
	auto c1 = new TCanvas();
	double scale2 = 1/h2->Integral();
	h2->Scale(scale2);
	h2->SetLineColor(kRed);
	h2->Draw("hist");

	double scale1;
	scale1 = 1.0/h1->Integral();
	h1->Scale(scale1);
	h1->Draw("histsame");
	return 0;
}
