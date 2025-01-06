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

    void addEntry(std::shared_ptr<Eng::Node> root);

    void popEntry();

    bool render(glm::mat4 transform, void* data) override;

    void clear();

    std::shared_ptr<Eng::Node> getObject(int index);

    std::shared_ptr<Eng::Node> getObjectById(int id);

    int size();

private:
    static const unsigned int MAX_LIGHTS{8};
    
    std::list<std::shared_ptr<Eng::Node>> m_list;
};
