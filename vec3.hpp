//
// Programming Assignment #3 CPSC4050/6050
//
//
/***************************************************************************/

#ifndef VEC3_H
#define VEC3_H

// used to organize information
// about object coordinates
struct vec3
{
    float x;
    float y;
    float z;
    vec3(float aX, float aY, float aZ): x{aX}, y{aY}, z{aZ} {}
};

#endif
