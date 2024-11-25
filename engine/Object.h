#pragma once
#include <iostream>
#include <glm/glm.hpp>
class Object
{
private:
	std::string name;
	unsigned int id;
public:
	std::string getName(void);
	void setName(std::string);
	unsigned int getID(void);
	void setID(unsigned int);
	virtual glm::mat4 render(void);
};

