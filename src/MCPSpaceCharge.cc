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
#include "MCPSpaceCharge.hh"

#include "G4SystemOfUnits.hh"

#include "TMath.h"
#include <fstream>

MCPSpaceCharge::MCPSpaceCharge(){

    parameters = MCPParameters::GetParameters();

    // These data are got using MCP with 0.24 mm thickness and 3 um radius
    double Vol[13] = {300, 350, 400, 450, 250, 275, 300, 325, 350, 375, 400, 425, 450}; // V
    double TSEY[13] = {0.33, 0.7583, 1.477, 2.037, 1.394, 1.842, 2.337, 2.962, 3.634, 4.492, 5.466, 6.544, 7.712}; // This is the amplification
    double Length[13] = {3.409e-3 ,3.328e-3, 3.256e-3, 3.231e-3, 3.234e-3, 3.264e-3, 3.304e-3, 3.354e-3, 3.416e-3, 3.484e-3, 3.556e-3, 3.636e-3, 3.715e-3}; // mm

    double PartLength[13] = {0.12, 0.12, 0.12, 0.12, 0.06, 0.06, 0.06, 0.06, 0.06, 0.06, 0.06, 0.06, 0.06};
    double WholeLen[13] = {0.48, 0.48, 0.48, 0.48, 0.24, 0.24, 0.24, 0.24, 0.24, 0.24, 0.24, 0.24, 0.24};

    double SEY[13];
    double Voltage[13];
    for(int i=0; i<13; i++){
            Length[i] = Length[i]*mm;
            double Times = PartLength[i]*mm/Length[i];
            Voltage[i] = (Vol[i]*CLHEP::volt)/(WholeLen[i]*mm);
            SEY[i] = pow(TSEY[i], 1./Times);
    }

    spSEY = new TSpline3("spSEY", Voltage, SEY, 13);
    spLen = new TSpline3("spLen", Voltage, Length, 13);

    double totalLen = parameters->m_MCP_thickness;
    double binLen = 1e-4*mm;
    double Nbins = totalLen/binLen;
    double OriStrength = parameters->m_Strength;
    const int Nbins_int = (int)Nbins;

    double weight[Nbins_int];
    double depth[Nbins_int];

    double Nele = 1.;
    double localE = OriStrength;

    for(int i=0; i<Nbins; i++){
            if(i==0) Nele = Nele*pow(spSEY->Eval(localE), 0.5*binLen/spLen->Eval(localE));
            else Nele = Nele*pow(spSEY->Eval(localE), binLen/spLen->Eval(localE));
            double EleDen = 1.6e-19*Nele/(pow(3.e-6,2.)*TMath::Pi());
            localE = OriStrength-(EleDen/(8.9e-12*2.))*(volt/m);
            depth[i] = i*binLen+0.5*binLen;
            weight[i] = localE/OriStrength;
            //cout<<"localE: "<<localE/(volt/m)<<"\tOriStrength: "<<OriStrength/(volt/m)<<endl;
    }

    spWeight = new TSpline3("spWeight", depth, weight, Nbins);

    // Initialize another weight Function

    std::ifstream saturate_file;
    saturate_file.open(parameters->saturate_file, std::ios::in);
    std::vector<double> var_x;
    std::vector<double> var_y;
    double tmp_x, tmp_y;
    for (;saturate_file>> tmp_x;)
    {
        saturate_file >> tmp_y;
        var_x.push_back(tmp_x);
        var_y.push_back(tmp_y);
    }
    double * array_x = new double[var_x.size()];
    double * array_y = new double[var_y.size()];
    for (int i = 0; i < var_x.size(); ++i)
    {
        array_x[i] = var_x.at(i);
        array_y[i] = var_y.at(i);
    }

    spSaturateWeight = new TSpline3("SaturateWeight", array_x, array_y, var_x.size());
}

MCPSpaceCharge::~MCPSpaceCharge(){
    delete spSEY;
    delete spLen;
    delete spWeight;
}

double MCPSpaceCharge::GetWeight(double depth){
    return spWeight->Eval(depth);
}

// sigmoid function
double MCPSpaceCharge::GetWeightDependSigmoid(double L_D_ratio, double par1, double par2, double par3, double par4, double par5)
{
    double term1 = par2/(par3 + TMath::Exp(-par4 * L_D_ratio + par5));
    return par1 - term1;
}

double MCPSpaceCharge::GetWeightFromSpline(double L_D_ratio)
{
    return spSaturateWeight->Eval(L_D_ratio);
}