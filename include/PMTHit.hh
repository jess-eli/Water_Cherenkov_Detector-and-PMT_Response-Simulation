#ifndef PMTHit_h
#define PMTHit_h 

#include "G4Allocator.hh" 
#include "G4THitsCollection.hh" 
#include "G4Threading.hh"
#include "G4ThreeVector.hh"
#include "G4VHit.hh" 
#include "globals.hh" 

namespace PMTHit
{

class PMTHit : public G4VHit 
{
  public: 
    PMTHit() = default; 
    PMTHit(const PMTHit&) = default; 
    ~PMTHit() override = default;

    PMTHit& operator=(const PMTHit&) = default;
    G4bool operator==(const PMTHit&) const;

    inline void* operator new(size_t);
    inline void operator delete(void*);

    void Draw() override {}
    void Print() override;

    void SetHit(G4double energy, const G4ThreeVector& momentum); 

    G4double GetPhotonEnergy() const; 
    G4ThreeVector GetMomentum() const; 

    inline void   SetTime(G4double t) { fTime = t; }
    inline G4double GetTime() const    { return fTime; }

  private:
    G4double fPhotonEnergy = 0.;  
    G4ThreeVector fMomentum = G4ThreeVector(0., 0., 0.); 
    G4double fTime{0.};
};

using PMTHitsCollection = G4THitsCollection<PMTHit>;
extern G4ThreadLocal G4Allocator<PMTHit>* PMTHitAllocator;


inline void* PMTHit::operator new(size_t)
{
  if (!PMTHitAllocator) { 
    PMTHitAllocator = new G4Allocator<PMTHit>;
  }
  void* hit;
  hit = (void*)PMTHitAllocator->MallocSingle();
  return hit;
}

inline void PMTHit::operator delete(void* hit)
{
  if (!PMTHitAllocator) {
    PMTHitAllocator = new G4Allocator<PMTHit>;
  }
  PMTHitAllocator->FreeSingle((PMTHit*)hit);
}

inline void PMTHit::SetHit(G4double energy, const G4ThreeVector& momentum)
{
  fPhotonEnergy = energy;
  fMomentum = momentum;
}


inline G4double PMTHit::GetPhotonEnergy() const
{
  return fPhotonEnergy;
}

inline G4ThreeVector PMTHit::GetMomentum() const
{
  return fMomentum;
}


}  


#endif
