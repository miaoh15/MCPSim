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
#ifndef MCPSecEleSpectrum_h
#define MCPSecEleSpectrum_h 1

#include "globals.hh"
#include "G4Material.hh"
#include "G4ParticleDefinition.hh"

#include "MCPParameters.hh"

#include "TH1D.h"
#include "TF1.h"
#include "TRandom.h"

using namespace std;

class MCPSecEleSpectrum
{
    public:

    MCPSecEleSpectrum(/*G4ParticleDefinition* particle*/);
    ~MCPSecEleSpectrum();

    G4double GetSecEnergyER(G4double energy);
    G4double GetSecEnergyRD(G4double energy);
    G4double GetSecEnergyTS(G4double energy);


    private:

    static double CDF_scatter(double * x, double * par);
    static double sample_scatter(double * x, double * par);

    static double CDF_inscatter(double * x, double * par);
    static double sample_inscatter(double * x, double * par);

    static double CDF_true_secondary(double * x, double * par);
    static double sample_true_secondary(double * x, double * par);

    vector<G4double> m_EREnergy;
    vector<G4double> m_ERYield;

    vector<G4double> m_RDEnergy;
    vector<G4double> m_RDYield;

    vector<G4double> m_TSEnergy;
    vector<G4double> m_TSYield;

    TH1D* m_ERSpectrum;
    TH1D* m_RDSpectrum;
    TH1D* m_TSSpectrum;

    TF1* Sample_ERSpectrum;
    TF1* Sample_RDSpectrum;
    TF1* Sample_TSSpectrum;

    TF1* CDF_ERSpectrum;
    TF1* CDF_RDSpectrum;
    TF1* CDF_TSSpectrum;

    MCPParameters* parameters;
    TRandom* random;
};

#endif