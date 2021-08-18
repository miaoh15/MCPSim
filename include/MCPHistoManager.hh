#ifndef MCPHistoManager_h
#define MCPHistoManager_h 1

#include "globals.hh"
#include "G4Track.hh"
#include "G4VProcess.hh"

#include "Custom.hh"

#include <vector>
#include <string>

using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

class TFile;
class TTree;
class TVector3;

class MCPHistoManager{
    public:
    MCPHistoManager();
   ~MCPHistoManager();

    static MCPHistoManager* GetHistoManager();
    void ClearVector();
    void SetBranch();
    void Fill();
    /*void SetBranch(std::string name, std::vector<double>* pVecD);
    void SetBranch(std::string name, std::vector<int>* pVecI);
    void SetBranch(std::string name, std::vector<string>* pVecS);*/
    void OpenFile(std::string name);
    void CreateTree(std::string name);
    void Write();
    void Close();

    template<typename ItemType>
    void SetBranch(std::string name, ItemType& item);

    // For record information
    void SetValuePre(const G4Track* track);
    void SetValuePost(const G4Track* track);

    // Record SEY
    void FillSEY(G4double _ERSEY, G4double _RDSEY, G4double _TSSEY);

    void FillAngle(G4double _angle);
    void FillZ(G4double _z);

  private:

    static MCPHistoManager* fHistoManager;

    TFile* fTestRooFile;
    TTree*   fTestTree;

    vint TrackID;
    vdbl ParentID;
    vint Pdg;
    vFV P;
    vFV Pos;
    vdbl kEnergy;
    /*vector<double> Px;
    vector<double> Py;
    vector<double> Pz;
    vector<double> Posx;
    vector<double> Posy;
    vector<double> Posz;*/
    vstr CreatorProcess;
    vFV P_e;
    vFV Pos_e;
    vdbl kEnergy_e;
    vdbl ERSEY;
    vdbl RDSEY;
    vdbl TSSEY;
    vdbl theta_out;
    vdbl theta_in;
    vFV P_Uz;
    vFV Pos_Uz;
    vdbl z;

};

template<typename ItemType>
void MCPHistoManager::SetBranch(std::string name, ItemType& item){
  fTestTree->Branch(name.c_str(), &item);
}

#endif
