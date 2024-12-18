#include "engine.h"


ENG_API int Eng::Material::test(void) {
    Eng::Material defaultMaterial{};
    //check that all is instatiated to 0
    assert(defaultMaterial.getEmission() == glm::vec4{ 0.0 });
    assert(defaultMaterial.getAmbient() == glm::vec4{ 0.0 });
    assert(defaultMaterial.getDiffuse() == glm::vec4{ 0.0 });
    assert(defaultMaterial.getSpecular() == glm::vec4{ 0.0 });
    assert(defaultMaterial.getShininess() == 0.0f);

    // Test parametric constructor
    glm::vec4 emission{ 0.1f, 0.1f, 0.1f, 1.0f };
    glm::vec4 ambient{ 0.2f, 0.2f, 0.2f, 1.0f };
    glm::vec4 diffuse{ 0.3f, 0.3f, 0.3f, 1.0f };
    glm::vec4 specular{ 0.4f, 0.4f, 0.4f, 1.0f };
    float shininess = 32.0f;

    Eng::Material customMaterial{ "CustomMaterial", emission, ambient, diffuse, specular, shininess };
    assert(customMaterial.getEmission() == emission);
    assert(customMaterial.getAmbient() == ambient);
    assert(customMaterial.getDiffuse() == diffuse);
    assert(customMaterial.getSpecular() == specular);
    assert(customMaterial.getShininess() == shininess);

    // Test setter and getter
    glm::vec4 newEmission{ 0.5f, 0.5f, 0.5f, 1.0f };
    customMaterial.setEmission(newEmission);
    assert(customMaterial.getEmission() == newEmission);

    glm::vec4 newAmbient{ 0.6f, 0.6f, 0.6f, 1.0f };
    customMaterial.setAmbient(newAmbient);
    assert(customMaterial.getAmbient() == newAmbient);

    glm::vec4 newDiffuse{ 0.7f, 0.7f, 0.7f, 1.0f };
    customMaterial.setDiffuse(newDiffuse);
    assert(customMaterial.getDiffuse() == newDiffuse);

    glm::vec4 newSpecular{ 0.8f, 0.8f, 0.8f, 1.0f };
    customMaterial.setSpecular(newSpecular);
    assert(customMaterial.getSpecular() == newSpecular);

    float newShininess = 64.0f;
    customMaterial.setShininess(newShininess);
    assert(customMaterial.getShininess() == newShininess);

    
    return 0;
}