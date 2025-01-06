/** 
 * @file        Object.cpp
 * @brief       Implementation of the Object class methods.
 *
 * @author      Paolo Aquino
 * @author      Alex Petralli
 */

#include "engine.h"

ENG_API Eng::Object::Object(std::string name) : m_name{ name }, m_id{getNextID()} {}

unsigned int ENG_API Eng::Object::nextID{1};
unsigned int ENG_API Eng::Object::getNextID() {
    return nextID++;
}

//Getter and Setter
unsigned int ENG_API Eng::Object::getID(void) const {
    return m_id;
}

std::string ENG_API Eng::Object::getName(void) const {
    return m_name;
}
void ENG_API Eng::Object::setName(std::string name) {
    m_name = name;
}