/**
* @file		Camera.h
* @brief		Declaration of the Camera class for managing camera nodes and transformations in the graphics engine.
*
* @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
* @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
*/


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