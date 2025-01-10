
#pragma once


class ENG_API Object {
	//////////
public: ////
	//////////
	Object(std::string name);
	Object();
	
	unsigned int getId();
	void setId(unsigned int id);
	std::string getName();
	void setName(std::string name);
	virtual bool render(glm::mat4 transform, void* data) = 0;
	
	void static test();

	///////////
private: //
	///////////
	static unsigned int idCounter;
	static unsigned int getNextId();

	unsigned int m_id;
	std::string m_name;
};