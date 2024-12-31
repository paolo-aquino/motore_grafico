#include "engine.h" 

ENG_API Eng::Texture::Texture(const std::string& name) : Eng::Object::Object{name}, 
    m_width{ 0 }, m_height{ 0 }, m_textureID{ 0 }, 
    m_bitmap{ new unsigned char[256 * 256 * 3] }{}
ENG_API Eng::Texture::~Texture() {}

ENG_API bool Eng::Texture::loadTexture(const std::string& filePath) {

    std::cout << "Loading texture from file: " << filePath << std::endl;

    if (m_textureID)
        glDeleteTextures(1, &m_textureID);

    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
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

ENG_API unsigned int Eng::Texture::getWidth() const {
    return m_width;
}

ENG_API unsigned int Eng::Texture::getHeight() const {
    return m_width;
}

// Set texture settings
ENG_API void Eng::Texture::setTextureSettings(unsigned int width, unsigned int height) {
    m_width = width;
    m_height = height;
}

ENG_API void Eng::Texture::setTextureID(std::string filepath) {
    loadTexture(filepath);
}

ENG_API bool Eng::Texture::render(glm::mat4 matrix, void* ptr) {
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    return true;
}