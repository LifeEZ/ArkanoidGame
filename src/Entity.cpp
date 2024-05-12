#include "Entity.hpp"
#include <cmath>
#include <iostream>

#include "arkanoid_impl.h"
#include "Ball.hpp"

Entity::Entity() :
	m_alive(true), m_width(0.f), m_height(0.f), m_position(0.f), m_velocity(0.f, 0.f), m_current_speed(0.f),
	m_min_speed(0.f), m_max_speed(0.f), m_colour({255,255,255})
{
}

Entity::~Entity() = default;

void Entity::kill()
{
	m_alive = false;
}

bool Entity::is_alive() const
{
	return m_alive;
}

void Entity::set_width(const float& width)
{
	m_width = width;
}

void Entity::set_height(const float& height)
{
	m_height = height;
}

float Entity::get_width() const
{
	return m_width;
}

float Entity::get_height() const
{
	return m_height;
}

Vect Entity::get_position() const
{
	return m_position;
}

void Entity::set_position(const Vect& position)
{
	m_position = position;
}

void Entity::set_position(float x, float y)
{
	m_position = Vect(x, y);
}

void Entity::move_position(const Vect& offset)
{
	m_position += offset;
}

void Entity::move_position(float x_offset, float y_offset)
{
	m_position += Vect(x_offset, y_offset);
}

void Entity::set_x(float x)
{
	m_position.x = x;
}

void Entity::set_y(float y)
{
	m_position.y = y;
}

float Entity::get_x() const
{
	return m_position.x;
}

float Entity::get_y() const
{
	return m_position.y;

}

void Entity::set_speed(float speed)
{
	m_current_speed = speed;
}

void Entity::set_velocity(const Vect& velocity)
{
	m_velocity = velocity;
}

Vect Entity::get_velocity() const
{
	return m_velocity;
}

ImColor Entity::get_colour() const
{
	return m_colour;
}

void Entity::set_colour(const ImColor& colour)
{
	m_colour = colour;
}

bool Entity::check_circle_rect_collision(const Vect& circle_pos, float circle_radius, 
                                         const Vect& rec_pos, float rect_width,float rect_height,
                                         Vect& col_normal)
{
	// Find the closest point to the circle within the rectangle
	float closest_x = std::clamp(circle_pos.x, rec_pos.x, rec_pos.x + rect_width);
	float closest_y = std::clamp(circle_pos.y, rec_pos.y, rec_pos.y + rect_height);

	// Calculate the distance and direction from the circle to this closest point
	Vect circle_to_closest = { closest_x - circle_pos.x, closest_y - circle_pos.y };
	float distance_squared = circle_to_closest.x * circle_to_closest.x + circle_to_closest.y * circle_to_closest.y;

	// If the closest point is within the radius of the circle
	if (distance_squared < circle_radius * circle_radius) {
		if (distance_squared == 0) {
			// Special case: center of circle is exactly on the edge of the rectangle
			if (circle_pos.x < rec_pos.x) { // Left
				col_normal = { -1, 0 };
			}
			else if (circle_pos.x > rec_pos.x + rect_width) { // Right
				col_normal = { 1, 0 };
			}
			else if (circle_pos.y < rec_pos.y) { // Top
				col_normal = { 0, -1 };
			}
			else if (circle_pos.y > rec_pos.y + rect_height) { // Bottom 
				col_normal = { 0, 1 };
			}
		}
		else {
			// Calculate the normal of the collision point
			col_normal = circle_to_closest.Normalized();
		}
		return true;
	}
	return false;
}

bool Entity::check_rect_rect_collision(const Vect& rect1_pos, float rect1_width, float rect1_height,
	const Vect& rect2_pos, float rect2_width, float rect2_height) {
	return (rect1_pos.x < rect2_pos.x + rect2_width &&
		rect1_pos.x + rect1_width > rect2_pos.x &&
		rect1_pos.y < rect2_pos.y + rect2_height &&
		rect1_pos.y + rect1_height > rect2_pos.y);
}

const float EPSILON = 1e-8f;

bool nearly_equal(float a, float b, float epsilon) {
	return std::abs(a - b) < epsilon;
}

bool Entity::line_intersect(Vect p1, Vect p2, Vect q1, Vect q2, Vect& intersection, Vect& normal) {
	float s1_x = p2.x - p1.x, s1_y = p2.y - p1.y;
	float s2_x = q2.x - q1.x, s2_y = q2.y - q1.y;
	float denom = (-s2_x * s1_y + s1_x * s2_y);

	if(nearly_equal(denom, 0.f,EPSILON))
	{
		// Lines are parallel or coincident; no intersection
		return false;
	}

	float s, t;
	s = (-s1_y * (p1.x - q1.x) + s1_x * (p1.y - q1.y)) / denom;
	t = ( s2_x * (p1.y - q1.y) - s2_y * (p1.x - q1.x)) / denom;

	if (nearly_equal(s, 0.0f, EPSILON) || nearly_equal(s, 1.0f, EPSILON) ||
		nearly_equal(t, 0.0f, EPSILON) || nearly_equal(t, 1.0f, EPSILON) ||
		(s > 0 && s < 1 && t > 0 && t < 1)) {
		// Collision detected
		intersection.x = p1.x + (t * s1_x);
		intersection.y = p1.y + (t * s1_y);

		Vect edge_direction = { s2_x, s2_y };

		// Compute the normal based on edge direction
		normal = { edge_direction.y, -edge_direction.x };
		float length = std::sqrt(normal.x * normal.x + normal.y * normal.y);
		if (length > EPSILON) {
			normal.x /= length;
			normal.y /= length;
		}

		return true;
	}

	return false; // No collision
}

