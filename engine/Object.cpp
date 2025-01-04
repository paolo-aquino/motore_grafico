/** 
 * @file        Object.cpp
 * @brief       Implementation of the Object class methods.
 *
 * @author      Paolo Aquino
 * @author      Alex Petralli
 */

#include "engine.h"

ENG_API Eng::Object::Object(std::string name) : m_name{ name }, m_id{getNextID()} {}

ENG_API unsigned int Eng::Object::nextID{1};
ENG_API unsigned int Eng::Object::getNextID() {
    return nextID++;
}

//Getter and Setter
ENG_API unsigned int Eng::Object::getID(void) const {
    return m_id;
}

ENG_API std::string Eng::Object::getName(void) const {
    return m_name;
}
ENG_API void Eng::Object::setName(std::string name) {
    m_name = name;
}
