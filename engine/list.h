/**
 * @file		List.h
 * @brief		Declaration of the List class for managing collections of engine nodes, including rendering and node manipulation.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once


class ENG_API List : public Eng::Object {
public://

    List() {}
    void addEntry(Eng::Node* node);
    void popEntry();
    bool render(glm::mat4 transform, void* data) override;
    void clear();
    Eng::Node* getObject(int index);
    Eng::Node* getObjectById(int id);
    Eng::Node* getObjectByName(std::string name);

    int size();

    /**
    * @brief Remove from the rendering list the node with the given id.
    * @return return the removed Node*.
    */
    Eng::Node* removeNodeByID(int ID);

    void addNode(Eng::Node* node);

    void static test();
private:
    std::list<Eng::Node*> m_objectsList;
};