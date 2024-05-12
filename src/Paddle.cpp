#include "Paddle.hpp"

#include "arkanoid.h"
#include "arkanoid_impl.h"
#include "GLFW/glfw3.h"

Paddle::Paddle() : m_attachable(false)
{
	set_colour(ImColor(34, 139, 34));
}



void Paddle::update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed)
{
	// Processing of user input
	if (io.KeysDown[GLFW_KEY_A])
	{
		move_position(-elapsed * m_current_speed, 0.f);
	}

	if (io.KeysDown[GLFW_KEY_D])
	{
		move_position(elapsed * m_current_speed, 0.f);
	}

	//Updating position of paddle to keep it in screen bounds
	if (m_position.x > ArkanoidImpl::world_size.x - m_width)
	{
		m_position.x = ArkanoidImpl::world_size.x - m_width;
	}
	else if (m_position.x < 0.f)
	{
		m_position.x = 0.f;
	}
}

void Paddle::draw(ImDrawList& draw_list, const Vect& world_to_screen)
{
	const Vect screen_pos = m_position * world_to_screen;
	const Vect screen_dimension = Vect(m_width * world_to_screen.x, screen_pos.y + m_height * world_to_screen.y);
	draw_list.AddRectFilled(screen_pos, screen_dimension, get_colour());
}

void Paddle::set_properties(float speed, float width)
{
	set_height(20.f);
	set_speed(speed);
	set_width(width);
}

bool Paddle::is_attachable() const
{
	return m_attachable;
}

