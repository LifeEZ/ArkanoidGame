#pragma once
#include "src/Entity.hpp"


class Ball;
class Paddle;
class Brick;

class  Paddle : Entity
{
public:
	Entity();
	virtual ~Entity() = default;

	void kill();
	bool is_alive() const;

	virtual void update() {}
	virtual void draw() {}

	void set_width(const float& new_width);
	void set_height(const float& new_height);
	float get_width() const;
	float get_height() const;
private:
	bool m_alive;
	float m_width;
	float m_height;
};
