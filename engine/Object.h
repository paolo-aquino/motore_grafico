#pragma once


class Object {
public:
	Object();
	virtual ~Object() = default;

	virtual void render() = 0;
	int getId() const;

protected:
	int id;
	static int generateUniqueID();
};