#include "BricksManager.hpp"

#include "arkanoid_impl.h"

BricksManager& BricksManager::get_instance()
{
	static BricksManager self;
	return self;
}

void BricksManager::set_bricks_settings(const ArkanoidSettings& settings)
{
	m_bricks.clear();

	float brick_width = ((settings.world_size.x - settings.bricks_columns_padding - m_initial_side_padding * 2) / settings.bricks_columns_count) - settings.bricks_columns_padding;
	float brick_height = (settings.world_size.y / 2 - settings.bricks_rows_padding - m_initial_upper_padding) / settings.bricks_rows_count - settings.bricks_rows_padding ;


	//brick_width = 20.f;

	float pos_y = m_initial_upper_padding;
	for (int i = 0; i < settings.bricks_rows_count; ++i)
	{
		pos_y += settings.bricks_rows_padding;
		float pos_x = m_initial_side_padding;
		float t = static_cast<float>(i) / (settings.bricks_rows_count - 1);
		ImColor colour = interpolate_colour(m_start_colour, m_end_colour, t);
		for (int j = 0; j < settings.bricks_columns_count; ++j)
		{
			pos_x += settings.bricks_columns_padding;
			m_bricks.emplace_back(Vect(pos_x, pos_y));
			m_bricks.back().set_width(brick_width);
			m_bricks.back().set_height(brick_height);
			m_bricks.back().set_colour(colour);
			pos_x += brick_width;
		}
		pos_y += brick_height;
	}
}

void BricksManager::draw(ImDrawList& draw_list, const Vect& world_to_screen) const
{
	if (!m_bricks.empty())
	{
		for (auto brick : m_bricks)
		{
			brick.draw(draw_list, world_to_screen);
		}
	}
}

void BricksManager::check_collisions(Ball& ball, Vect& normal)
{
	auto it = m_bricks.begin();
	while (it != m_bricks.end()) {
		auto& brick = *it;
		if (Entity::check_circle_rect_collision(ball.get_position(), ball.get_radius(), brick.get_position(), brick.get_width(), brick.get_height(), normal)) {
			//ball.on_brick_collision(brick, normal);
			// Handle ball-brick collision
			// Possibly remove brick or deactivate it
			// Reflect ball or adjust ball's velocity

			it = m_bricks.erase(it); // Erase returns the next iterator
			break; // Uncomment if you only want to handle the first collision
		}
		++it; // Only increment if no erasure happened
	}
}

std::list<Brick>& BricksManager::get_bricks()
{
	return m_bricks;
}

ImColor BricksManager::interpolate_colour(const ImColor& start, const ImColor& end, float t)
{
	return {
		(start.Value.x + (end.Value.x - start.Value.x) * t),
		(start.Value.y + (end.Value.y - start.Value.y) * t),
		(start.Value.z + (end.Value.z - start.Value.z) * t)
	};
}

BricksManager::BricksManager() : m_initial_upper_padding(40.f), m_initial_side_padding(40.f),
								 m_start_colour(ImColor(255, 100, 0)), m_end_colour(ImColor(0, 210, 255))
{
}


BricksManager::~BricksManager()
= default;
