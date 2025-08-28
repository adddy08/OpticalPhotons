#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "globals.hh"


class MyRunAction;

class MyEventAction : public G4UserEventAction
{
public:
    MyEventAction(MyRunAction* runAction);  
    virtual ~MyEventAction();              

    virtual void BeginOfEventAction(const G4Event*) override;
    virtual void EndOfEventAction(const G4Event*) override;

    
    void AddEdep(G4double edep);                
    void SetMaxEnergyCell(G4double maxE);      
    void SetOpticalPhotonCount(G4int count);     

private:
    MyRunAction* fRunAction;        

    G4double fEdep;               
    G4double fMaxEdepCell;         
    G4int    fOpticalPhotonCount;  
};

#endif

