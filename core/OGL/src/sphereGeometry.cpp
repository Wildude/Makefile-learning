#include <sphereGeometry.hpp>
GeoSphere::GeoSphere(float radius , int radiusSegments , int heightSegments ):
GeoEllipsoid(2 * radius, 2 * radius, 2 * radius, radiusSegments, heightSegments){}