#include"TCanvas.h"
#include "TH1.h"
#include "TF1.h"
#include"TTree.h"
#include "TFile.h"
#include <iostream>
#include <fstream>
//excute in build directory
using namespace std;
const double pi = 3.1415926;
int Draw_SEY_ENERGY(string file_name = "platform_data.root")
{
	TTree * SEY_tr= 0;
	auto h1 = new TH1D("h1","Energy SEY",100,0,10000);
	auto h2 = new TH1D("h2","Energy SEY",100,0,10000);
	const char * name = file_name.c_str();
	TFile f(name);
	SEY_tr= (TTree * )f.Get("SEY");
	double primary_energy;
	int num;
	SEY_tr->SetBranchAddress("PrimaryEnergy",&primary_energy);
	SEY_tr->SetBranchAddress("Yield",&num);
	int entries = int(SEY_tr->GetEntries());
	for(int i=0;i<entries;++i)
	{
		SEY_tr->GetEntry(i);
		h1->Fill(primary_energy*1e6,double(num));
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
	h2->SetLineColor(kRed);
	double scale2 = 100.0/h2->GetEntries();
	h2->Scale(scale2);

	double scale1;
	scale1 = 100.0/h1->GetEntries();

	h1->Scale(scale1);
	h1->Draw("histsame");
	h2->Draw("histsame");
	return 0;
}
int Draw_SEY_ANGLE(string file_name = "platform_data.root")
{
	TTree * SEY_tr= 0;
	auto h3 = new TH1D("h3","Angle SEY",100,0,3.14/2.0);
	const char * name = file_name.c_str();
	TFile f(name);
	SEY_tr= (TTree * )f.Get("SEY");
	double primary_theta;
	int num;
	SEY_tr->SetBranchAddress("theta",&primary_theta);
	SEY_tr->SetBranchAddress("Yield",&num);
	int entries = int(SEY_tr->GetEntries());
	cout << "entries: " << entries << endl;
	for(int i=0;i<entries;++i)
	{
		SEY_tr->GetEntry(i);
		h3->Fill(primary_theta,double(num));
	}
	f.Close();
	auto c_SEY_ANG= new TCanvas();
	double scale3 = 100.0/h3->GetEntries();
	cout << "h3->Integral: " << h3->Integral() << endl;
	h3->Scale(scale3);
	//fit
	TF1 * fun = new TF1("fun","[0]*exp(-[1]*(cos(x)-1))",0,pi/2.0);
	fun->SetParameters(0.1,0.1);
	h3->Fit(fun,"","hist");
	fun->Draw("same");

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
int Draw_Spectrometer_angle(string file_name = "platform_data.root")
{
	auto h4 = new TH1D("h4","Spectrometer Angle",100,0,3.1415/2.0);
	TTree * tr = 0;
	const char * c = file_name.c_str();
	TFile f(c);
	tr = (TTree *)f.Get("platform");
	double x,y,z;
	tr->SetBranchAddress("X_Pos",&x);
	tr->SetBranchAddress("Y_Pos",&y);
	tr->SetBranchAddress("Z_Pos",&z);
	int N = tr->GetEntries();
	for(int i=0;i<N;++i)
	{
		tr->GetEntry(i);
		double alpha = atan(z/sqrt(x*x+y*y));
		h4->Fill(pi/2-alpha);
	}
	double scale4 = 1.0/h4->Integral();
	h4->Scale(scale4);

	//Fit
	TF1 * fun = new TF1("fun","[0]*exp(-[1]/cos(x))",0,pi/2);	
	fun->SetParameters(0.1,0.1);
	h4->Fit(fun,"","hist");
	//double * par = new double[2];
	fun->Draw("same");
	


	return 0;
}
