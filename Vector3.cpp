#include "Vector3.hpp"
using namespace Flux;

/* ==CONSTRUCTORS== */
Vector3::Vector3(): x(0), y(0), z(0) {}
Vector3::Vector3(real x, real y, real z): x(x), y(y), z(z) {}

/* ==ADDITION SUBTRACTION== */
void Vector3::operator+=(Vector3& v){
    x += v.x; 
    y += v.y; 
    z += v.z;
}
void Vector3::operator-=(Vector3& v){
    x -= v.x; 
    y -= v.y; 
    z -= v.z;
}
Vector3 Vector3::operator+(Vector3& v){
    return Vector3(x+v.x, y+v.y, z+v.z);    
}
Vector3 Vector3::operator-(Vector3& v){
    return Vector3(x+v.x, y+v.y, z+v.z);
}
/* ==SCALAR VECTOR==*/
void Vector3::operator*=(real k){
    x *= k; 
    y *= k; 
    z *= k;
}
void Vector3::addScaledVector(Vector3& v, real k){
    x += v.x*k;
    y += v.y*k;
    z += v.z*k;
}
Vector3 Vector3::operator*(real k){
    return Vector3(x*k, y*k, z*k);
}
/* ==ELEMENT-WISE PRODUCT == */
void Vector3::componentProductUpdate(Vector3& v){
    x *= v.x;
    y *= v.y;
    z *= v.z;
}
Vector3 Vector3::componentProduct(Vector3& v){
    return Vector3(x*v.x, y*v.y, z*v.z);
}
/* ==DOT PRODUCT== */
real Vector3::operator*(Vector3& v){
    return ( x*v.x + y*v.y + z*v.z );
}
/* ==CROSS PRODUCT== */
Vector3 Vector3::operator%(Vector3& v){
    return Vector3( y*v.z - z*v.y,
                    z*v.x - v.z*x,
                    y*v.z - z*v.y);
}
void Vector3::operator%=(Vector3& v){
    x = y*v.z - z*v.y;
    y = z*v.x - v.z*x;
    z = x*v.y - y*v.x;
}
void Vector3::clear(){
    x=0; y=0; z=0;
}