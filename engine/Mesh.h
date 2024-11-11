#pragma once

#include "Node.h"
#include "Material.h"
#include "Texture.h"

class Mesh : public Node {
public:
	Mesh(const std::vector<glm::vec3>& vertices, const std::vector<unsigned int>& indices);
	void render() override;
	void setMaterial(const std::shared_ptr<Material>& material);
	void addTexture(const std::shared_ptr<Texture>& texture);

private:
	// VAO -> vertex array object
	// VBO -> vertex buffer object
	// EBO -> elements buffer obejct
	unsigned int VAO, VBO, EBO;
	std::vector<glm::vec3> vertices;
	std::vector<unsigned int> indices;
	std::shared_ptr<Material> material;
	std::vector<std::shared_ptr<Texture>> textures;

	void setupMesh();
	void applyMaterial() const;
	void drawGeometry() const;
};
