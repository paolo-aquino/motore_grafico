#pragma once


class ENG_API List : public Eng::Object {
public:

    List() {}
    void addEntry(Eng::Node* node);
    void popEntry();
    bool render(glm::mat4 transform, void* data) override;
    void clear();
    Eng::Node* getObject(int index);
    Eng::Node* getObjectById(int id);
    Eng::Node* getObjectByName(std::string name);
    int size();

private:
    std::list<Eng::Node*> m_objectsList;
};