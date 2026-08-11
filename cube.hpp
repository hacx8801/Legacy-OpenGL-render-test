//
// Programming Assignment #3 CPSC4050/6050
//
//
/***************************************************************************/

#ifndef CUBE_H
#define CUBE_H

#include "object.hpp"
#include "vec3.hpp"

class cube: public object
{
    private:
    // a cube has 8 vertices
    const int NUM_VERTICES = 8;
    // object-space dimension.
    float length;   
    // organize the vertices from left-to right, top-to-bottom, front-to-back.
    std::vector<vec3> vertices;
    std::vector<vec3> triangulated;

    public:
    cube(float aLength, vec3 aWcX, vec3 aWcY, vec3 aWcZ, vec3 aWcOrigin): length{aLength} 
    {
        this->wcX=aWcX;
        this->wcY=aWcY;
        this->wcZ=aWcZ;
        this->wcOrigin=aWcOrigin;
        // use the length to determine the vertices of a cube
        // of length^3 volume with its center at the origin (of its frame)

        // front-top-left vertex
        vertices.push_back(vec3(-length/2, length/2, length/2));

        // front-top-right vertex
        vertices.push_back(vec3(length/2, length/2, length/2));

        // front-bottom-left vertex
        vertices.push_back(vec3(-length/2, -length/2, length/2));

        // front-bottom-right vertex
        vertices.push_back(vec3(length/2, -length/2, length/2));
        
        // back-top-left vertex
        vertices.push_back(vec3(-length/2, length/2, -length/2));

        // back-top-right vertex
        vertices.push_back(vec3(length/2, length/2, -length/2));

        // back-bottom-left vertex
        vertices.push_back(vec3(-length/2, -length/2, -length/2));

        // back-bottom-right vertex
        vertices.push_back(vec3(length/2, -length/2, -length/2));

        // prepare rendering geometry
        genVertexList();
    }

    // use the four vertices of the cube to break each face down into triangles
    // we then pass these triangles to the OpenGL pipeline to rasterize
    void genVertexList()
    {
        // front face
        triangulated.push_back(vertices.at(0));
        triangulated.push_back(vertices.at(1));
        triangulated.push_back(vertices.at(2));

        triangulated.push_back(vertices.at(1));
        triangulated.push_back(vertices.at(2));
        triangulated.push_back(vertices.at(3));

        // bottom face
        triangulated.push_back(vertices.at(2));
        triangulated.push_back(vertices.at(3));
        triangulated.push_back(vertices.at(6));

        triangulated.push_back(vertices.at(3));
        triangulated.push_back(vertices.at(6));
        triangulated.push_back(vertices.at(7));

        // left face
        triangulated.push_back(vertices.at(0));
        triangulated.push_back(vertices.at(2));
        triangulated.push_back(vertices.at(4));

        triangulated.push_back(vertices.at(2));
        triangulated.push_back(vertices.at(4));
        triangulated.push_back(vertices.at(6));

        // right face
        triangulated.push_back(vertices.at(3));
        triangulated.push_back(vertices.at(1));
        triangulated.push_back(vertices.at(7));

        triangulated.push_back(vertices.at(1));
        triangulated.push_back(vertices.at(7));
        triangulated.push_back(vertices.at(5));

        // back face
        triangulated.push_back(vertices.at(6));
        triangulated.push_back(vertices.at(7));
        triangulated.push_back(vertices.at(4));

        triangulated.push_back(vertices.at(4));
        triangulated.push_back(vertices.at(7));
        triangulated.push_back(vertices.at(5));

        // top face
        triangulated.push_back(vertices.at(4));
        triangulated.push_back(vertices.at(5));
        triangulated.push_back(vertices.at(0));

        triangulated.push_back(vertices.at(0));
        triangulated.push_back(vertices.at(5));
        triangulated.push_back(vertices.at(1));

    }

    virtual const std::vector<vec3> getVertexList() override
    {
        return triangulated;
    }

};

#endif
