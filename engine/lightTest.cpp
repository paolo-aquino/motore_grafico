#include "engine.h"


ENG_API int Eng::Light::test(void) {
    glm::vec4 ambient{ 0.2f, 0.2f, 0.2f, 1.0f };
    glm::vec4 diffuse{ 1.0f, 1.0f, 1.0f, 1.0f };
    glm::vec4 specular{0.5f, 0.5f, 0.5f, 1.0f};
    glm::vec4 position{ 0.0f, 1.0f, 0.0f, 1.0f };

    Light light{ "TestLight", 1, ambient, diffuse, specular };
   
    assert(light.getLightNumber() == 1);

    assert(light.getPosition() == glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

    light.setPosition(position);
    assert(light.getPosition() == position);

    light.setConstantAttenuation(0.5f);
    assert(light.getConstantAttenuation() == 0.5f);

    light.setLinearAttenuation(0.3f);
    assert(light.getLinearAttenuation() == 0.3f);

    light.setQuadraticAttenuation(0.1f);
    assert(light.getQuadraticAttenuation() == 0.1f);

    light.setIntensity(0.8f);
    assert(light.getIntensity() == 0.8f);

    glm::mat4 dummyMatrix(1.0f);
    assert(light.render(dummyMatrix, nullptr));

    std::cout << "All Test Working!" << std::endl;

    return 0;
}