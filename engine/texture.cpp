/**
 * @file		Texture.cpp
 * @brief		Implementation of the Texture class for managing texture loading, settings, and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//

ENG_API Eng::Texture::Texture(const std::string& name) : Eng::Object::Object{ name },
m_width{ 0 }, m_height{ 0 }, m_texId{ 0 },
m_bitmap{ new unsigned char[256 * 256 * 3] }{}
ENG_API Eng::Texture::~Texture() {}



// Load texture from a file
bool ENG_API Eng::Texture::loadFromFile(const std::string& filePath) {

    std::cout << "Loading texture from file: " << filePath << std::endl;

    if (m_texId)
        glDeleteTextures(1, &m_texId);

    glGenTextures(1, &m_texId);
    glBindTexture(GL_TEXTURE_2D, m_texId);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    FIBITMAP* bitmap = FreeImage_Load(FreeImage_GetFileType(filePath.c_str(), 0), filePath.c_str());

    std::cout << "BPP: " << FreeImage_GetBPP(bitmap) << std::endl;

    // Flip texture
    FreeImage_FlipVertical(bitmap);

    if (FreeImage_GetBPP(bitmap) == 32) {   
        // 32 bits -> RGBA colors
        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA,
            FreeImage_GetWidth(bitmap), FreeImage_GetHeight(bitmap),
            GL_BGRA_EXT, GL_UNSIGNED_BYTE,
            (void*)FreeImage_GetBits(bitmap));
    }
    else if (FreeImage_GetBPP(bitmap) == 24) {
        // 24 bits -> RGB colors
        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB,
            FreeImage_GetWidth(bitmap), FreeImage_GetHeight(bitmap),
            GL_BGR_EXT, GL_UNSIGNED_BYTE,
            (void*)FreeImage_GetBits(bitmap));
    }

    // Release bitmap
    FreeImage_Unload(bitmap);
    return true;
}

int ENG_API Eng::Texture::getWidth() {
    return m_width;
}

int ENG_API Eng::Texture::getHeight(){
    return m_width;
}

// Set texture settings
void ENG_API Eng::Texture::setTextureSettings(int width, int height) {
    m_width = width;
    m_height = height;
    // Add any other texture settings as needed
}

void ENG_API Eng::Texture::setTextureId(std::string filepath) {
    loadFromFile(filepath);
}

bool ENG_API Eng::Texture::render(glm::mat4 matrix, void* ptr) {


    glBindTexture(GL_TEXTURE_2D, m_texId);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    
    return true;
}

void ENG_API Eng::Texture::test() {
    // Test texture creation
    Eng::Texture texture("TestTexture");
    assert(texture.getName() == "TestTexture");

    // Test initial settings
    assert(texture.getWidth() == 0);
    assert(texture.getHeight() == 0);

    // Test setting texture settings
    texture.setTextureSettings(256, 256);
    assert(texture.getWidth() == 256);
    assert(texture.getHeight() == 256);

    // Mock file loading
    std::string mockFilePath = "mock_texture.png";
    bool loadSuccess = texture.loadFromFile(mockFilePath);
    assert(loadSuccess); // Assumes loadFromFile works correctly in the OpenGL environment

    // Test render
    glm::mat4 mockMatrix = glm::mat4(1.0f);
    void* mockData = nullptr;
    bool renderSuccess = texture.render(mockMatrix, mockData);
    assert(renderSuccess);

    std::cout << "Texture class tests passed!" << std::endl;
}