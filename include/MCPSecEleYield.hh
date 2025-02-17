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
#ifndef MCPSecEleYield_h
#define MCPSecEleYield_h 1

#include "globals.hh"
#include "G4Material.hh"
#include "G4ParticleDefinition.hh"
#include "MCPParameters.hh"

#include "TSpline.h"
#include "TF1.h"

using namespace std;

class MCPSecEleYield
{
    public:

    MCPSecEleYield(/*G4ParticleDefinition* particle*/);
    ~MCPSecEleYield();

    G4double GetYieldER(G4double energy);
    G4double GetYieldRD(G4double energy);
    G4double GetYieldTS(G4double energy);
    G4double GetTotalInitYield(G4double energy);
    // Author: Penghuaxing
    // Date: 2022-08-21
    // Description: The Function of Secondary Electron Yield
    //              Reference to: 10.1103/PhysRevSTAB.5.124404
    G4double GetYieldER(G4double energy, bool function);
    G4double GetYieldRD(G4double energy, bool function);
    G4double GetYieldTS(G4double energy, bool function);
    G4double GetYieldTSWithAngle(G4double energy, G4double theta);
    G4double GetYieldTSFromTotal(G4double energy, G4bool function, double theta = 0);

    private:

    vector<G4double> m_EREnergy;
    vector<G4double> m_ERYield;

    vector<G4double> m_RDEnergy;
    vector<G4double> m_RDYield;

    vector<G4double> m_TSEnergy;
    vector<G4double> m_TSYield;

    TSpline3* spERSEY;
    TSpline3* spRDSEY;
    TSpline3* spTSSEY;

    TF1 * TrueSecYieldNoAngle = nullptr;
    TF1 * TrueSecYield = nullptr;
    TF1 * FunElastic = nullptr;
    TF1 * FunRediff = nullptr;

    MCPParameters* parameters;

    static double E_Theta(double x, double E_ts = 250, double t3 = 0.7, double t4 = 1.0);
    static double Delta_Theta(double x, double delta_ts = 2, double t1 = 0.66, double t2 = 0.8);
    static double Rediff(double *x, double * par);
    static double Elastic(double *x, double * par);
    static double TrueSecond(double *x, double * par);
    static double TrueSecondNoAngle(double *x, double * par);
};

#endif