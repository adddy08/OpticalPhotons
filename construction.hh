#ifndef CONSTRUCTION_HH
#define CONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"

#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

// Visualization
#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4Box.hh"
#include "G4SystemOfUnits.hh"

#include "detector.hh" // your sensitive detector class

class MyDetectorConstruction : public G4VUserDetectorConstruction
{
public:
    MyDetectorConstruction();
    virtual ~MyDetectorConstruction();

    virtual G4VPhysicalVolume* Construct() override;

    // Only declaration; definition will be in construction.cc
    virtual void ConstructSDandField() override;
    G4LogicalVolume* GetScoringVolume() const;

private:
    G4LogicalVolume* logicPixel = nullptr;      
};

#endif

