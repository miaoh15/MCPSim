//
// Created by zwei on 22-5-9.
//

#include "MyRoot.hh"

MyRoot * MyRoot::myroot = nullptr;

MyRoot::MyRoot()
{
    myroot = this;
    root_file = nullptr;
    tree1 = nullptr;
}

MyRoot::~MyRoot() {}

void MyRoot::Initialize()
{
    root_file = new TFile("myroot.root", "RECREATE");
    tree1 = new TTree("tree1", "normal");
    tree1->Branch("posX", &posX, "posX/D");
    tree1->Branch("posY", &posY, "posY/D");
    tree1->Branch("posZ", &posZ, "posZ/D");
    tree1->Branch("normalX", &normalX, "normalX/D");
    tree1->Branch("normalY", &normalY, "normalY/D");
    tree1->Branch("normalZ", &normalZ, "normalZ/D");

    tree2 = new TTree("tree2", "tree2");
    tree2->Branch("num", &num_of_sec, "num/I");
    tree2->Branch("process", process, "process[10]/C");
}

void MyRoot::FillData1(const G4ThreeVector & pos, const G4ThreeVector & normal)
{
    posX = pos.getX();
    posY = pos.getY();
    posZ = pos.getZ();

    normalX = normal.getX();
    normalY = normal.getY();
    normalZ = normal.getZ();

    tree1->Fill();
}

void MyRoot::FillData2(int num, std::string pro)
{
    num_of_sec = num;
    std::strcpy(process, pro.c_str());
    tree2->Fill();
}

void MyRoot::WriteClose()
{
    tree1->Write();
    tree2->Write();
    root_file->Close();
}

MyRoot * MyRoot::GetMyRootPointer()
{
    if (!myroot)
    {
        myroot = new MyRoot();
    }
    return myroot;
}


