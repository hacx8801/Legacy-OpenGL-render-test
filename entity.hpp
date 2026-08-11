//
// Programming Assignment #3 CPSC4050/6050
//
//
/***************************************************************************/

#ifndef ENTITY_H
#define ENTITY_H

#include <vector>
#include "vec3.hpp"

class entity
{
    protected:
    // origin of the entity's frame
    // described in world coordinates 
    vec3 wcOrigin{10.0, 0.0, 0.0};
    // x-axis basis described in WC
    vec3 wcX{1.0, 0.0, 0.0};
    // y-axis basis described in WC
    vec3 wcY{0.0, 1.0, 0.0};
    // z-axis basis described in WC
    vec3 wcZ{0.0, 0.0, 1.0};

    public:

    const vec3& getWcOrigin()
    {
        //std::cout << wcOrigin.x << " " << wcOrigin.y << " " <<wcOrigin.z << " " <<std::endl;
        return wcOrigin;
    }

    const vec3& getWcX()
    {
        return wcX;
    }

    const vec3& getWcY()
    {
        return wcY;
    }

    const vec3& getWcZ()
    {
        return wcZ;
    }

    void getObjTransform(float* arr)
    {
        arr[0] = getWcX().x;
        arr[1] = getWcX().y;
        arr[2] = getWcX().z;
        arr[3] = 0;
        arr[4] = getWcY().x;
        arr[5] = getWcY().y;
        arr[6] = getWcY().z;
        arr[7] = 0;
        arr[8] = getWcZ().x;
        arr[9] = getWcZ().y;
        arr[10] = getWcZ().z;
        arr[11] = 0;
        arr[12] = getWcOrigin().x;
        arr[13] = getWcOrigin().y;
        arr[14] = getWcOrigin().z;
        arr[15] = 1;
    }
};

#endif
