#include "Ball.hpp"

#include <imgui_internal.h>
#include <iostream>

#include "arkanoid_impl.h"
#include "GLFW/glfw3.h"

Ball::~Ball()
{
	--m_instances_count;
}

Ball::Ball() : m_radius(0.f), m_attached_pos_offset(0.f),
               m_attached_paddle(nullptr), m_is_launched(true)
{
	++m_instances_count;
	set_colour(ImColor(223, 115, 255));
}


void Ball::set_radius(float radius)
{
	m_radius = radius;
}

float Ball::get_radius() const
{
	return m_radius;
}

void Ball::update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed)
{


	if (m_is_launched) {
		// If the ball is launched, update its position based on its velocity and the elapsed time
		Vect newPosition = get_position() + get_velocity() * elapsed;

		// Optionally, you may want to add logic to prevent the ball from moving out of bounds,
		// but this can also be handled in the collision detection/resolution functions.
		set_position(newPosition);

		// DEBUG
		// Store the ball's trajectory for debugging or visualizing the path (if needed)
		if (m_trajectory_history.size() >= m_max_history_size) {
			m_trajectory_history.erase(m_trajectory_history.begin());
		}
		m_trajectory_history.push_back(newPosition);
	}
	else if (m_attached_paddle) {
		// If the ball is attached to the paddle, update its position based on the paddle's movement.
		set_position_on_paddle();
	}

	// Ensure the ball's speed stays within predefined bounds
	Vect current_vel = get_velocity();
	float current_speed = sqrtf(current_vel.x * current_vel.x + current_vel.y * current_vel.y);
	if (current_speed > m_max_speed) {
		Vect normalized_vel = current_vel.Normalized(); // Normalize the velocity vector
		set_velocity(normalized_vel * m_max_speed);
	}
	else if (current_speed < m_min_speed && current_speed > 0) {
		Vect normalized_vel = current_vel.Normalized(); // Normalize the velocity vector
		set_velocity(normalized_vel * m_min_speed);
	}
}


void Ball::draw(ImDrawList& draw_list, const Vect& world_to_screen)
{
	const Vect screen_pos = m_position * world_to_screen;
	const float screen_radius_x = m_radius * world_to_screen.x;
	const float screen_radius_y = m_radius * world_to_screen.y;
	const int num_segments = 1024;
	const float angle_step = 2.0f * IM_PI / num_segments;
	Vect previous_point = Vect(screen_pos.x + screen_radius_x, screen_pos.y);

	//sine AddCircleFilled had issue with drawing when window is rescaled, decided to make a draw an ellipse using segments
	for (int i = 1; i <= num_segments; ++i) {
		const float angle = i * angle_step;
		Vect current_point = Vect(screen_pos.x + cosf(angle) * screen_radius_x, screen_pos.y + sinf(angle) * screen_radius_y);
		draw_list.AddTriangleFilled(screen_pos, previous_point, current_point, get_colour());
		previous_point = current_point;
	}
	//DEBUG
	draw_list.AddRect(screen_pos - Vect(m_radius * world_to_screen.x, m_radius * world_to_screen.y),
		screen_pos + Vect(m_radius * world_to_screen.x, m_radius * world_to_screen.y), ImColor(255, 255, 255, 120));

}

void Ball::attach_to_paddle(Paddle& paddle)
{
	m_attached_paddle = &paddle;
	m_attached_pos_offset = paddle.get_x() - m_position.x;
}


void Ball::on_paddle_collision(ArkanoidDebugData& debug_data, Paddle& paddle, float elapsed,
	const Vect& collision_point, const Vect& collision_normal, float collision_time)
{
	//reflect_velocity(normal);
	//if (paddle.is_attachable())
	//{
	//	m_attached_paddle = &paddle;
	//	m_attached_pos_offset = paddle.get_x() - m_position.x;
	//	m_position += normal * (m_radius + 0.01f); // Assuming normal is towards the ball
	//}
	//m_position += normal * (m_radius + 0.01f);

	Vect new_position = collision_point + collision_normal * m_radius;
	set_position(new_position);

	// Reflect the ball's velocity
	reflect_velocity(collision_normal);
	add_debug_hit(debug_data, new_position, collision_normal);

	// Move the ball by the remaining time after collision
	float remaining_time = elapsed - collision_time;
	move_position(get_velocity() * remaining_time);
}

void Ball::on_brick_collision(ArkanoidDebugData& debug_data, Brick& brick, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time)
{
	Vect brick_contact_point = collision_point - collision_normal * m_radius;
	Vect new_position = collision_point + collision_normal * m_radius;
	set_position(new_position);

	// Reflect the ball's velocity
	reflect_velocity(collision_normal);

	
	// Move the ball by the remaining time after collision
	float remaining_time = elapsed - collision_time;
	move_position(get_velocity() * remaining_time);

	// Add the debug hit at the brick's contact point, not the center of the ball
	add_debug_hit(debug_data, brick_contact_point, collision_normal);
}

bool Ball::is_attached_to_paddle() const
{
	return m_attached_paddle != nullptr ? true : false;
}

void Ball::on_edge_hit(ArkanoidDebugData& debug_data, float elapsed, const Vect& collision_point,
	const Vect& collision_normal, float collision_time)
{
	m_position += m_velocity * collision_time - collision_normal * 0.1f; // Move to point of collision
	reflect_velocity(collision_normal);               // Reflect velocity about the collision normal
	add_debug_hit(debug_data, collision_point, collision_normal); // Add the hit to debug data
}

void Ball::launch()
{
	if (!m_is_launched && is_attached_to_paddle()) {
		m_is_launched = true;
		m_attached_paddle = nullptr;
	}
}

void Ball::set_position_on_paddle()
{
	m_position.x = m_attached_paddle->get_x() - m_attached_pos_offset;
}

void Ball::reflect_velocity(const Vect& normal)
{
	float dot_product = Vect::DotProduct(m_velocity, normal);
	m_velocity -= normal * (2.f * dot_product);
}



//
//void Ball::on_edge_hit(Edge side)
//{
//	m_velocity.x *= -1.0f;
//}


void Ball::set_properties(const ArkanoidSettings& settings, const Vect& direction)
{
	set_speed(settings.ball_speed);
	set_radius(settings.ball_radius);
	set_width(m_radius * 2.f);
	set_height(m_radius * 2.f);
	m_max_speed = ArkanoidSettings::ball_speed_max;
	m_min_speed = ArkanoidSettings::ball_speed_min;

	Vect norm_direction = direction;
	norm_direction = norm_direction.Normalized();
	m_velocity = Vect(norm_direction.x * m_current_speed, norm_direction.y * m_current_speed);

}

int Ball::get_instances_amount()
{
	return m_instances_count;
}

void Ball::add_debug_hit(ArkanoidDebugData& debug_data, const Vect& world_pos, const Vect& normal)
{
	ArkanoidDebugData::Hit hit;
	hit.screen_pos = world_pos * ArkanoidImpl::world_to_screen;
	hit.normal = normal;
	debug_data.hits.push_back(std::move(hit));
}

void Ball::draw_trajectory(ImDrawList& draw_list, const Vect& world_to_screen) const
{
	for (size_t i = 0; i < m_trajectory_history.size() - 1; i++) {
		Vect screen_start = m_trajectory_history[i] * world_to_screen;
		Vect screen_end = m_trajectory_history[i + 1] * world_to_screen;
		draw_list.AddLine(
			ImVec2(screen_start.x, screen_start.y),
			ImVec2(screen_end.x, screen_end.y),
			ImColor(255, 255, 255)
		);
	}

}
