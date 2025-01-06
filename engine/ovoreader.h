
#pragma once

 /**
  * @brief OvoReader class for reading OVO files.
  */

class ENG_API OvoReader {
public:
    OvoReader();
    ~OvoReader();

    std::shared_ptr<Eng::Node> readFile(const char* path);

private:
    std::shared_ptr<Eng::Node> recursiveLoad(FILE* dat);

    std::map<std::string, std::shared_ptr<Eng::Material>> m_materials;
    std::vector<std::shared_ptr<Eng::Vertex>> m_tempVertices;
};
