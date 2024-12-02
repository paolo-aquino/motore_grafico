/**
 * @file		Object.h
 * @brief	This file defines the Object class, which serves as the base class for
 *          all entities in the 3D scene
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */
#pragma once

#include <iostream>
#include <glm/glm.hpp>
class Object
{
///////////
public:  //
///////////

	Object();
	Object(std::string);

	std::string getName(void);
	void setName(std::string);
	unsigned int getID(void);
	
	virtual glm::mat4 render(void) = 0;

///////////
private: //
///////////
	static unsigned int nextID;
	static unsigned int getNextID();

	std::string name;
	unsigned int id;
};