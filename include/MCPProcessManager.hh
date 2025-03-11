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
#ifndef MCPProcessManager_h
#define MCPProcessManager_h 1

#include "MCPHistoManager.hh"
#include "MCPParameters.hh"

#include "globals.hh"

#include "G4Track.hh"

#include <vector>
#include <string>

#include "MCPProcessMessenger.hh"

class G4Run;
class MCPRandomSvc;

class MCPProcessManager{
    public:

    MCPProcessManager();
    ~MCPProcessManager();

    static MCPProcessManager* GetProcessManager();
    void BeginOfRunAction(const G4Run* aRun);
    void EndOfRunAction();
    void PreUserTrackingAction(const G4Track* track);
    void PostUserTrackingAction(const G4Track* track);
    void BeginOfEventAction();
    void EndOfEventAction();
    void UserSteppingAction(const G4Step* );
    G4bool ProcessHits(G4Step*);
    // Messenger Mothed
    void SetRootSeed(int seed);
    void SetG4Seed(int seed);
    void SetRootFileName(G4String file_name);

    void FillSEY(G4double ERSEY, G4double RDSEY, G4double TSSEY);

    private:
    MCPHistoManager* fHistoManager;
    MCPParameters* parameters;
    static MCPProcessManager* fProcessManager;

    G4String root_file_name;
    MCPProcessMessenger* ProMessenger;

    MCPRandomSvc * random;
    G4int event_random;
    G4int eventid;
};

#endif
