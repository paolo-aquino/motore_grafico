/** 
 * @file
 * @brief
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
class ENG_API DirectionalLight : public Eng::Light
{
public:
DirectionalLight();
DirectionalLight(const float x, const float y, const float z);

~DirectionalLight();

//getter
glm::vec4 getDirection() const;

//setter
void setDirection(float, float, float);

//render
void render();
private:
glm::vec4 direction;
};