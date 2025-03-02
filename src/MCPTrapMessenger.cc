
#include "MCPTrapMessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UImanager.hh"
#include "G4UIdirectory.hh"
#include "G4Box.hh"
#include "G4Cons.hh"
#include "G4Trap.hh"

#include "MCPGeoListManager.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"

MCPTrapMessenger::MCPTrapMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Box directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPTrapMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName();
    G4String cmdName;

    cmdName = GetDirectoryName()+"geometry/setDz";
    TrapDzCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDzCmd->SetGuidance("Set Dz of Trap.");
    TrapDzCmd->SetParameterName("Dz",false);
    TrapDzCmd->SetRange("Dz>0.");
    TrapDzCmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setTheta";
    TrapThetaCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapThetaCmd->SetGuidance("Set Theta of Trap.");
    TrapThetaCmd->SetParameterName("Theta",false);
    TrapThetaCmd->SetUnitCategory("Angle");

    cmdName = GetDirectoryName()+"geometry/setPhi";
    TrapPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapPhiCmd->SetGuidance("Set Phi of Trap.");
    TrapPhiCmd->SetParameterName("Phi",false);
    TrapPhiCmd->SetUnitCategory("Angle");

    cmdName = GetDirectoryName()+"geometry/setDy1";
    TrapDy1Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDy1Cmd->SetGuidance("Set Dy1 of Trap.");
    TrapDy1Cmd->SetParameterName("Dy1",false);
    TrapDy1Cmd->SetRange("Dy1>0.");
    TrapDy1Cmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setDx1";
    TrapDx1Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDx1Cmd->SetGuidance("Set Dx1 of Trap.");
    TrapDx1Cmd->SetParameterName("Dx1",false);
    TrapDx1Cmd->SetRange("Dx1>0.");
    TrapDx1Cmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setDx2";
    TrapDx2Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDx2Cmd->SetGuidance("Set Dx2 of Trap.");
    TrapDx2Cmd->SetParameterName("Dx2",false);
    TrapDx2Cmd->SetRange("Dx2>0.");
    TrapDx2Cmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setAlp1";
    TrapAlp1Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapAlp1Cmd->SetGuidance("Set Alp1 of Trap.");
    TrapAlp1Cmd->SetParameterName("Alp1",false);
    TrapAlp1Cmd->SetUnitCategory("Angle");

    cmdName = GetDirectoryName()+"geometry/setDy2";
    TrapDy2Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDy2Cmd->SetGuidance("Set Dy2 of Trap.");
    TrapDy2Cmd->SetParameterName("Dy2",false);
    TrapDy2Cmd->SetRange("Dy2>0.");
    TrapDy2Cmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setDx3";
    TrapDx3Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDx3Cmd->SetGuidance("Set Dx3 of Trap.");
    TrapDx3Cmd->SetParameterName("Dx3",false);
    TrapDx3Cmd->SetRange("Dx3>0.");
    TrapDx3Cmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setDx4";
    TrapDx4Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapDx4Cmd->SetGuidance("Set Dx4 of Trap.");
    TrapDx4Cmd->SetParameterName("Dx4",false);
    TrapDx4Cmd->SetRange("Dx4>0.");
    TrapDx4Cmd->SetUnitCategory("Length");

    cmdName = GetDirectoryName()+"geometry/setAlp2";
    TrapAlp2Cmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    TrapAlp2Cmd->SetGuidance("Set Alp2 of Trap.");
    TrapAlp2Cmd->SetParameterName("Alp2",false);
    TrapAlp2Cmd->SetUnitCategory("Angle");
}

MCPTrapMessenger::~MCPTrapMessenger()
{
    // Delete /MCP/Box directory and its commands
    delete TrapDzCmd;
    delete TrapThetaCmd;
    delete TrapPhiCmd;
    delete TrapDy1Cmd;
    delete TrapDx1Cmd;
    delete TrapDx2Cmd;
    delete TrapAlp1Cmd;
    delete TrapDy2Cmd;
    delete TrapDx3Cmd;
    delete TrapDx4Cmd;
    delete TrapAlp2Cmd;
}

double * MCPTrapMessenger::GetTrapOriginalParams()
{
    double* params = new double[11];
    auto tmp_sl = fListManager->GetSolid(mName);
    if (tmp_sl) {
        auto tmp_trap = dynamic_cast<G4Trap*> (tmp_sl);
        params[0]  = tmp_trap->GetZHalfLength();
        params[1]  = tmp_trap->GetTheta();
        params[2]  = tmp_trap->GetPhi();
        params[3]  = tmp_trap->GetYHalfLength1();
        params[4]  = tmp_trap->GetXHalfLength1();
        params[5]  = tmp_trap->GetXHalfLength2();
        params[6]  = tmp_trap->GetAlpha1();
        params[7]  = tmp_trap->GetYHalfLength2();
        params[8]  = tmp_trap->GetXHalfLength3();
        params[9]  = tmp_trap->GetXHalfLength4();
        params[10] = tmp_trap->GetAlpha2();
        return params;
    }
    return nullptr;

}

void MCPTrapMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    std::cout << "MCPTrapMessenger::SetNewValue is called\n";
    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }

    if( command == TrapDzCmd )
    {
        G4double x = TrapDzCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(x/2.0, 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }

    }
    if( command==TrapThetaCmd )
    {
        G4double x = TrapThetaCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 x, 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
  if( command==TrapPhiCmd )
    {
        G4double x = TrapPhiCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 x, 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
  if( command==TrapDy1Cmd )
    {
        G4double x = TrapDy1Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 x, 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
    if( command==TrapDx1Cmd )
    {
        G4double x = TrapDx1Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 x, 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
    if( command==TrapDx2Cmd )
    {
        G4double x =TrapDx2Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 x, 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
    if( command==TrapAlp1Cmd )
    {
        G4double x = TrapAlp1Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 x, 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
    if( command==TrapDy2Cmd )
    {
        G4double x =TrapDy2Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 x, 
                                 params[8], 
                                 params[9], 
                                 params[10]);
        }
    }
    if( command==TrapDx3Cmd )
    {
        G4double x = TrapDx3Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 x, 
                                 params[9], 
                                 params[10]);
        }
    }
    if( command==TrapDx4Cmd )
    {
        G4double x =TrapDx4Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 x, 
                                 params[10]);
        }
    }
    if( command==TrapAlp2Cmd )
    {
        G4double x =TrapAlp2Cmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetTrapOriginalParams();

        if (tmp_sl!=nullptr && params!=nullptr) {
            auto box = dynamic_cast<G4Trap*> (tmp_sl);
            box->SetAllParameters(params[0], 
                                 params[1], 
                                 params[2], 
                                 params[3], 
                                 params[4], 
                                 params[5], 
                                 params[6], 
                                 params[7], 
                                 params[8], 
                                 params[9], 
                                 x);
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
