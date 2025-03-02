
#include "MCPTorusMessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UImanager.hh"
#include "G4UIdirectory.hh"
#include "G4Torus.hh"

#include "MCPGeoListManager.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"

MCPTorusMessenger::MCPTorusMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Box directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPTorusMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName()+"geometry/";
    G4String cmdName = dir + "setInnerR";
    TorusInnerRCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    TorusInnerRCmd->SetGuidance("Set inner radius of the torus");
    TorusInnerRCmd->SetParameterName("InnerR", false);
    TorusInnerRCmd->SetUnitCategory("Length");

    cmdName = dir + "setOuterR";
    TorusOuterRCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    TorusOuterRCmd->SetGuidance("Set outer radius of the torus");
    TorusOuterRCmd->SetParameterName("OuterR", false);
    TorusOuterRCmd->SetRange("OuterR>0.");
    TorusOuterRCmd->SetUnitCategory("Length");

    cmdName = dir + "setStartPhi";
    TorusStartPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    TorusStartPhiCmd->SetGuidance("Set start angle of the torus segment");
    TorusStartPhiCmd->SetParameterName("StartPhi", true);
    TorusStartPhiCmd->SetDefaultValue(0*degree);
    TorusStartPhiCmd->SetUnitCategory("Angle");

    cmdName = dir + "setDeltaPhi";
    TorusDeltaPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    TorusDeltaPhiCmd->SetGuidance("Set delta angle of the torus segment");
    TorusDeltaPhiCmd->SetParameterName("DeltaPhi", true);
    TorusDeltaPhiCmd->SetDefaultValue(360*degree);
    TorusDeltaPhiCmd->SetUnitCategory("Angle");

    cmdName = dir + "setTorusR";
    TorusTorusRCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    TorusTorusRCmd->SetGuidance("Set toroidal radius of the torus");
    TorusTorusRCmd->SetParameterName("TorusR", false);
    TorusTorusRCmd->SetUnitCategory("Length");
}

MCPTorusMessenger::~MCPTorusMessenger()
{
    // Delete /MCP/Box directory and its commands
        delete TorusInnerRCmd;
        delete TorusOuterRCmd;
        delete TorusStartPhiCmd;
        delete TorusDeltaPhiCmd;
        delete TorusTorusRCmd;
}

double * MCPTorusMessenger::GetTorusOriginalParams()
{
    double* params = new double[5];
    auto tmp_sl = fListManager->GetSolid(mName);
    if (tmp_sl) {
        auto tmp_trap = dynamic_cast<G4Torus*> (tmp_sl);
        params[0]  = tmp_trap->GetRmin();
        params[1]  = tmp_trap->GetRmax();
        params[2]  = tmp_trap->GetRtor();
        params[3]  = tmp_trap->GetSPhi();
        params[4]  = tmp_trap->GetDPhi();
        return params;
    }
    return nullptr;

}

void MCPTorusMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    std::cout << "MCPTorusMessenger::SetNewValue is called\n";
    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }

    if (command == TorusInnerRCmd ) 
    {
        auto sl = fListManager->GetSolid(mName);
        double* params = GetTorusOriginalParams();
        if (sl && params) {
            auto box = dynamic_cast<G4Torus*> (sl);
            box->SetAllParameters(
                TorusInnerRCmd->GetNewDoubleValue(newValue),
                params[1],
                params[2],
                params[3],
                params[4]
            );
        }

    }
    if (command == TorusOuterRCmd)
    {
        auto sl = fListManager->GetSolid(mName);
        double* params = GetTorusOriginalParams();
        if (sl && params) {
            auto box = dynamic_cast<G4Torus*> (sl);
            box->SetAllParameters(
                params[0],
                TorusOuterRCmd->GetNewDoubleValue(newValue),
                params[2],
                params[3],
                params[4]
            );
        }

    }
    if (command == TorusTorusRCmd) 
    {
        auto sl = fListManager->GetSolid(mName);
        double* params = GetTorusOriginalParams();
        if (sl && params) {
            auto box = dynamic_cast<G4Torus*> (sl);
            box->SetAllParameters(
                params[0],
                params[1],
                TorusTorusRCmd->GetNewDoubleValue(newValue),
                params[3],
                params[4]
            );
        }

    }
    if (command == TorusStartPhiCmd) 
    {
        auto sl = fListManager->GetSolid(mName);
        double* params = GetTorusOriginalParams();
        if (sl && params) {
            auto box = dynamic_cast<G4Torus*> (sl);
            box->SetAllParameters(
                params[0],
                params[1],
                params[2],
                TorusStartPhiCmd->GetNewDoubleValue(newValue),
                params[4]
            );
        }

    }
    if (command == TorusDeltaPhiCmd) 
    {
        auto sl = fListManager->GetSolid(mName);
        double* params = GetTorusOriginalParams();
        if (sl && params) {
            auto box = dynamic_cast<G4Torus*> (sl);
            box->SetAllParameters(
                params[0],
                params[1],
                params[2],
                params[3],
                TorusDeltaPhiCmd->GetNewDoubleValue(newValue)
            );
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
