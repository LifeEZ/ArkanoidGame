#include "Brick.hpp"

#include "arkanoid_impl.h"


Brick::Brick(const Vect& position)
{
	set_position(position);
}

void Brick::draw(ImDrawList& draw_list, const Vect& world_to_screen)
{
	const Vect screen_pos = m_position * world_to_screen;
	const float screen_width = (m_position.x + m_width) * world_to_screen.x;
	const float screen_height = (m_position.y + m_height) * world_to_screen.y;

	draw_list.AddRectFilled(screen_pos, Vect(screen_width, screen_height), m_colour);
}


//void Brick::set_type(Type id)
//{
//	m_type = id;
//}
//
//Brick::Type Brick::get_type() const
//{
//	return m_type;
//}
