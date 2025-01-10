

#pragma once

class ENG_API Node : public Eng::Object {
	//////////
public: ////
	//////////

	Node(std::string name);

	virtual ~Node();

	glm::mat4 getTransform() const;


	virtual void setTransform(glm::mat4 transform);

	glm::mat4 getFinalMatrix() const;
	Eng::Node* getChildAt(int index);

	glm::vec3 getWorldPosition() const;

	virtual void setWorldPosition(glm::vec3 position);

	bool addChild(Eng::Node* child);

	bool removeChild(Eng::Node* child);

	std::vector<Eng::Node*> getChildren();

	void setChildren(std::vector<Eng::Node*> children);

	unsigned int getNumberOfChildren();

	Eng::Node* getParent();

	void setParent(Eng::Node* parent);

	virtual bool render(glm::mat4 transform, void* data) override;

	void setScale(float scale);

	float getScale() const;

	static void test();

	///////////
private: //
	///////////
	glm::mat4 m_transform; 
	std::vector<Eng::Node*> m_children;
	Eng::Node* m_parent;
	float m_scale;                           
};
