#include "construction.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4Material.hh"
#include "G4MaterialPropertiesTable.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"

MyDetectorConstruction::MyDetectorConstruction() {}
MyDetectorConstruction::~MyDetectorConstruction() {}

G4VPhysicalVolume* MyDetectorConstruction::Construct()
{
    G4NistManager* nist = G4NistManager::Instance();

    // ===== World =====
    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");
    G4Box* solidWorld = new G4Box("solidWorld", 50*cm, 50*cm, 50*cm);
    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume* physWorld = new G4PVPlacement(nullptr, G4ThreeVector(),
                                                     logicWorld, "physWorld",
                                                     nullptr, false, 0, true);

   
    G4Material* lyso = new G4Material("LYSO", 7.1*g/cm3, 4);
    lyso->AddElement(nist->FindOrBuildElement("Lu"), 71.43*perCent);
    lyso->AddElement(nist->FindOrBuildElement("Y"), 4.03*perCent);
    lyso->AddElement(nist->FindOrBuildElement("Si"), 6.37*perCent);
    lyso->AddElement(nist->FindOrBuildElement("O"), 18.14*perCent);

    
    std::vector<G4double> phEnergy = {2.0*eV, 2.5*eV, 3.0*eV, 3.5*eV};
    std::vector<G4double> rindex = {1.82, 1.82, 1.82, 1.82};
    std::vector<G4double> abslen = {30*cm, 30*cm, 30*cm, 30*cm};
    std::vector<G4double> fastComp = {0.0, 0.7, 0.3, 0.0};

    G4MaterialPropertiesTable* mpt = new G4MaterialPropertiesTable();
    mpt->AddProperty("RINDEX", phEnergy, rindex, true);
    mpt->AddProperty("ABSLENGTH", phEnergy, abslen, true);
    mpt->AddProperty("FASTCOMPONENT", phEnergy, fastComp, true);

    mpt->AddConstProperty("SCINTILLATIONYIELD", 32000.0/MeV, true);
    mpt->AddConstProperty("RESOLUTIONSCALE", 1.0, true);
    mpt->AddConstProperty("FASTTIMECONSTANT", 40.0*ns, true);
    mpt->AddConstProperty("SCINTILLATIONRISETIME", 0.0*ns, true);

    lyso->SetMaterialPropertiesTable(mpt);

  
    G4double pixelHalfX = 1.5*cm;
    G4double pixelHalfY = 1.5*cm;
    G4double pixelHalfZ = 2.5*cm;
    G4Box* pixelSolid = new G4Box("solidPixel", pixelHalfX, pixelHalfY, pixelHalfZ);
    logicPixel = new G4LogicalVolume(pixelSolid, lyso, "logicPixel");

    G4VisAttributes* vis = new G4VisAttributes(G4Colour::Red());
    vis->SetVisibility(true);
    logicPixel->SetVisAttributes(vis);

    
    G4double spacing = 3.0*cm;
    for (G4int i = 0; i < 10; ++i)
    {
        for (G4int j = 0; j < 10; ++j)
        {
            G4double x = (i - 4.5) * spacing;
            G4double y = (j - 4.5) * spacing;
            G4double z = 0.0;
            std::string pvName = "physPixel_" + std::to_string(i) + "_" + std::to_string(j);
            new G4PVPlacement(nullptr, G4ThreeVector(x, y, z),
                              logicPixel, pvName.c_str(),
                              logicWorld, false, i*10+j, true);
        }
    }

    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    G4SDManager* sdman = G4SDManager::GetSDMpointer();
    MySensitiveDetector* sensDet = new MySensitiveDetector("SensitiveDetector");
    sdman->AddNewDetector(sensDet);

    if(!logicPixel) G4Exception("logicPixel_NULL","",FatalException,"logicPixel is NULL");
    logicPixel->SetSensitiveDetector(sensDet);
}

G4LogicalVolume* MyDetectorConstruction::GetScoringVolume() const
{
    return logicPixel;
}


