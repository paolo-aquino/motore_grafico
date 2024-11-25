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
	Object(std::string, unsigned int);

	std::string getName(void);
	void setName(std::string);
	unsigned int getID(void);
	void setID(unsigned int);
	virtual glm::mat4 render(void);

///////////
private: //
///////////

	std::string name;
	unsigned int id;
};