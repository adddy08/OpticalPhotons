#include "detector.hh"
#include "event.hh"
#include "G4EventManager.hh"
#include "G4Track.hh"
#include "G4TouchableHandle.hh"
#include "G4ParticleDefinition.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"

MySensitiveDetector::MySensitiveDetector(const G4String& name)
    : G4VSensitiveDetector(name)
{}

MySensitiveDetector::~MySensitiveDetector() {}

void MySensitiveDetector::Initialize(G4HCofThisEvent*)
{
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            energyDeposit[i][j] = 0.0;  
    opticalPhotonCount = 0; 
}

G4bool MySensitiveDetector::ProcessHits(G4Step* aStep, G4TouchableHistory*)
{
    G4Track* track = aStep->GetTrack();
    const G4ParticleDefinition* particle = track->GetDefinition();


    if (particle->GetParticleName() == "opticalphoton")
    {
        if (track->GetTrackStatus() == fStopAndKill)
        {
            ++opticalPhotonCount;
            
        }
        return true;
    }

   
    G4double edep = aStep->GetTotalEnergyDeposit();
    if (edep == 0.) return false;

    const G4TouchableHandle touchable = aStep->GetPreStepPoint()->GetTouchableHandle();
    G4int copyNo = touchable->GetCopyNumber();   
    G4int copyNoX = copyNo / 10;
    G4int copyNoY = copyNo % 10;


    if (copyNoX >= 0 && copyNoX < 10 && copyNoY >= 0 && copyNoY < 10)
    {
        energyDeposit[copyNoX][copyNoY] += edep;
    }

    return true;
}

void MySensitiveDetector::EndOfEvent(G4HCofThisEvent*)
{
    G4double totalEnergy = 0.;
    G4double maxCellEnergy = 0.;

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            totalEnergy += energyDeposit[i][j];
            if (energyDeposit[i][j] > maxCellEnergy)
                maxCellEnergy = energyDeposit[i][j];
        }
    }

  
    MyEventAction* eventAction = static_cast<MyEventAction*>(
        G4EventManager::GetEventManager()->GetUserEventAction());

    if (eventAction)
    {
        eventAction->AddEdep(totalEnergy);
        eventAction->SetMaxEnergyCell(maxCellEnergy);
        eventAction->SetOpticalPhotonCount(opticalPhotonCount);
    }
}


