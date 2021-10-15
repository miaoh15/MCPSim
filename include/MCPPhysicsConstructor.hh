#ifndef MCPPhysicsConstructor_h
#define MCPPhysicsConstructor_h 1

#include "G4VPhysicsConstructor.hh"
#include "globals.hh"

class MCPPhysicsConstructor : public G4VPhysicsConstructor{
    public:
        MCPPhysicsConstructor();
        ~MCPPhysicsConstructor();
    
    protected:
        virtual void ConstructParticle();
        virtual void ConstructProcess();
};

#endif