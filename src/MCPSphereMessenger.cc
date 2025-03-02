#include "MCPSphereMessenger.hh"
#include "MCPGeoListManager.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UImanager.hh"
#include "G4UIdirectory.hh"
#include "G4Sphere.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"

MCPSphereMessenger::MCPSphereMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Sphere directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPSphereMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName() + "geometry/";
    G4String cmdName = dir + "setRmin"; 

    SphereRminCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    SphereRminCmd->SetGuidance("Set internal radius of the sphere (0 for full sphere).");
    SphereRminCmd->SetParameterName("Rmin",false);
    SphereRminCmd->SetRange("Rmin>=0.");
    SphereRminCmd->SetUnitCategory("Length");

    cmdName = dir+"setRmax";
    SphereRmaxCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    SphereRmaxCmd->SetGuidance("Set external radius of the sphere.");
    SphereRmaxCmd->SetParameterName("Rmax",false);
    SphereRmaxCmd->SetRange("Rmax>0.");
    SphereRmaxCmd->SetUnitCategory("Length");

    cmdName = dir+"setPhiStart";
    SphereSPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    SphereSPhiCmd->SetGuidance("Set start phi angle.");
    SphereSPhiCmd->SetParameterName("PhiStart",false);
    SphereSPhiCmd->SetUnitCategory("Angle");

    cmdName = dir+"setDeltaPhi";
    SphereDPhiCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    SphereDPhiCmd->SetGuidance("Set phi angular span (2PI for full sphere).");
    SphereDPhiCmd->SetParameterName("DeltaPhi",false);
    SphereDPhiCmd->SetUnitCategory("Angle");

    cmdName = dir+"setThetaStart";
    SphereSThetaCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    SphereSThetaCmd->SetGuidance("Set start theta angle.");
    SphereSThetaCmd->SetParameterName("ThetaStart",false);
    SphereSThetaCmd->SetUnitCategory("Angle");

    cmdName = dir+"setDeltaTheta";
    SphereDThetaCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(),this);
    SphereDThetaCmd->SetGuidance("Set theta angular span (2PI for full sphere).");
    SphereDThetaCmd->SetParameterName("DeltaTheta",false);
    SphereDThetaCmd->SetUnitCategory("Angle");

}

MCPSphereMessenger::~MCPSphereMessenger()
{
    delete SphereRminCmd;
    delete SphereRmaxCmd;
    delete SphereSPhiCmd;
    delete SphereDPhiCmd;
    delete SphereSThetaCmd;
    delete SphereDThetaCmd;
    // Delete /MCP/Sphere directory and its commands
}

void MCPSphereMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }

    if( command == SphereRminCmd )
    { 
        auto sl = fListManager->GetSolid(mName);
        if (sl) {
            auto box = dynamic_cast<G4Sphere*> (sl);
            box->SetInnerRadius(SphereRminCmd->GetNewDoubleValue(newValue));
        }
    }
    if( command == SphereRmaxCmd )
    { 
        auto sl = fListManager->GetSolid(mName);
        if (sl) {
            auto box = dynamic_cast<G4Sphere*> (sl);
            box->SetOuterRadius(SphereRmaxCmd->GetNewDoubleValue(newValue));
        }
    }
    if( command == SphereSPhiCmd )
    {
        auto sl = fListManager->GetSolid(mName);
        if (sl) {
            auto box = dynamic_cast<G4Sphere*> (sl);
            box->SetStartPhiAngle(SphereSPhiCmd->GetNewDoubleValue(newValue));
        }
    }
    if( command == SphereDPhiCmd )
    {
        auto sl = fListManager->GetSolid(mName);
        if (sl) {
            auto box = dynamic_cast<G4Sphere*> (sl);
            box->SetDeltaPhiAngle(SphereDPhiCmd->GetNewDoubleValue(newValue));
        }
    }
    if( command == SphereSThetaCmd )
    {
        auto sl = fListManager->GetSolid(mName);
        if (sl) {
            auto box = dynamic_cast<G4Sphere*> (sl);
            box->SetStartThetaAngle(SphereSThetaCmd->GetNewDoubleValue(newValue));
        }
    }
    if( command == SphereDThetaCmd )
    {
        auto sl = fListManager->GetSolid(mName);
        if (sl) {
            auto box = dynamic_cast<G4Sphere*> (sl);
            box->SetDeltaThetaAngle(SphereDThetaCmd->GetNewDoubleValue(newValue));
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
            tmp_lv->SetMaterial(tmp_mat);
        else
            std::cout << "Material not found or logical volume not found\n";
            tmp_lv->SetMaterial(G4NistManager::Instance()->FindOrBuildMaterial("G4_AIR"));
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
            tmp_lv->SetMaterial(tmp_mat);
        }
        else
        {
            std::cout << "Material not found or logical volume not found\n";
            tmp_lv->SetMaterial(G4NistManager::Instance()->FindOrBuildMaterial("G4_AIR"));
        }
    }
}