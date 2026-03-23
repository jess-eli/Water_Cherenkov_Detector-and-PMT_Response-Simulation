#include "PMTHit.hh"
#include "G4UnitsTable.hh" 
#include "G4ios.hh"
#include <iomanip>          

namespace PMTHit 
{

G4ThreadLocal G4Allocator<PMTHit>* PMTHitAllocator = nullptr;

G4bool PMTHit::operator==(const PMTHit& right) const
{ 
  return (fPhotonEnergy == right.fPhotonEnergy);
}

void PMTHit::Print()
{
  G4cout << "Fotón detectado con energía: "
         << std::setw(7) << G4BestUnit(fPhotonEnergy, "Energy")
         << G4endl;
}

}
