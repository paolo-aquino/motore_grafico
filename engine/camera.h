 

#pragma once


class ENG_API Camera : public Eng::Node
{
//////////
public: // / 
//////////

    Camera(std::string name);
    ~Camera();
    glm::mat4 getInverseCameraMat();

    void setUserTransform(float x, float y, float z, float rx, float ry, float rz);
    void static test();
};