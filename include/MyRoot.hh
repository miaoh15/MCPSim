//
// Created by zwei on 22-5-9.
//

#ifndef MCP_MYROOT_H
#define MCP_MYROOT_H

#include "TFile.h"
#include "TTree.h"
#include "G4ThreeVector.hh"
#include <string>

class MyRoot
{
public:
    MyRoot();
    ~MyRoot();
    static MyRoot * GetMyRootPointer();
    void Initialize();
    void FillData1(const G4ThreeVector & pos, const G4ThreeVector & normal);
    void FillData2(int num, std::string pro);
    void WriteClose();

private:
    static MyRoot * myroot;
    TFile * root_file;
    TTree * tree1;
    TTree * tree2;
    double posX;
    double posY;
    double posZ;
    double normalX;
    double normalY;
    double normalZ;

    int num_of_sec;
    char process[10];
};

#endif //MCP_MYROOT_H
