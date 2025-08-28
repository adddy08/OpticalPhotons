#include "event.hh"
#include "G4AnalysisManager.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"
#include <iostream>

MyEventAction::MyEventAction(MyRunAction* runAction)
    : fRunAction(runAction), fEdep(0.), fMaxEdepCell(0.), fOpticalPhotonCount(0)
{}

MyEventAction::~MyEventAction() {}

void MyEventAction::BeginOfEventAction(const G4Event*)
{
    fEdep = 0.;
    fMaxEdepCell = 0.;
    fOpticalPhotonCount = 0;
}

void MyEventAction::EndOfEventAction(const G4Event* event)
{
    G4AnalysisManager* man = G4AnalysisManager::Instance();

    // (print lines)
    G4int evtID = event->GetEventID();
    G4cout << "---- End of Event: " << evtID << G4endl;
    G4cout << "     TotalEnergy       = " << fEdep / keV << " keV" << G4endl;
    G4cout << "     MaxEnergyPerCell  = " << fMaxEdepCell / keV << " keV" << G4endl;
    G4cout << "     OpticalPhotonsAbsorbed = " << fOpticalPhotonCount << G4endl;

   
    man->FillNtupleDColumn(0, fEdep);               // total Energy
    man->FillNtupleDColumn(1, fMaxEdepCell);        // max energy per cell
    man->FillNtupleIColumn(2, fOpticalPhotonCount); // opticalphocount
    man->AddNtupleRow();
}

void MyEventAction::AddEdep(G4double edep)
{
    fEdep += edep;
}

void MyEventAction::SetMaxEnergyCell(G4double maxE)
{
    fMaxEdepCell = maxE;
}

void MyEventAction::SetOpticalPhotonCount(G4int count)
{
    fOpticalPhotonCount = count;
}

