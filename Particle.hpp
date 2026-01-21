#ifndef FLUX_PARTICLE_HPP
#define FLUX_PARTICLE_HPP

# include "Vector3.hpp"

namespace Flux
{
    class Particle{
    /*=============================ATTRIBUTTES=================================*/
    public:
        Vector3 p; // position 
        Vector3 v; // velocity
        Vector3 a; // acceleration (usually constant) - gravity
        
        /* Required to remove energy from system avoid numerically inestability */
        real damping;
    protected:
        real inverseMass;
        Vector3 forceAccum; // Accumulated force for a frame
    
    /*=============================METHODS===================================*/
    public:
        /* Calculate new position and velocity, based on NewtonLaws */
        void integrate(real duration);
        void setMass(real mass); // inverse automatically
        real getMass() const;
    };
} // namespace Flux

#endif