#include"TCanvas.h"
#include "TH1.h"
#include"TTree.h"
#include "TFile.h"
#include <iostream>
#include <fstream>
//excute in build directory
using namespace std;

int Draw_SEY(string file_name = "platform_data.root")
{
	TTree * SEY_tr= 0;
	auto h1 = new TH1D("h1","h1",100,0,10000);
	auto h2 = new TH1D("h2","h2",100,0,10000);
	const char * name = file_name.c_str();
	TFile f(name);
	SEY_tr= (TTree * )f.Get("SEY");
	double energy;
	int num;
	SEY_tr->SetBranchAddress("PrimaryEnergy",&energy);
	SEY_tr->SetBranchAddress("Yield",&num);
	int entries = int(SEY_tr->GetEntries());
	for(int i=0;i<entries;++i)
	{
		SEY_tr->GetEntry(i);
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
	infile.close();
	auto c_SEY= new TCanvas();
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
int Draw_Spectrometer(string file_name = "platform_data.root")
{
	TTree *	Spe_tr = 0;
	auto h1 = new TH1D("h1","h1",100,0,100);
	auto h2 = new TH1D("h2","h2",100,0,100);
	const char * c = file_name.c_str();
	TFile f(c);
	Spe_tr = (TTree *)f.Get("platform");
	double spe_energy, pos_x, pos_y, pos_z;
	Spe_tr->SetBranchAddress("KineticEnergy",&spe_energy);
	Spe_tr->SetBranchAddress("X_Pos",&pos_x);
	Spe_tr->SetBranchAddress("Y_Pos",&pos_y);
	Spe_tr->SetBranchAddress("Z_Pos",&pos_z);
	int nentries = int(Spe_tr->GetEntries());
	for (int i =0;i<nentries;++i)
	{
		Spe_tr->GetEntry(i);
		h1->Fill(spe_energy*1e6);
	}
	f.Close();
	double h1_normal = 1.0/h1->Integral();
	h1->Scale(h1_normal);
	h1->Draw("hist");
	ifstream infile;
	infile.open("../data/PDF/Total.txt",ios::in);
	double a,b;
	for(;infile.good();)
	{
		infile >> a;
		infile >> b;
		h2->Fill(a,b);
	}
	double h2_normal = 1.0/h2->Integral();
	h2->Scale(h2_normal);
	h2->SetLineColor(kRed);
	h2->Draw("samehist");
		return 0;
}
