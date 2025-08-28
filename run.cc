#include "run.hh"
#include "G4AnalysisManager.hh"

MyRunAction::MyRunAction() {}

MyRunAction::~MyRunAction() {}

void MyRunAction::BeginOfRunAction(const G4Run*)
{
    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->OpenFile("E_5.root");

    man->CreateNtuple("E_Dep", "Energy Analysis");
    man->CreateNtupleDColumn("TotalEnergy");        
    man->CreateNtupleDColumn("MaxEnergyPerCell");  
    man->CreateNtupleIColumn("OpticalPhotonCount");  
    man->FinishNtuple();
}

void MyRunAction::EndOfRunAction(const G4Run*)
{
    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->Write();
    man->CloseFile();
}

