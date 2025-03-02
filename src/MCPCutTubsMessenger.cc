
#include "MCPCutTubsMessenger.hh"
#include "G4CutTubs.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UImanager.hh"
#include "G4UIdirectory.hh"
#include "G4Box.hh"

#include "MCPGeoListManager.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"

MCPCutTubsMessenger::MCPCutTubsMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Box directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPCutTubsMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName() + "geometry/";
    G4String cmdName = dir + "setInnerR";
    CutTubsInnerRCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    CutTubsInnerRCmd->SetGuidance("Set inner radius of the cutted tube");
    CutTubsInnerRCmd->SetParameterName("InnerR", false);
    CutTubsInnerRCmd->SetUnitCategory("Length");

    cmdName = dir + "setOuterR";
    CutTubsOuterRCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    CutTubsOuterRCmd->SetGuidance("Set outer radius of the cutted tube");
    CutTubsOuterRCmd->SetParameterName("OuterR", false);
    CutTubsOuterRCmd->SetRange("OuterR>0.");
    CutTubsOuterRCmd->SetUnitCategory("Length");

    cmdName = dir + "setStartPhi";
    CutTubsStartPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    CutTubsStartPhiCmd->SetGuidance("Set start angle of the  cutted tube segment");
    CutTubsStartPhiCmd->SetParameterName("StartPhi", true);
    CutTubsStartPhiCmd->SetDefaultValue(0*degree);
    CutTubsStartPhiCmd->SetUnitCategory("Angle");

    cmdName = dir + "setDeltaPhi";
    CutTubsDeltaPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    CutTubsDeltaPhiCmd->SetGuidance("Set delta angle of the cutted tube segment");
    CutTubsDeltaPhiCmd->SetParameterName("DeltaPhi", true);
    CutTubsDeltaPhiCmd->SetDefaultValue(360*degree);
    CutTubsDeltaPhiCmd->SetUnitCategory("Angle");

    cmdName = dir + "setZLength";
    CutTubsZLengthCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    CutTubsZLengthCmd->SetGuidance("Set length radius of the cutted tube");
    CutTubsZLengthCmd->SetParameterName("ZLength", false);
    CutTubsZLengthCmd->SetUnitCategory("Length");

    cmdName = dir + "setNegativeNorm";
    CutTubsNegNormCmd = new G4UIcmdWith3Vector(cmdName.c_str(), this);
    CutTubsNegNormCmd->SetGuidance("Set cutting plane normal at -z/2");
    CutTubsNegNormCmd->SetParameterName("NegativeNormX", "NegativeNormY", "NegativeNormZ", true);
    CutTubsNegNormCmd->SetDefaultValue(G4ThreeVector(0,0,-1));

    cmdName = dir + "setPositiveNorm";
    CutTubsPosNormCmd = new G4UIcmdWith3Vector(cmdName.c_str(), this);
    CutTubsPosNormCmd->SetGuidance("Set cutting plane normal at +z/2");
    CutTubsPosNormCmd->SetParameterName("PositiveNormX", "PositiveNormY", "PositiveNormZ", true);
    CutTubsPosNormCmd->SetDefaultValue(G4ThreeVector(0,0,1));
}

MCPCutTubsMessenger::~MCPCutTubsMessenger()
{
    // Delete /MCP/Box directory and its commands
    delete CutTubsInnerRCmd;
    delete CutTubsOuterRCmd;
    delete CutTubsStartPhiCmd;
    delete CutTubsDeltaPhiCmd;
    delete CutTubsZLengthCmd;
    delete CutTubsNegNormCmd;
    delete CutTubsPosNormCmd;
}

void MCPCutTubsMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    std::cout << "MCPCutTubsMessenger::SetNewValue is called\n";
    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }
    if (command == CutTubsInnerRCmd ) {
        G4double x =CutTubsInnerRCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4CutTubs*> (tmp_sl);
            box->SetInnerRadius(x);
        }
    }
    if (command == CutTubsOuterRCmd) {
        G4double x = CutTubsOuterRCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4CutTubs*> (tmp_sl);
            box->SetOuterRadius(x);
        }
    }
    if (command == CutTubsZLengthCmd) {
        G4double x = CutTubsZLengthCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4CutTubs*> (tmp_sl);
            box->SetZHalfLength(x/2.0);
        }
    }
    if (command == CutTubsStartPhiCmd) {
        G4double x = CutTubsStartPhiCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4CutTubs*> (tmp_sl);
            box->SetStartPhiAngle(x);   
        }
    }
    if (command == CutTubsDeltaPhiCmd) {
        G4double x = CutTubsDeltaPhiCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4CutTubs*> (tmp_sl);
            box->SetDeltaPhiAngle(x);   
        }
    }
    if (command == CutTubsNegNormCmd) {
        G4CutTubs*  tmp_sl = dynamic_cast<G4CutTubs*> (fListManager->GetSolid(mName));
        auto tmpInnerRadius = tmp_sl->GetInnerRadius();
        auto tmpOuterRadius = tmp_sl->GetOuterRadius();
        auto tmpZHalfLength = tmp_sl->GetZHalfLength();
        auto tmpStartPhi = tmp_sl->GetStartPhiAngle();
        auto tmpDeltaPhi = tmp_sl->GetDeltaPhiAngle();
        auto tmpPosNorm = tmp_sl->GetHighNorm();
        auto tmpNegNorm = CutTubsNegNormCmd->GetNew3VectorValue(newValue);
        tmp_sl = new G4CutTubs(mName, 
                               tmpInnerRadius, 
                               tmpOuterRadius, 
                               tmpZHalfLength, 
                               tmpStartPhi, 
                               tmpDeltaPhi, 
                               tmpNegNorm, 
                               tmpPosNorm);
    }
    if (command == CutTubsPosNormCmd) {
        G4CutTubs*  tmp_sl = dynamic_cast<G4CutTubs*> (fListManager->GetSolid(mName));
        auto tmpInnerRadius = tmp_sl->GetInnerRadius();
        auto tmpOuterRadius = tmp_sl->GetOuterRadius();
        auto tmpZHalfLength = tmp_sl->GetZHalfLength();
        auto tmpStartPhi = tmp_sl->GetStartPhiAngle();
        auto tmpDeltaPhi = tmp_sl->GetDeltaPhiAngle();
        auto tmpNegNorm = tmp_sl->GetLowNorm();
        auto tmpPosNorm = CutTubsPosNormCmd->GetNew3VectorValue(newValue);
        tmp_sl = new G4CutTubs(mName, 
                               tmpInnerRadius, 
                               tmpOuterRadius, 
                               tmpZHalfLength, 
                               tmpStartPhi, 
                               tmpDeltaPhi, 
                               tmpNegNorm, 
                               tmpPosNorm);
    }

    if (command == fPosCmd)
    {
        auto tmp_py = fListManager->GetPlacement(mName);
        tmp_py->SetTranslation(fPosCmd->GetNew3VectorValue(newValue));
    }
    if (command == fRotCmd)
    {
        auto tmp_py = fListManager->GetPlacement(mName);
        fRotMatrix->rotateX(fRotCmd->GetNew3VectorValue(newValue).x());
        fRotMatrix->rotateY(fRotCmd->GetNew3VectorValue(newValue).y());
        fRotMatrix->rotateZ(fRotCmd->GetNew3VectorValue(newValue).z());
        tmp_py->SetRotation(fRotMatrix);
    }
    if (command == fMatCmd)
    {
        auto mat_man = G4NistManager::Instance();
        auto tmp_lv = fListManager->GetLogical(mName);
        auto tmp_mat = mat_man->FindOrBuildMaterial(newValue);
        if (tmp_mat && tmp_lv)
        {
            std::cout << "Penghuaxing Material " << newValue << "Setting Successed\n";
            tmp_lv->SetMaterial(tmp_mat);
        }
        else
        {
            std::cout << "Material not found or logical volume not found\n";
            tmp_lv->SetMaterial(G4NistManager::Instance()->FindOrBuildMaterial("G4_AIR"));
        }
    }
}