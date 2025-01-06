/** 
 * @file		Object.h
 * @brief	This file defines the Object class, which serves as the base class for
 *          all entities in the 3D scene
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


class ENG_API Object
{
///////////
public:  //
///////////

	Object(std::string name);
	Object(){}
	virtual ~Object() = default;

	/**
	 * @brief Get the name of the object.
	 * @return The name of the object.
	 */
	std::string getName(void) const;

	/**
	 * @brief Set the ID of the object.
	 * @param id The new ID for the object.
	 */
	void setName(std::string);

	/**
     * @brief Get the ID of the object.
	 * @return The ID of the object.
	 */
	unsigned int getID(void) const;
	
	/**
	 * @brief Render function for the object.
	 *
	 * This function is a pure virtual function that must be implemented by derived classes.
	 *
	 * @param transform The transformation matrix for rendering the object.
	 * @param data Additional data for rendering (optional).
	 * @return A boolean indicating the success of the rendering operation.
	 */
	virtual bool render(glm::mat4, void*) = 0;

///////////
private: //
///////////

	/**
	 * @brief ID counter to assign unique id
	 */
	static unsigned int nextID;
	static unsigned int getNextID();

	std::string m_name;
	unsigned int m_id;
};
