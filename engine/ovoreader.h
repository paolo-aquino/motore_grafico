
#pragma once

 /**
  * @brief OvoReader class for reading OVO files.
  */

class ENG_API OvoReader {
public:
    OvoReader();
    ~OvoReader();

    Eng::Node* readFile(const char* path);

private:
    Eng::Node* recursiveLoad(FILE* dat);

    std::map<std::string, Eng::Material*> m_materials;
    std::vector<Eng::Vertex*> m_tempVertices;
};
