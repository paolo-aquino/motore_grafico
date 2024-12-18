#include "engine.h"


ENG_API int Eng::Texture::test(void) {
    Eng::Texture texture{ "TestTexture" };

    // Test initial
    assert(texture.getWidth() == 0);
    assert(texture.getHeight() == 0);

    // 
    texture.setTextureSettings(128, 128);
    assert(texture.getWidth() == 128);
    assert(texture.getHeight() == 128);

    // 
    //std::string mockFilePath = "mockTexture.png";
    //texture.setTextureID(mockFilePath);
    
    return 0;
}