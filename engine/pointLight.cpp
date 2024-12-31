ENG_API Eng::PointLights::PointLights()
    : position{ 0.0f, 0.0f, 0.0f }, cutoff{ 180.0f }
{}

PointLights::PointLights(float x, float y, float z, float cutoff)
    : position{ x, y, z }, cutoff{ cutoff }
{}

PointLights::PointLights(glm::vec3 position, float cutoff)
    : position{ position }, cutoff{ cutoff }
{}

PointLights::~PointLights(){}

glm::vec4 PointLights::getPosition() const
{
    return glm::vec4(position, 1.0f);
}

float PointLights::getCutOff() const
{
    return cutoff;
}

void PointLights::setPosition(float x, float y, float z)
{
    position = glm::vec3{ x, y, z };
}

void PointLights::setCutOff(float cutoff)
{
    this->cutoff = cutoff;
}

void PointLights::render()
{
   
}
