/* ====================================================================
* This program is free software: you can redistribute it and/or modify 
* it under the terms of the GNU General Public License as published by 
* the Free Software Foundation, either version 3 of the License, or 
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful, 
* but WITHOUT ANY WARRANTY; without even the implied warranty of 
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License 
* along with this program. If not, see <https://www.gnu.org/licenses/>.
* ======================================================================
* 
* Author: Huaxing Peng
* Email: penghuaxing@ihep.ac.cn
* Author: Han Miao
* Email: miaohan@ihep.ac.cn
*/ 
#ifndef MCPHistoManager_h
#define MCPHistoManager_h 1

#include "globals.hh"
#include "G4VProcess.hh"
#include "G4Track.hh"
#include "G4DynamicParticle.hh"

#include "Custom.hh"

#include <vector>
#include <string>

using namespace std;

class MCPSecEleYield;
class MCPSecondaryElectron;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

class TFile;
class TTree;
class TVector3;
class MCPParameters;

class MCPHistoManager{
    public:
    MCPHistoManager();
   ~MCPHistoManager();

    static MCPHistoManager* GetHistoManager();
    void ClearVector();
    void SetBranch();
    void Fill();
    void OpenFile(std::string name);
    void CreateTree(std::string name);
    void Write();
    void Close();

    template<typename ItemType>
    void SetBranch(std::string name, ItemType& item);

    // For record information
    void SetValuePre(const G4Track* track);
    void SetValuePost(const G4Track* track);
    void SetSDHit(G4Step* step);

    // Record SEY
    void FillSEY(G4double _ERSEY, G4double _RDSEY, G4double _TSSEY);

    void FillAngle(G4double _angle);
    void FillAngleIn(G4double _angle);

    // Protect memory
/*    void FillSec(G4Track* track);
    void FillDP(G4DynamicParticle* DP);
    void ReleaseMem();*/
    // Record Event ID and EventID_random to discern event
    void FillEventID(G4int id, G4int random_id);


  private:

    MCPSecEleYield* fSecEleYield;
    MCPSecondaryElectron* fSecondaryElectron;

    static MCPHistoManager* fHistoManager;

    TFile* fTestRooFile;
    TTree*   fTestTree;

    MCPParameters* parameters;

    vint TrackID;
    vint ParentID;
    vint Pdg;
    vFV P;
    vFV Pos;
    vFV detP;
    vFV detPos;
    vdbl kEnergy;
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
    vFV P_e_Uz;
    vFV Pos_e_Uz;

/*    std::vector<G4Track*> SecondaryStore;
    std::vector<G4DynamicParticle*> DPStore;*/
    G4int eventID_random;
    G4int eventID;

};

template<typename ItemType>
void MCPHistoManager::SetBranch(std::string name, ItemType& item){
  fTestTree->Branch(name.c_str(), &item);
}

#endif