bool Entity::line_rect_intersection(Vect p1, Vect p2, 
	Vect rect_pos, float rect_width, float rect_height,
	Vect& closest_intersection, Vect& normal) {
	const Vect rect_corners[4] = {
	{ rect_pos },  // Top-left
	{ rect_pos.x + rect_width, rect_pos.y },  // Top-right
	{ rect_pos.x + rect_width, rect_pos.y + rect_height },  // Bottom-right
	{ rect_pos.x, rect_pos.y + rect_height },  // Bottom-left
	};

	Vect normals[4] = {
		{ 0, -1 },  // Normal for top edge
		{ 1, 0 },   // Normal for right edge
		{ 0, 1 },   // Normal for bottom edge
		{ -1, 0 }   // Normal for left edge
	};

	Vect current_intersection;
	Vect current_normal = normal;
	float closest_distance_squared = std::numeric_limits<float>::max();
	bool has_intersection = false;

	// Check each of the four sides of the rectangle
	for (int i = 0; i < 4; i++) {
		if (line_intersect(p1, p2, rect_corners[i], rect_corners[(i + 1) % 4], current_intersection, current_normal)) {

			float dx = current_intersection.x - p1.x;
			float dy = current_intersection.y - p1.y;
			float distance_squared = dx * dx + dy * dy;

			if (distance_squared < closest_distance_squared) {
				closest_distance_squared = distance_squared;
				closest_intersection = current_intersection;
				normal = normals[i];  // Use pre-defined normal based on side hit
				has_intersection = true;
			}
		}
	}

	return has_intersection;
}

bool Entity::ball_rect_intersection(Ball& ball, const Vect& rect_pos, const float rect_width, const float rect_height,
	float elapsed, Vect& collision_point, Vect& collision_normal, float& collision_time) {
	//Vect ball_center = ball.get_position();
	//Vect ball_velocity = ball.get_velocity();
	//float ball_radius = ball.get_radius();

	//Vect inflated_rect_min = rect_pos - Vect(ball_radius, ball_radius);
	//Vect inflated_rect_max = rect_pos + Vect(rect_width + ball_radius, rect_height + ball_radius);
	////Vect rect_min = Vect::Min(inflated_rect_min, inflated_rect_max);
	////Vect rect_max = Vect::Max(inflated_rect_min, inflated_rect_max);
	//Vect rect_min = inflated_rect_min;
	//Vect rect_max = inflated_rect_max;

	//Vect inv_velocity = Vect(1.0f / ball_velocity.x, 1.0f / ball_velocity.y);
	//Vect t1 = (rect_min - ball_center) * inv_velocity;
	//Vect t2 = (rect_max - ball_center) * inv_velocity;

	//Vect t_min = Vect::Min(t1, t2);
	//Vect t_max = Vect::Max(t1, t2);
	// 
	//float t_entry = std::max(t_min.x, t_min.y);
	//float t_exit = std::min(t_max.x, t_max.y);

	//if (deb.size() >= max_deb_size) {
	//	deb.erase(deb.begin());
	//}
	//DebugForBall debugBall(ball.get_position(), ball.get_velocity(), t_entry, t_exit, elapsed, inflated_rect_min,
	//	inflated_rect_max, rect_min, rect_max, inv_velocity, t1, t2, t_min, t_max);
	//deb.push_back(debugBall);

	//if (t_entry > t_exit || t_entry > elapsed || t_entry < 0.0f) {
	//	//if (ball.get_position().x + ball.get_radius() >= 640.f)
	//	//{
	//	//	for (int i = 0; i < max_deb_size; ++i)
	//	//	{
	//	//		deb.at(i).logBallCollisionDebug();
	//	//		std::cout << "\n\n\n";
	//	//	}
	//	//	getchar();
	//	//}
	//	return false; // No valid collision within the frame
	//}
	//// Determine the collision normal based on the direction of the ball's velocity
	//Vect normal;
	//if (t_min.x > t_min.y) {
	//	normal = inv_velocity.x < 0.0f ? Vect(1.0f, 0.0f) : Vect(-1.0f, 0.0f);
	//}
	//else if (t_min.x < t_min.y) {
	//	normal = inv_velocity.y < 0.0f ? Vect(0.0f, 1.0f) : Vect(0.0f, -1.0f);
	//}
	//else {
	//	normal = (abs(ball_velocity.x) > abs(ball_velocity.y)) ?
	//		(inv_velocity.x < 0.0f ? Vect(1.0f, 0.0f) : Vect(-1.0f, 0.0f)) :
	//		(inv_velocity.y < 0.0f ? Vect(0.0f, 1.0f) : Vect(0.0f, -1.0f));
	//}

	//// Determine the point of collision and the collision time
	//collision_point = ball.get_position() + ball.get_velocity() * t_entry;
	//collision_normal = normal;
	//collision_time = t_entry;

	return true; // Collision occurred within the frame
}