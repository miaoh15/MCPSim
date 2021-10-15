#include<iostream>
#include "TCanvas.h"
#include "TGraph.h"


using namespace std;
int graph_all_figure()
{
	auto c1 = new TCanvas("c1","c1",800,600);
	c1->Divide(2,2);
	const char * name1 = "Elastic.txt";
	const char * name2 = "Rediff.txt";
	const char * name3 = "True.txt";
	const char * name4 = "Total.txt";
	auto g1 = new TGraph(name1,"%lg %lg");
	g1->SetTitle("Elastic;eV;SEY");
	auto g2 = new TGraph(name2,"%lg %lg");
	g2->SetTitle("Rediff;eV;SEY");
	auto g3 = new TGraph(name3,"%lg %lg");
	g3->SetTitle("True;eV;SEY");
	auto g4 = new TGraph(name4,"%lg %lg");
	g4->SetTitle("Total;eV;SEY");
	c1->cd(1);
	g1->Draw();
	c1->cd(2);
	g2->Draw();
	c1->cd(3);
	g3->Draw();
	c1->cd(4);
	g4->Draw();
	return 0;
}

int graph_one_figure(string filename="Total.txt")
{
	const char * name = filename.c_str();
	auto gr = new TGraph(name,"%lg %lg");
	gr->Draw("AP");
	return 0;
}
