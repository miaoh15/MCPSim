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
#ifndef MCPSpaceCharge_h
#define MCPSpaceCharge_h 1

#include "MCPParameters.hh"

#include "TSpline.h"

class MCPSpaceCharge
{
    public:
    MCPSpaceCharge();
    ~MCPSpaceCharge();

    double GetWeight(double depth);

    // 论文 Saturation in Continuous Channel Electron Multipliers 中的饱和效应
    double GetWeightDependSigmoid(double L_D_ratio, double par1, double par2, double par3, double par4, double par5);
    double GetWeightFromSpline(double L_D_ratio);

    private:
    MCPParameters* parameters;

    TSpline3* spSEY;
    TSpline3* spLen;
    TSpline3* spWeight;
    TSpline3* spSaturateWeight;
};

#endif