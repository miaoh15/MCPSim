#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "TGraph.h"
#include "TCanvas.h"
#include "TVectorD.h"

using namespace std;
int draw_SEY()
{
    vector<double> xx, yy;
    double tmpx, tmpy;
    ifstream infile;
    infile.open("../SEY/Elastic.txt", ios_base::in);
    for(;infile.good();)
    {
        infile >> tmpx;
        infile >> tmpy;
        xx.push_back(tmpx);
        yy.push_back(tmpy);
    }
    int n;
    n = xx.size();
    double * x1 = new double [n];
    double * y1 = new double [n];
    for(int i = 0; i< n ;i++)
    {
        x1[i] = xx.at(i);
        y1[i] = yy.at(i);
    }
    auto g1 = new TGraph(n, x1, y1);
    xx.clear();yy.clear();
    infile.close();
    infile.open("../SEY/Rediff.txt", ios_base::in);
    for(;infile.good();)
    {
        infile >> tmpx;
        infile >> tmpy;
        xx.push_back(tmpx);
        yy.push_back(tmpy);
    }
    double * x2 = new double [xx.size()];
    double * y2 = new double [xx.size()];
    for(int i = 0; i< n ;i++)
    {
        x2[i] = xx.at(i);
        y2[i] = yy.at(i);
    }
    auto g2 = new TGraph(int(xx.size()), x2, y2);
    xx.clear(); yy.clear();
    infile.close();
    infile.open("../SEY/True.txt", ios_base::in);
    for(;infile.good();)
    {
        infile >> tmpx;
        infile >> tmpy;
        xx.push_back(tmpx);
        yy.push_back(tmpy);
    }
    double * x3 = new double [xx.size()];
    double * y3 = new double [xx.size()];
    for(int i = 0; i< xx.size() ;i++)
    {
        x3[i] = xx.at(i);
        y3[i] = yy.at(i);
    }
    auto g3 = new TGraph(int(xx.size()), x3, y3);
    xx.clear(); yy.clear();
    infile.close();
    infile.open("../SEY/Total.txt", ios_base::in);
    for(;infile.good();)
    {
        infile >> tmpx;
        infile >> tmpy;
        xx.push_back(tmpx);
        yy.push_back(tmpy);
    }
    double * x4 = new double [xx.size()];
    double * y4 = new double [xx.size()];
    for(int i = 0; i< xx.size() ;i++)
    {
        x4[i] = xx.at(i);
        y4[i] = yy.at(i);
    }
    auto g4 = new TGraph(int(xx.size()), x4, y4);
    auto cc = new TCanvas("cc", "cc", 800, 600);
    cc->Divide(2, 2);
    cc->cd(1);g1->Draw();
    cc->cd(2);g2->Draw();
    cc->cd(3);g3->Draw();
    cc->cd(4);g4->Draw();
    // g1->Draw();
    


    return 0;
}