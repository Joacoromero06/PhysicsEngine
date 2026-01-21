#include "Particle.hpp"
#include <assert.h>
#include <cmath> // for pow

using namespace Flux;

void Particle::integrate(real duration){
    // skip integrate if mass infinite || duration is 0
    if(inverseMass <= 0.0f || duration <= 0.0f ) return;

    //update linear position
    // p' = p + tv
    p.addScaledVector(v, duration);

    // Calculate resulting acceleration from forces
    // a' = a + (F / m)
    Vector3 a_prime = a;
    a_prime.addScaledVector(forceAccum, inverseMass);

    // Apply drag
    // v' = v * d^t
    v *= std::pow(damping, duration);

    // Clear forces for the next frame
    forceAccum.clear();
}
