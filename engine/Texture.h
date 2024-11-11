#pragma once


#include <string>

class Texture {
public:
	Texture(const std::string& filePath);
	void bind(unsigned int unit) const;

private:
	unsigned int textureID;
	void loadTexture(const std::string& path);
};