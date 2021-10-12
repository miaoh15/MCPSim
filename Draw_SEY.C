//#include"TCanvas.h"
//#include "TH1.h"
//#include"TTree.h"
//#include "TFile.h"
//#include <iostream>
//using namespace std;
//void Draw_SEY()
{
	TTree * tr = 0;
	TFile f("platform_data.root");
	tr = (TTree * )f.Get("SEY");
	double energy;
	int num;
	tr->SetBranchAddress("PrimaryEnergy",&energy);
	tr->SetBranchAddress("Yield",&num);
	auto h1 = new TH1D("h1","h1",100,0,10000);
	int entries = int(tr->GetEntries());
	for(int i=0;i<entries;++i)
	{
		tr->GetEntry(i);
		h1->Fill(energy*1e6,double(num));
	}
	auto c = new TCanvas();
	h1->Draw("HIST");
}
