/**
 * @file		Texture.h
 * @brief		Declaration of the Texture class for managing texture loading, settings, and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once


class ENG_API Texture : public Eng::Object {
    //////////
public: ////
    //////////

    Texture(const std::string& name);

    ~Texture();

    bool loadFromFile(const std::string& filePath);

    void setTextureSettings(int width, int height);

    void setTextureId(std::string textureId);

    virtual bool render(glm::mat4 transform, void* data) override;

    int getWidth();

    int getHeight();

    static void test();

    ///////////
private: //
    ///////////

    std::string m_filePath;

    int m_width;

    int m_height;

    unsigned int m_texId;

    unsigned char* m_bitmap;

};