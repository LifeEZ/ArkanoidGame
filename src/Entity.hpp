#pragma once

#include "arkanoid.h"
#include "base.h"

class Paddle;
class Brick;
class Ball;


class  Entity
{
public:
	Entity();
	virtual ~Entity();

	//size and pos getters and setters
	void set_width(const float& width);
	void set_height(const float& height);
	float get_width() const;
	float get_height() const;

	Vect get_position() const;
	void set_position(const Vect& position);
	void set_position(float x, float y);

	void move_position(const Vect& offset);
	void move_position(float x_offset, float y_offset);

	void set_x(float x);
	void set_y(float y);
	float get_x() const;
	float get_y() const;

	//speed and velocity getters and setters
	void set_speed(float speed);
	void set_velocity(const Vect& velocity);
	Vect get_velocity() const;

	ImColor get_colour() const;
	void set_colour(const ImColor& colour);

	//actions on hitting something
	virtual void on_edge_hit(ArkanoidDebugData& debug_data, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time) {}
	virtual void on_brick_collision(ArkanoidDebugData& debug_data, Brick& brick, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time) {}
	virtual void on_paddle_collision(ArkanoidDebugData& debug_data, Paddle& paddle, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time) {}

	//collission detection for circle and rectangle
	static bool check_circle_rect_collision(const Vect& circle_pos, float circle_radius, 
		const Vect& rec_pos, float rect_width, float rect_height,
		Vect& col_normal);

	//collission detection for 2 rectangles
	static bool check_rect_rect_collision(const Vect& rec1_pos, float rect1_width, float rect1_height,
		const Vect& rec2_pos, float rect2_width, float rect2_height);

	//intersection between two line segments
	static bool line_intersect(Vect p1, Vect p2, Vect q1, Vect q2, Vect& intersection, Vect& normal);

	//intersection of line with a rectangle
	static bool line_rect_intersection(Vect p1, Vect p2, Vect rect_pos, float rect_width, float rect_height, Vect& closest_intersection, Vect& normal);


	bool ball_rect_intersection(Ball& ball, const Vect& rect_pos, const float rect_width, const float rect_height,
		float elapsed, Vect& collision_point, Vect& collision_normal, float& collision_time);

	virtual void update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed) {}
	virtual void draw(ImDrawList& draw_list, const Vect& world_to_screen) {}

	//manipulation Entity's status
	void kill();
	bool is_alive() const;
protected:
	bool m_alive;
	float m_width;
	float m_height;
	Vect m_position;

	Vect m_velocity;
	float m_current_speed;
	float m_min_speed;
	float m_max_speed;
	ImColor m_colour;


};
