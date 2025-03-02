
#include "MCPEllipsoidMessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UImanager.hh"
#include "G4UIdirectory.hh"
#include "G4Ellipsoid.hh"

#include "MCPGeoListManager.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"

MCPEllipsoidMessenger::MCPEllipsoidMessenger(G4String name, MCPGeoListManager* listManager) : MCPGeoBaseMessenger(name, listManager)
{
    // Create /MCP/Box directory
    fRotMatrix = new G4RotationMatrix();
    std::cout << "MCPEllipsoidMessenger Created\n Name is: "<< name << std::endl;

    G4String dir = GetDirectoryName()+"geometry/";
    G4String cmdName;

    cmdName = dir+"setXLength";
    EllipsoHalfxCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    EllipsoHalfxCmd->SetGuidance("Set half x length of the ellipsoid");
    EllipsoHalfxCmd->SetParameterName("Halfx", false);
    EllipsoHalfxCmd->SetRange("Halfx>=0.");
    EllipsoHalfxCmd->SetUnitCategory("Length");

    cmdName = dir+"setYLength";
    EllipsoHalfyCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    EllipsoHalfyCmd->SetGuidance("Set half y length of the ellipsoid");
    EllipsoHalfyCmd->SetParameterName("Halfy", false);
    EllipsoHalfyCmd->SetRange("Halfy>=0.");
    EllipsoHalfyCmd->SetUnitCategory("Length");

    cmdName = dir+"setZLength";
    EllipsoHalfzCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    EllipsoHalfzCmd->SetGuidance("Set half z length of the ellipsoid");
    EllipsoHalfzCmd->SetParameterName("Halfz", false);
    EllipsoHalfzCmd->SetRange("Halfz>=0.");
    EllipsoHalfzCmd->SetUnitCategory("Length");

    cmdName = dir+"setZBottomCut";
    EllipsoBottomCutzCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    EllipsoBottomCutzCmd->SetGuidance("Set position of the bottom cut, 0 if no cut");
    EllipsoBottomCutzCmd->SetParameterName("BottomCutz", false);
    EllipsoBottomCutzCmd->SetUnitCategory("Length");

    cmdName = dir+"setZTopCut";
    EllipsoTopCutzCmd = new G4UIcmdWithADoubleAndUnit(cmdName.c_str(), this);
    EllipsoTopCutzCmd->SetGuidance("Set position of the bottom cut, 0 if no cut");
    EllipsoTopCutzCmd->SetParameterName("TopCutz", false);
    EllipsoTopCutzCmd->SetUnitCategory("Length");

}

MCPEllipsoidMessenger::~MCPEllipsoidMessenger()
{
    // Delete /MCP/Box directory and its commands
        delete EllipsoHalfxCmd;
        delete EllipsoHalfyCmd;
        delete EllipsoHalfzCmd;
        delete EllipsoBottomCutzCmd;
        delete EllipsoTopCutzCmd;
}

double * MCPEllipsoidMessenger::GetEllipsoidOriginalParams()
{
    double* params = new double[5];
    auto tmp_sl = fListManager->GetSolid(mName);
    if (tmp_sl) {
        auto tmp_trap = dynamic_cast<G4Ellipsoid*> (tmp_sl);
        params[0] = tmp_trap->GetDx();
        params[1] = tmp_trap->GetDy(); 
        params[2] = tmp_trap->GetDz(); 
        params[3] = tmp_trap->GetZBottomCut(); 
        params[4] = tmp_trap->GetZTopCut(); 
        return params;
    }
    return nullptr;

}

void MCPEllipsoidMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    std::cout << "MCPEllipsoidMessenger::SetNewValue is called\n";
    if(command == pCreateGeoCmd)    
    {
        InsertChildGeo(command, newValue);
    }
    if(command == pInsertGeoCmd)
    {
        CreateChildGeo(command, newValue);
    }

    if(command==EllipsoHalfxCmd)
    {
        G4double x =EllipsoHalfxCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetEllipsoidOriginalParams();
        if (tmp_sl&& params) {
            auto box = dynamic_cast<G4Ellipsoid*> (tmp_sl);
            box->SetSemiAxis(x/2.0, params[1], params[2]);
        }

    }
    if(command==EllipsoHalfyCmd)
    {
        G4double y =EllipsoHalfyCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetEllipsoidOriginalParams();
        if (tmp_sl&& params) {
            auto box = dynamic_cast<G4Ellipsoid*> (tmp_sl);
            box->SetSemiAxis(params[0], y/2.0, params[2]);
        }
            

    }
    if(command==EllipsoHalfzCmd)
    {
        G4double z =EllipsoHalfzCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetEllipsoidOriginalParams();
        if (tmp_sl&& params) {  
            auto box = dynamic_cast<G4Ellipsoid*> (tmp_sl);
            box->SetSemiAxis(params[0], params[1], z/2.0);
        }
    }
    if(command==EllipsoBottomCutzCmd)
    {
        G4double z1 =EllipsoBottomCutzCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetEllipsoidOriginalParams();
        if (tmp_sl&& params) {  
            auto box = dynamic_cast<G4Ellipsoid*> (tmp_sl);
            box->SetZCuts(z1, params[4]);
        }

    }
    if(command==EllipsoTopCutzCmd)
    {
        G4double z1 =EllipsoTopCutzCmd->GetNewDoubleValue(newValue);
        auto tmp_sl = fListManager->GetSolid(mName);
        double* params = GetEllipsoidOriginalParams();
        if (tmp_sl&& params) {  
            auto box = dynamic_cast<G4Ellipsoid*> (tmp_sl);
            box->SetZCuts(params[3], z1);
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
