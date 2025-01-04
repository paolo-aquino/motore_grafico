#pragma once 


class ENG_API Texture : public Eng::Object
{

public:

	Texture(const std::string&);
	~Texture(void);

	bool loadTexture(const std::string&);

	void setTextureSettings(unsigned int, unsigned int);

	void setTextureID(std::string);

	virtual bool render(glm::mat4, void*) override;

	unsigned int getWidth() const;
	unsigned int getHeight() const;

	static int test();

private:

	std::string m_filePath;
	unsigned int m_width;
	unsigned int m_height;
	unsigned int m_textureID;
	unsigned char* m_bitmap;
	
};
