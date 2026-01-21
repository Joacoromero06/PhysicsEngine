#ifndef FLUX_FIREWORK_HPP
#define FLUX_FIREWORK

#include "Particle.hpp"
namespace Flux
{
    class Firework : public Particle{
    public:
        unsigned int type; // Determine firework rules
        real age; // Determines when detonates, decrease gradually
        
        // True if still alive, false if has to detonate
        bool update(real duration); 
    };

    struct FireworkRule{
        unsigned int type;
        real minAge, maxAge;
        Vector3 minVelocity, maxVelocity;
        real damping;

        // what do after detonation
        struct Payload{
            unsigned int type; // type of minifireworks
            unsigned int count; // n° of mini fireforks appear
        };
        struct Payload* payload;
    };
    

} // namespace Flux

#endif FLUX_FIREWORK_HPP