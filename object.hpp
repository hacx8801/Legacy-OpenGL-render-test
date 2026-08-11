//
// Programming Assignment #3 CPSC4050/6050
//
//
/***************************************************************************/

#ifndef SHAPE_H
#define SHAPE_H

#include <vector>
#include "vec3.hpp"
#include "entity.hpp"

class object: public entity 
{
    // return entity vertices as a list
    virtual const std::vector<vec3> getVertexList() = 0;
};

#endif
