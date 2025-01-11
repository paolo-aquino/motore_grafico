/**
 * @file		OvoReader.h
 * @brief		Declaration of the OvoReader class for reading and loading Ovo files into engine nodes.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once

class ENG_API OvoReader {
public://

    OvoReader();
    ~OvoReader();
    Eng::Node* readFile(const char* path);

private:

    Eng::Node* recursiveLoad(FILE* dat);
    std::map<std::string, Eng::Material*> m_materials;
    std::vector<Eng::Vertex*> m_tempVertices;
};
