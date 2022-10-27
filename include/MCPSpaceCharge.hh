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