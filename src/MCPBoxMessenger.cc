#include "MCPBoxMessenger.hh"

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

MCPBoxMessenger::MCPBoxMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Box directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPBoxMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName() + "geometry/";
    G4String cmdName;

    cmdName = dir + "setXLength"; 
//  G4cout << " ########################"<< Gateendl;
//  G4cout << " ### GetDirectoryName() = " << cmdName << Gateendl;  
    fBoxXCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    fBoxXCmd->SetGuidance("Set length along X of the box.");
    fBoxXCmd->SetParameterName("Length",false);
    fBoxXCmd->SetRange("Length>0.");
    fBoxXCmd->SetUnitCategory("Length");

    cmdName = dir + "setYLength";
//  G4cout << " ########################"<< Gateendl;
//  G4cout << " ### GetDirectoryName() " << cmdName << Gateendl;
    fBoxYCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    fBoxYCmd->SetGuidance("Set length along Y of the box.");
    fBoxYCmd->SetParameterName("Length",false);
    fBoxYCmd->SetRange("Length>0.");
    fBoxYCmd->SetUnitCategory("Length");

    cmdName = dir + "setZLength";
//  G4cout << " ########################"<< Gateendl;
//  G4cout << " ### GetDirectoryName() " << cmdName << Gateendl;
    fBoxZCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    fBoxZCmd->SetGuidance("Set length along Z of the box.");
    fBoxZCmd->SetParameterName("Length",false);
    fBoxZCmd->SetRange("Length>0.");
    fBoxZCmd->SetUnitCategory("Length");
}

MCPBoxMessenger::~MCPBoxMessenger()
{
    // Delete /MCP/Box directory and its commands
}

void MCPBoxMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    std::cout << "MCPBoxMessenger::SetNewValue is called\n";
    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }
    if (command == fBoxXCmd)
    {
        // Create a box with the given dimensions
        G4double x = fBoxXCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            G4double dx = x/2;
            auto box = dynamic_cast<G4Box*> (tmp_sl);
            box->SetXHalfLength(dx);
        }
    }
    if (command == fBoxYCmd)
    {
        // Create a box with the given dimensions
        G4double x = fBoxYCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            G4double dx = x/2;
            auto box = dynamic_cast<G4Box*> (tmp_sl);
            box->SetYHalfLength(dx);
        }
    }
    if (command == fBoxZCmd)
    {
        // Create a box with the given dimensions
        G4double x = fBoxZCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        if (tmp_sl) {
            G4double dx = x/2;
            auto box = dynamic_cast<G4Box*> (tmp_sl);
            box->SetZHalfLength(dx);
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