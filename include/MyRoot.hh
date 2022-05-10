//
// Created by zwei on 22-5-9.
//

#ifndef MCP_MYROOT_H
#define MCP_MYROOT_H

#include "TFile.h"
#include "TTree.h"
#include "G4ThreeVector.hh"

class MyRoot
{
public:
    MyRoot();
    ~MyRoot();
    static MyRoot * GetMyRootPointer();
    void Initialize();
    void FillData(const G4ThreeVector & pos, const G4ThreeVector & normal);
    void WriteClose();

private:
    static MyRoot * myroot;
    TFile * root_file;
    TTree * tree1;
    double posX;
    double posY;
    double posZ;
    double normalX;
    double normalY;
    double normalZ;
};

#endif //MCP_MYROOT_H
