#include "Firework.hpp"

using namespace Flux;

bool Firework::update(real t){
    /*Update firework duration, returns true if firework reached threshold*/
    integrate(t); // physical state updating
    age -= t;
    return (age > 0);
}
