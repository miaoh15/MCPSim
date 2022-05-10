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
}

void MyRoot::FillData(const G4ThreeVector & pos, const G4ThreeVector & normal)
{
    posX = pos.getX();
    posY = pos.getY();
    posZ = pos.getZ();

    normalX = normal.getX();
    normalY = normal.getY();
    normalZ = normal.getZ();

    tree1->Fill();
}

void MyRoot::WriteClose()
{
    tree1->Write();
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


