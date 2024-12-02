/**
 * @file        Object.cpp
 * @brief       Implementation of the Object class methods.
 *
 * @author      Paolo Aquino
 * @author      Alex Petralli
 */

#include "Object.h"
unsigned int Object::nextID{ 1 };
unsigned int Object::getNextID() {
    return nextID++;
}

//Constructors
Object::Object() : name("Unnamed"), id(Object::getID()) {}
Object::Object(std::string name) : name(name), id(Object::getID()) {}

//Getter and Setter
unsigned int Object::getID(void) {
    return id;
}
std::string Object::getName(void) {
    return name;
}

void Object::setName(std::string newName) {
    name = newName;
}