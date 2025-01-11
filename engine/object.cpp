/**
 * @file		Object.cpp
 * @brief		Implementation of the Object class for managing unique IDs, names, and rendering functionality in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#include "engine.h"
//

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

void ENG_API Eng::Object::test() {
    // Assert that idCounter starts at 1
    assert(Eng::Object::getNextId() == idCounter); // The first call increments idCounter from 1 to 2

    // Reset idCounter to 1 (manually, for testing purposes)
    Eng::Object::idCounter = 1;

    // Assert that idCounter is reset to 1
    assert(Eng::Object::getNextId() == 2); // The first call increments idCounter again to 2

    // Reset idCounter to 1 again
    Eng::Object::idCounter = 1;

    std::cout << "idCounter test passed!" << std::endl;

    // Inner class that inherits from Eng::Object and provides an implementation for render
    class TestObject : public Eng::Object {
    public:
        TestObject(std::string name) : Eng::Object(name) {}
        TestObject() : Eng::Object() {}

        // Implement the pure virtual function
        bool render(glm::mat4 transform, void* data) override {
            return true; // Dummy implementation
        }
    };

    // Test default constructor
    TestObject defaultObj;
    assert(defaultObj.getName() == "Default Name");

    // Test parameterized constructor
    TestObject namedObj("Initial Name");
    assert(namedObj.getName() == "Initial Name");

    // Test setName and getName
    namedObj.setName("Updated Name");
    assert(namedObj.getName() == "Updated Name");

    std::cout << "getName and setName tests passed!" << std::endl;
}