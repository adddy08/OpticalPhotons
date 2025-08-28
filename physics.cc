#include "physics.hh"
#include "G4PhysListFactory.hh"
#include "G4OpticalPhysics.hh"
#include "G4SystemOfUnits.hh"
#include "G4VModularPhysicsList.hh"

MyPhysicsList::MyPhysicsList()
: G4VModularPhysicsList()
{
    G4PhysListFactory factory;
    G4VModularPhysicsList* baseList = factory.GetReferencePhysList("FTFP_BERT_EMZ");

    for (G4int i=0;; ++i) {
        const G4VPhysicsConstructor* physics = baseList->GetPhysics(i);
        if(!physics) break;
        RegisterPhysics(const_cast<G4VPhysicsConstructor*>(physics));
    }

    auto opticalPhysics = new G4OpticalPhysics();
    opticalPhysics->SetVerboseLevel(1); // optional
    RegisterPhysics(opticalPhysics);

    G4cout << "[Physics] FTFP_BERT_EMZ + OpticalPhysics loaded\n";
}

MyPhysicsList::~MyPhysicsList() {}

void MyPhysicsList::ConstructParticle() { G4VModularPhysicsList::ConstructParticle(); }
void MyPhysicsList::ConstructProcess()  { G4VModularPhysicsList::ConstructProcess(); }
void MyPhysicsList::SetCuts() 
{
    SetCutValue(0.1*mm, "gamma");
    SetCutValue(0.1*mm, "e-");
    SetCutValue(0.1*mm, "e+");
    G4cout << "[Cuts] Applied: 0.1 mm for gamma, e-, e+\n";
}

