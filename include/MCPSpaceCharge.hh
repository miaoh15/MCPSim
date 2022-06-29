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

    private:
    MCPParameters* parameters;

    TSpline3* spSEY;
    TSpline3* spLen;
    TSpline3* spWeight;
};

#endif