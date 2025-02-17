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
#include "MCPRandomSvc.hh"
#include "G4RandomTools.hh"

using namespace std;

MCPRandomSvc* MCPRandomSvc::fRandomSvc = 0;
TRandom* MCPRandomSvc::fRandomROOT = 0;

MCPRandomSvc::MCPRandomSvc(){
    fRandomSvc = this;

    fRandomROOT = new TRandom3();
    fRandomROOT->SetSeed(clock());

    G4Random::setTheSeed(clock());
}

MCPRandomSvc* MCPRandomSvc::GetRandomSvc(){
    if(!fRandomSvc){
        fRandomSvc = new MCPRandomSvc();
    }
    return fRandomSvc;
}

TRandom* MCPRandomSvc::GetRandomROOT(){
    if(!fRandomROOT){
        fRandomROOT = new TRandom();
        fRandomROOT->SetSeed(clock());
    }
    return fRandomROOT;
}

void MCPRandomSvc::SetRandomSeedG4(int seed){
    G4Random::setTheSeed(seed);
}

void MCPRandomSvc::SetRandomSeedROOT(int seed){
    fRandomROOT->SetSeed(seed);
}