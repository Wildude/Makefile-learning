#include <ellipsoidSurface.hpp>
vflt ellipsoid(float u, float v){
    return vflt({
        (float)sin(u) * (float)cos(v), // width/2 * 
        (float)sin(v), // height/2 * 
        (float)cos(u) * (float)cos(v) // depth/2 * 
    });
}
Ellipsoid::Ellipsoid(float x , float y , float z ): Surface(ellipsoid), a(x), b(y), c(z) {}
vflt Ellipsoid::apply(float u, float v) const { 
    vflt result = function.apply(u, v);
    result[0] *= a;
    result[1] *= b;
    result[2] *= c;
    return result;
}