#include "MCPGeoBaseMessenger.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"

#include "G4Box.hh"
#include "G4Sphere.hh"
#include "G4Tubs.hh"
#include "G4CutTubs.hh"
#include "G4Cons.hh"
#include "G4Trap.hh"
#include "G4Ellipsoid.hh"
#include "G4Torus.hh"


#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4SystemOfUnits.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"

#include "MCPGeoListManager.hh"
#include "MCPBoxMessenger.hh"
#include "MCPSphereMessenger.hh"
#include "G4ThreeVector.hh"

MCPGeoBaseMessenger::MCPGeoBaseMessenger(G4String name, MCPGeoListManager* listManager,G4bool createDirectory)
: mName(name),
  mDirName(ComputeDirectoryName(name)),
  mChildGeoName(""),
  pDir(nullptr),
  fListManager(listManager)
{
    std::cout << "MCPGeoBaseMessenger constructor called\nname is: " << mName << std::endl;
    if(createDirectory)
    {
        pDir = new G4UIdirectory(mDirName);
        G4String name;
        name = "MCPGeo " + mName + " control.";
        pDir->SetGuidance(name);
    }
    pCreateGeoCmd = new G4UIcmdWithAString((mDirName+"daughter/name").c_str(),this);
    pInsertGeoCmd = new G4UIcmdWithAString((mDirName+"daughter/insert").c_str(),this);
    std::cout <<"Command: "<<mDirName+"daughter/name is created"   <<  std::endl;
    std::cout <<"Command: "<<mDirName+"daughter/insert is created" <<  std::endl;

    fPosCmd = new G4UIcmdWith3VectorAndUnit((GetDirectoryName()+"Transformation").c_str(), this);
    fPosCmd->SetGuidance("Create a box.");
    fPosCmd->SetParameterName("pos x", "pos y", "pos z", true);
    fPosCmd->SetDefaultValue(G4ThreeVector(0,0,0));
    fPosCmd->AvailableForStates(G4State_Idle);
    fRotCmd = new G4UIcmdWith3VectorAndUnit((GetDirectoryName()+"Rotation").c_str(), this);
    fRotCmd->SetGuidance("Create a box.");
    fRotCmd->SetParameterName("rot x", "rot y", "rot z", true);
    fRotCmd->SetDefaultValue(G4ThreeVector(0,0,0));
    fRotCmd->AvailableForStates(G4State_Idle);
    fMatCmd = new G4UIcmdWithAString((GetDirectoryName()+"Material").c_str(), this);
    fMatCmd->SetGuidance("Create a box.");
    fMatCmd->SetParameterName("material", true);
    fMatCmd->SetDefaultValue("G4_AIR");
    fMatCmd->AvailableForStates(G4State_Idle);
}
MCPGeoBaseMessenger::~MCPGeoBaseMessenger()
{
    if (pDir)
        delete pDir;
    delete pCreateGeoCmd;
    delete pInsertGeoCmd;
    delete fPosCmd;
    delete fRotCmd;
    delete fMatCmd;
}

void MCPGeoBaseMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    G4UImessenger::SetNewValue(command, newValue);
}

void MCPGeoBaseMessenger::InsertChildGeo(G4UIcommand* command, G4String newValue)
{
    if(command == pCreateGeoCmd)
    {
        fListManager->InsertAGeometry(newValue, mName);
        mChildGeoName = newValue;
        fListManager->VerboseGeometryList();
        fListManager->VerboseMessengerList();
        fListManager->VerboseSolidList();
    }
}

void MCPGeoBaseMessenger::CreateChildGeo(G4UIcommand* command, G4String newValue)
{
    if(command == pInsertGeoCmd)
    {
        if(newValue == "Box")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                // default Box size and material
                sl = new G4Box(mChildGeoName, 1*cm, 1*cm, 1*cm);
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                fListManager->InsertMessenger(new MCPBoxMessenger(mChildGeoName, fListManager));
                std::cout << "Box created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
        if(newValue == "Sphere")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                sl = new G4Sphere(mChildGeoName, 
                                    0*cm, 1*cm, 
                                    0, CLHEP::twopi, 
                                    0, CLHEP::pi);
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                fListManager->InsertMessenger(new MCPSphereMessenger(mChildGeoName, fListManager));
                std::cout << "Sphere created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
        if(newValue == "CutTubs")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                sl = new G4CutTubs(mChildGeoName, 
                                    1.0*cm,
                                    2.0*cm,
                                    0*degree,
                                    360*degree,
                                    2.0*cm,
                                    G4ThreeVector(0,0,-1),
                                    G4ThreeVector(0,0,1)
                                );
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                std::cout << "CutTubs created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
        if(newValue == "Cone")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                sl = new G4Cons(mChildGeoName,
                                0*cm, 1.0*cm,
                                0*cm, 2.0*cm,
                                1*cm,
                                0*degree, 360*degree
                            );
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                fListManager->InsertMessenger(new MCPSphereMessenger(mChildGeoName, fListManager));
                std::cout << "Cone created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
        if(newValue == "Trap")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                sl = new G4Trap(mChildGeoName,
                                1.0 * cm,
                                90.0 * deg, 180.0 * deg,
                                1.0 * cm, 1.0 * cm, 1.0 * cm,
                                30.0*deg,
                                1.0 * cm, 1.0 * cm, 1.0 * cm,
                                30.0*deg);
                // Construct function parameters list:
                // G4Trap( const G4String& pName,
                //               G4double pDz,
                //               G4double pTheta, G4double pPhi,
                //               G4double pDy1, G4double pDx1, G4double pDx2,
                //               G4double pAlp1,
                //               G4double pDy2, G4double pDx3, G4double pDx4,
                //               G4double pAlp2 );
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                fListManager->InsertMessenger(new MCPSphereMessenger(mChildGeoName, fListManager));
                std::cout << "Cone created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
        if(newValue == "Ellispoid")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                sl = new G4Ellipsoid(mChildGeoName,
                                    1.0*cm,
                                    1.0*cm, 
                                    1.0*cm, 
                                    1.0*cm, 
                                    1.0*cm
                                );
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                fListManager->InsertMessenger(new MCPSphereMessenger(mChildGeoName, fListManager));
                std::cout << "Cone created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
        if(newValue == "Torus")
        {
            if (mChildGeoName != ""){
                auto man = G4NistManager::Instance();
                sl = new G4Torus(mChildGeoName,
                                    1.0*cm,
                                    2.0*cm, 
                                    2.0*cm, 
                                    0.0*degree, 
                                    180.0*degree
                                );
                lv = new G4LogicalVolume(sl, man->FindOrBuildMaterial("G4_Galactic"), mChildGeoName);
                auto motherlv = fListManager->GetLogical(mName);
                pv = new G4PVPlacement(0, G4ThreeVector(), lv, mChildGeoName, motherlv, false, 0, true);
                fListManager->InsertSolid(sl);
                fListManager->InsertLogical(lv);
                fListManager->InsertPlacement(pv);
                fListManager->InsertMessenger(new MCPSphereMessenger(mChildGeoName, fListManager));
                std::cout << "Cone created" << std::endl;
                fListManager->VerboseGeometryList();
                fListManager->VerboseMessengerList();
                fListManager->VerboseSolidList();
            }
        }
    }
}

void MCPGeoBaseMessenger::SetDirectoryGuidance(const G4String& guidance)
{
  GetDirectory()->SetGuidance(guidance);
}