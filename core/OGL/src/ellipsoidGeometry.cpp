#include <ellipsoidGeometry.hpp>
GeoEllipsoid::GeoEllipsoid(float width , float height , float depth , int radiusSegments , int heightSegments ):
GeoSurface(
    Ellipsoid(width / 2, height/2, depth/2), 
    0, 2 * BASIC_PI, radiusSegments, 
    -BASIC_PI/2, BASIC_PI/2, heightSegments
){}