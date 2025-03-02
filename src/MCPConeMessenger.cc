
#include "MCPConeMessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UImanager.hh"
#include "G4UIdirectory.hh"
#include "G4Box.hh"
#include "G4Cons.hh"

#include "MCPGeoListManager.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"

MCPConeMessenger::MCPConeMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Box directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPConeMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName() + "geometry/";
    G4String cmdName; cmdName = dir+"setRmin1";
    ConeRmin1Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    ConeRmin1Cmd->SetGuidance("Set internal radius on one side of the cone (0 for full cone).");
    ConeRmin1Cmd->SetParameterName("Rmin1",false);
    ConeRmin1Cmd->SetRange("Rmin1>=0.");
    ConeRmin1Cmd->SetUnitCategory("Length");

    cmdName = dir+"setRmax1";
    ConeRmax1Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    ConeRmax1Cmd->SetGuidance("Set external radius on one side of the cone.");
    ConeRmax1Cmd->SetParameterName("Rmax1",false);
    ConeRmax1Cmd->SetRange("Rmax1>0.");
    ConeRmax1Cmd->SetUnitCategory("Length");

    cmdName = dir+"setRmin2";
    ConeRmin2Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    ConeRmin2Cmd->SetGuidance("Set internal radius on one side of the cone (0 for full cone).");
    ConeRmin2Cmd->SetParameterName("Rmin2",false);
    ConeRmin2Cmd->SetRange("Rmin2>=0.");
    ConeRmin2Cmd->SetUnitCategory("Length");

    cmdName = dir+"setRmax2";
    ConeRmax2Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    ConeRmax2Cmd->SetGuidance("Set external radius on one side of the cone.");
    ConeRmax2Cmd->SetParameterName("Rmax2",false);
    ConeRmax2Cmd->SetRange("Rmax2>0.");
    ConeRmax2Cmd->SetUnitCategory("Length");

    cmdName = dir+"setHeight";
    ConeHeightCmd = new G4UIcmdWithADoubleAndUnit(cmdName,this);
    ConeHeightCmd->SetGuidance("Set height of the cone.");
    ConeHeightCmd->SetParameterName("Height",false);
    ConeHeightCmd->SetRange("Height>0.");
    ConeHeightCmd->SetUnitCategory("Length");

    cmdName = dir+"setPhiStart";
    ConeSPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    ConeSPhiCmd->SetGuidance("Set start phi angle.");
    ConeSPhiCmd->SetParameterName("PhiStart",false);
    ConeSPhiCmd->SetUnitCategory("Angle");

    cmdName = dir+"setDeltaPhi";
    ConeDPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    ConeDPhiCmd->SetGuidance("Set phi angular span (2PI for full cone).");
    ConeDPhiCmd->SetParameterName("DeltaPhi",false);
    ConeDPhiCmd->SetUnitCategory("Angle");
}

MCPConeMessenger::~MCPConeMessenger()
{
    // Delete /MCP/Box directory and its commands
        delete ConeHeightCmd;
        delete ConeRmin1Cmd;
        delete ConeRmax1Cmd;
        delete ConeRmin2Cmd;
        delete ConeRmax2Cmd;
        delete ConeSPhiCmd;
        delete ConeDPhiCmd;
}

void MCPConeMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    std::cout << "MCPConeMessenger::SetNewValue is called\n";
    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }
    if (command == ConeHeightCmd) {
        G4double x = ConeHeightCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetZHalfLength(x/2.0);
        }
    }
    if (command ==ConeRmin1Cmd) {
        G4double x = ConeRmin1Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetInnerRadiusMinusZ(x);
        }
    }
    if (command == ConeRmax1Cmd) {
        G4double x = ConeRmax1Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetOuterRadiusMinusZ(x);
        }
    }
    if (command ==ConeRmin2Cmd) {
        G4double x = ConeRmin2Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetInnerRadiusPlusZ(x);   
        }
    }
    if (command == ConeRmax2Cmd) {
        G4double x =ConeRmax2Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetOuterRadiusPlusZ(x);   
        }
    }
    if (command == ConeSPhiCmd) {
        G4double x =ConeSPhiCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetStartPhiAngle(x);   
        }
    }
    if (command == ConeDPhiCmd) {
        G4double x =ConeDPhiCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            auto box = dynamic_cast<G4Cons*> (tmp_sl);
            box->SetDeltaPhiAngle(x);   
        }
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