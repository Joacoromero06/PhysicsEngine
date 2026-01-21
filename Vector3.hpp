#include <Precision.hpp>

namespace Flux
{
    class Vector3{
    public:
        real x,y,z;
    private:
        real padding;
    public:
        // Constructor
        Vector3();
        Vector3(real, real, real);     

        // Addition and Subtraction
        void operator+=(Vector3&);
        Vector3 operator+(Vector3&);
        void operator-=(Vector3&);
        Vector3 operator-(Vector3&);

        // Scalar product
        void operator*=(real);
        Vector3 operator*(real);
        void addScaledVector(Vector3&, real);

        // Element-wise product
        void componentProductUpdate(Vector3&);
        Vector3 componentProduct(Vector3&);

        // Dot product
        real operator*(Vector3& v);

        // Cross product
        void operator%=(Vector3&);
        Vector3 operator%(Vector3&);

        // Useful
        void clear();
    };
} // namespace Flux

//        
    