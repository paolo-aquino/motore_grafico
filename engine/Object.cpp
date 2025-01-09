#include "engine.h"

ENG_API Eng::Object::Object(std::string name) : m_name{ name }, m_id{ getNextId() } {}
ENG_API Eng::Object::Object() : m_name{ "Default Name" }, m_id{getNextId()} {}


unsigned int ENG_API Eng::Object::idCounter{ 1 };

unsigned int ENG_API Eng::Object::getId() {
	return m_id;
}


void ENG_API Eng::Object::setId(unsigned int newId) {
	m_id = newId;
}


std::string ENG_API Eng::Object::getName(){
	return m_name;
}


void ENG_API Eng::Object::setName(std::string newName) {
	m_name = newName;
}

unsigned int ENG_API Eng::Object::getNextId() {
	return ++idCounter;
}