#include "MCPConstantField.hh"

#include "G4SystemOfUnits.hh"
#include "G4AutoLock.hh"

#include "TMath.h"

namespace{
    G4Mutex MCPElectricFieldLock = G4MUTEX_INITIALIZER;
}

using namespace std;

MCPConstantField::MCPConstantField(){
    parameters = MCPParameters::GetParameters();
    OriStrength = parameters->m_Strength;

    spaceCharge = new MCPSpaceCharge();
}

void MCPConstantField::GetFieldValue(const G4double point[4], G4double *Bfield) const{

    Bfield[0] = 0.;
    Bfield[1] = 0.;
    Bfield[2] = 0.;        
    Bfield[3] = 0.;
//    Bfield[4] = sin(CLHEP::pi*parameters->m_hole_rotate/180)*OriStrength*spaceCharge->GetWeight(point[2]+parameters->m_MCP_thickness/2.);
//    Bfield[5] = -cos(CLHEP::pi*parameters->m_hole_rotate/180)*OriStrength*spaceCharge->GetWeight(point[2]+parameters->m_MCP_thickness/2.);
// 使用sigmoid函数来代表权重
    Bfield[4] = sin(CLHEP::pi*parameters->m_hole_rotate/180.0)*OriStrength*spaceCharge->GetWeightDependSigmoid((point[2]+parameters->m_MCP_thickness/2.0)/(parameters->m_hole_radius*2.0),
                                                                                                              parameters->sigmoid_par1,
                                                                                                              parameters->sigmoid_par2,
                                                                                                              parameters->sigmoid_par3,
                                                                                                              parameters->sigmoid_par4,
                                                                                                              parameters->sigmoid_par5);
    Bfield[5] = -cos(CLHEP::pi*parameters->m_hole_rotate/180.0)*OriStrength*spaceCharge->GetWeightDependSigmoid((point[2]+parameters->m_MCP_thickness/2.0)/(parameters->m_hole_radius*2.0),
                                                                                                              parameters->sigmoid_par1,
                                                                                                              parameters->sigmoid_par2,
                                                                                                              parameters->sigmoid_par3,
                                                                                                              parameters->sigmoid_par4,
                                                                                                              parameters->sigmoid_par5);
//    cout << "Get into MCPConstant Field" << endl;
//    cout << "OriStength: " << OriStrength << endl;

}