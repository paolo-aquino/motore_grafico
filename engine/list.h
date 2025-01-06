 /** 
  * @file		Object.h
  * @brief	This file defines the Scene class, which serves as a container for the list
  *          of all objects and scene-related settings.
  *
  * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
  * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
  */

#pragma once


class ENG_API List : public Eng::Object
{
public:
    List(){}

    void addEntry(Eng::Node* node);

    void popEntry();

    bool render(glm::mat4 transform, void* data) override;

    void clear();

    Eng::Node* getObject(int index);

    Eng::Node* getObjectById(int id);

    int size();

private:
    static const unsigned int MAX_LIGHTS{8};
    
    std::list<Eng::Node*> m_list;
};
