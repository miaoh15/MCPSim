#include "TH1.h"
#include "TTree.h"
#include "TFile.h"
#include "TString.h"
#include "TSystem.h"
#include "TChain.h"
#include "TMath.h"
#include "Math/LorentzVector.h"
#include "Math/PxPyPzE4D.h"
#include <iostream>
#include <vector>


using namespace std;

struct event{
    Float_t positionX;
    Float_t positionY;
    Float_t positionZ;
    Float_t positionT;
    Float_t momentumX;
    Float_t momentumY;
    Float_t momentumZ;
    Short_t eventid;
};

int Gen_MyTree()
{
    vector<TString> filename;
    for (int i=0; i < 100; ++i)
    {
        TString num;
        if (i < 10)
        {
            num = "0000" +to_string(i);
        }
        else if(i < 100)
        {
            num = "000" + to_string(i);
        }
        filename.push_back("data_40_1_" + num + ".root");
    }
    filename.push_back("500Vdata_40_1_00000.root");
    filename.push_back("500Vdata_40_1_00001.root");

    // read data
    int read_eventid;
    vector<ROOT::Math::LorentzVector<ROOT::Math::PxPyPzE4D<Double_t>>> * detPos = 
        new vector<ROOT::Math::LorentzVector<ROOT::Math::PxPyPzE4D<Double_t>>>();
    vector<ROOT::Math::LorentzVector<ROOT::Math::PxPyPzE4D<Double_t>>> * detP = 
        new vector<ROOT::Math::LorentzVector<ROOT::Math::PxPyPzE4D<Double_t>>>();
    // out data
    event outevent;

    int fileid = -1; int beamOn = 10; int randomid = -1; int prerandomid = -2;

    TChain mychain("event");
    for (auto the_file: filename)
    {
        if (!gSystem->AccessPathName(the_file))
        {
            cout << the_file << " is exist" << endl;
            mychain.Add(the_file);
        }
    }
    // mychain.SetBranchStatus("*", 0);
    // mychain.SetBranchStatus("EventID", 1);
    // mychain.SetBranchStatus("EidRandom", 1);
    // mychain.SetBranchStatus("detPos", 1);
    // mychain.SetBranchStatus("detP", 1);

    mychain.SetBranchAddress("detPos", &detPos);
    mychain.SetBranchAddress("detP", &detP);
    mychain.SetBranchAddress("EventID", &read_eventid);
    mychain.SetBranchAddress("EidRandom", &randomid);

    size_t total_entries = mychain.GetEntries();

    TFile * outfile = new TFile("data.root", "recreate");
    TTree * outtree = new TTree("mytree", "total");
    outtree->Branch("event", &outevent, "posX/F:posY:posZ:posT:momX:momY:momZ:eventid/S");

    for (size_t i = 0; i< total_entries; ++i)
    // for (int i = 0; i < 65; ++i)
    {
        mychain.GetEntry(i);
        for (int j = 0; j< detPos->size(); ++j)
        {
            outevent.positionX = detPos->at(j).X();
            outevent.positionY = detPos->at(j).Y();
            outevent.positionZ = detPos->at(j).Z();
            outevent.positionT = detPos->at(j).T();
            outevent.momentumX = detP->at(j).X();
            outevent.momentumY = detP->at(j).Y();
            outevent.momentumZ = detP->at(j).Z();
            if (randomid != prerandomid)
            {
                fileid++;
                prerandomid = randomid;
            }
            outevent.eventid = read_eventid + fileid * beamOn;
            if (i % 100000 == 0)
            {
                cout << "row: " << i << "\teventid: " << outevent.eventid << "\tpositionX: " << outevent.positionX
                    << "\tmomentumX: " << outevent.momentumX << endl;
            }
            outtree->Fill();
        }
    }
    outtree->Write();
    outfile->Close();
    return 0;
}

int charge_distribution()
{
    event readevent;
    Int_t eventid = 0;
    Int_t gain, ThisEventGain = 0;
    TChain chain("mytree");
    chain.Add("500V_40_1_det.root");
    chain.SetBranchAddress("event", &readevent);
    Int_t total = chain.GetEntries();
    auto ff = new TFile("ChargePDF.root", "recreate");
    auto tr = new TTree("charge", "the charge distribution");
    tr->Branch("EventID", &eventid, "EventID/I");
    tr->Branch("Gain", &gain, "Gain/I");
    for (Int_t i = 0; i< 10000000; ++i)
    {
        cout << "row: " << i << endl;
        chain.GetEntry(i);
        if(readevent.eventid == eventid)
        {
            ThisEventGain ++;
        }
        else
        {
            gain = ThisEventGain;
            if (ThisEventGain != 0)
                tr->Fill();
            ThisEventGain = 1;
            eventid = readevent.eventid;
        }
    }
    tr->Write();
    ff->Close();
    return 0;
}