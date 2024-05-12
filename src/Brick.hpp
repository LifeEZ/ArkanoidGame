#pragma once
#include "Entity.hpp"



class Brick : public Entity
{
public:

	Brick(const Vect& position);

	void draw(ImDrawList& draw_list, const Vect& world_to_screen) override;

	//bool is_alive();
private:
	//Type m_type;
};
