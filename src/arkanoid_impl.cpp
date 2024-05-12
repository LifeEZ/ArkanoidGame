#include "arkanoid_impl.h"

#include <iostream>
#include <GLFW/glfw3.h>

#include "Paddle.hpp"

#ifdef USE_ARKANOID_IMPL
Arkanoid* create_arkanoid()
{
    return new ArkanoidImpl();
}
#endif


ArkanoidImpl::ArkanoidImpl() : m_score(0), m_lives(0), m_bricks_manager(BricksManager::get_instance()), m_brick(Vect(0,0))
{
}

ArkanoidImpl::~ArkanoidImpl()
= default;

void ArkanoidImpl::reset(const ArkanoidSettings& settings)
{
	//getting world size
	world_size.x = settings.world_size[0];
	world_size.y = settings.world_size[1];
	//resetting player's parameters to default
	m_score = 0;
	m_lives = 3;

	//setting bricks' properties
	m_bricks_manager = BricksManager::get_instance();
	m_bricks_manager.set_bricks_settings(settings);

	//setting paddle properties
	m_paddle.set_properties(350.f, settings.paddle_width);
	const Vect bottom_middle_pos = Vect((world_size.x - m_paddle.get_width()) / 2.f, world_size.y - m_paddle.get_height());
	m_paddle.set_position(bottom_middle_pos);

	//setting ball properties
	m_ball.set_properties(settings, {1,1});
	m_ball.set_x(m_paddle.get_x() + (m_paddle.get_width() - m_ball.get_radius()) / 2);
	m_ball.set_y(m_paddle.get_y() - m_ball.get_radius() - 20.f);
	m_ball.attach_to_paddle(m_paddle);


	//DEBUG
	//m_ball.set_properties(settings, {1, 1});
	//m_ball.set_x(world_size.x / 2 - 100.f);
	//m_ball.set_y(world_size.y / 2);

	m_brick.set_width(100);
	m_brick.set_height(50);
	m_brick.set_position(world_size.x / 2, world_size.y / 2 - 25.f);
	m_brick.set_colour(ImColor(255, 140, 0));
}

void ArkanoidImpl::update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed)
{
	world_to_screen = Vect(io.DisplaySize.x / world_size.x, io.DisplaySize.y / world_size.y);
	handle_input(io);
	const int sub_steps = 3;
	float sub_step_time = elapsed / sub_steps;

	for (int i = 0; i < sub_steps; ++i) {
		handle_collisions(debug_data, sub_step_time);
		m_ball.update(io, debug_data, sub_step_time);
		m_paddle.update(io, debug_data, sub_step_time);

	}
}

void ArkanoidImpl::handle_input(ImGuiIO& io)
{
	if (io.KeysDown[GLFW_KEY_SPACE])
	{
		m_ball.launch();
	}

}



void ArkanoidImpl::handle_collisions(ArkanoidDebugData& debug_data, float elapsed)
{


	//if (Entity::check_circle_rect_collision(m_ball.get_position(), m_ball.get_radius(),
	//	m_paddle.get_position(), m_paddle.get_width(), m_paddle.get_height(), 
	//	normal)) 
	//{
	//	m_ball.on_paddle_collision(m_paddle,normal);
	//}
	//m_bricks_manager.check_collisions(m_ball, normal);

	//normal = { 0,0 }; intersection = { 0,0 };
	//if (Entity::line_rect_intersection(old_ball_position, new_ball_position, m_paddle.get_position(), m_paddle.get_width(), m_paddle.get_height(), intersection, normal))
	//{
	//	Ball::add_debug_hit(debug_data, intersection, normal);
	//	m_ball.on_paddle_collision(m_paddle, normal);
	//}


	Vect normal = { 0,0 }, collision_point = { 0,0 };
	float col_time = 0;
	//auto it = m_bricks_manager.m_bricks.begin();
	//while (it != m_bricks_manager.m_bricks.end()) {
	//	auto& brick = *it;
	//	if (m_ball.ball_rect_intersection(m_ball, brick.get_position(), brick.get_width(), brick.get_height(), elapsed, collision_point, normal, col_time)) {

	//		m_ball.on_brick_collision(debug_data, brick, elapsed, collision_point, normal, col_time);
	//		it = m_bricks_manager.m_bricks.erase(it);
	//		break;
	//	}
	//	++it;
	//}


	//if (Entity::line_rect_intersection(old_ball_position, new_ball_position, 
	//	m_brick.get_position(), m_brick.get_width(), m_brick.get_height(), 
	//	intersection, normal)) {
	//	std::cout << "HIT\n";
	//	Ball::add_debug_hit(debug_data, intersection, normal);
	//	m_ball.on_brick_collision(m_brick, normal);
	//}
	//m_ball.set_position(new_ball_position);

	//if(m_ball.ball_rect_intersection(m_ball, m_brick.get_position(), m_brick.get_width(), m_brick.get_height(), elapsed, collision_point, normal, col_time))
	//{

	//	m_ball.on_brick_collision(debug_data, m_brick, elapsed, collision_point, normal, col_time);
	//}

	float remaining_time = elapsed;
	remaining_time = check_screen_collision(m_ball, debug_data, remaining_time);
	//remaining_time = check_paddle_collision(m_ball, m_paddle, debug_data, remaining_time);
	auto it = m_bricks_manager.get_bricks().begin();
	while (it != m_bricks_manager.get_bricks().end()) {
		auto& brick = *it;
		float starting_time = remaining_time;
		remaining_time = check_bricks_collision(m_ball, brick, debug_data, remaining_time);
		if (starting_time != remaining_time) {
			it = m_bricks_manager.get_bricks().erase(it);
			break;
		}
		++it;
	}
}




float ArkanoidImpl::check_screen_collision(Ball& ball, ArkanoidDebugData& debug_data, float elapsed)
{
	float radius = ball.get_radius();
	Vect start_pos = ball.get_position();
	Vect start_velocity = ball.get_velocity();

	Vect new_position = start_pos + start_velocity * elapsed;
	Vect normal;
	Vect hit_point = new_position;

	float t_collision = elapsed; // Start with the full time step

	// Check for collisions against each edge and return the earliest collision time
	// Left edge collision
	if (new_position.x - radius < 0) {
		normal = Vect(1, 0);
		float t = fabs(start_pos.x - radius) / fabs(start_velocity.x);
		t_collision = std::min(t_collision, t);
		hit_point = Vect(0, start_pos.y + start_velocity.y * t);
	}

	// Right edge collision
	if (new_position.x + radius > world_size.x) {
		normal = Vect(-1, 0);
		float t = (world_size.x - radius - start_pos.x) / fabs(start_velocity.x);
		t_collision = std::min(t_collision, t);
		hit_point = Vect(world_size.x, start_pos.y + start_velocity.y * t);
	}

	// Top edge collision
	if (new_position.y - radius < 0) {
		normal = Vect(0, 1);
		float t = fabs(start_pos.y - radius) / fabs(start_velocity.y);
		t_collision = std::min(t_collision, t);
		hit_point = Vect(start_pos.x + start_velocity.x * t, 0);
	}

	// Bottom edge collision; handle as game over or life decrement
	if (new_position.y + radius > world_size.y) {
		normal = Vect(0, -1);
		float t = (world_size.y - radius - start_pos.y) / fabs(start_velocity.y);
		t_collision = std::min(t_collision, t);
		hit_point = Vect(start_pos.x + start_velocity.x * t, world_size.y);
		// Handle game over or life decrement here
	}

	float remaining_time = elapsed;

	// If a collision is detected, handle collision response and update remaining time
	if (t_collision < elapsed) {
		remaining_time = elapsed - t_collision; // Update remaining time


		//M_BALL IS DEFENITLY SHOULD BE CHANGED
		//DEBUG
		m_ball.on_edge_hit(debug_data, remaining_time, hit_point, normal, t_collision);
	}

	return remaining_time;
}

float ArkanoidImpl::check_paddle_collision(Ball& ball, Paddle& paddle, ArkanoidDebugData& debug_data,
	float elapsed)
{
	return 0.1f;
}

float ArkanoidImpl::check_bricks_collision(Ball& ball, Brick& brick, ArkanoidDebugData& debug_data, float elapsed)
{
	Vect ball_center = ball.get_position();
	Vect ball_velocity = ball.get_velocity();
	float ball_radius = ball.get_radius();

	//DEBUG
	Vect rect_pos = brick.get_position();
	float rect_width = brick.get_width();
	float rect_height = brick.get_height();
	//UNTIL HERE

	Vect inflated_rect_min = rect_pos - Vect(ball_radius, ball_radius);
	Vect inflated_rect_max = rect_pos + Vect(rect_width + ball_radius, rect_height + ball_radius);
	//Vect rect_min = Vect::Min(inflated_rect_min, inflated_rect_max);
	//Vect rect_max = Vect::Max(inflated_rect_min, inflated_rect_max);
	Vect rect_min = inflated_rect_min;
	Vect rect_max = inflated_rect_max;

	Vect inv_velocity = Vect(1.0f / ball_velocity.x, 1.0f / ball_velocity.y);
	Vect t1 = (rect_min - ball_center) * inv_velocity;
	Vect t2 = (rect_max - ball_center) * inv_velocity;

	Vect t_min = Vect::Min(t1, t2);
	Vect t_max = Vect::Max(t1, t2);

	float t_entry = std::max(t_min.x, t_min.y);
	float t_exit = std::min(t_max.x, t_max.y);

	if (deb.size() >= max_deb_size) {
		deb.erase(deb.begin());
	}
	DebugForBall debugBall(ball.get_position(), ball.get_velocity(), t_entry, t_exit, elapsed, inflated_rect_min,
		inflated_rect_max, rect_min, rect_max, inv_velocity, t1, t2, t_min, t_max);
	deb.push_back(debugBall);
	float remaining_time = elapsed;
	if (t_entry > t_exit || t_entry > elapsed || t_entry < 0.0f) {
		//if (ball.get_position().x + ball.get_radius() >= 640.f)
		//{
		//	for (int i = 0; i < max_deb_size; ++i)
		//	{
		//		deb.at(i).logBallCollisionDebug();
		//		std::cout << "\n\n\n";
		//	}
		//	getchar();
		//}
		return remaining_time; // No valid collision within the frame
	}
	// Determine the collision normal based on the direction of the ball's velocity
	Vect normal;
	if (t_min.x > t_min.y) {
		normal = inv_velocity.x < 0.0f ? Vect(1.0f, 0.0f) : Vect(-1.0f, 0.0f);
	}
	else if (t_min.x < t_min.y) {
		normal = inv_velocity.y < 0.0f ? Vect(0.0f, 1.0f) : Vect(0.0f, -1.0f);
	}
	else {
		normal = (abs(ball_velocity.x) > abs(ball_velocity.y)) ?
			(inv_velocity.x < 0.0f ? Vect(1.0f, 0.0f) : Vect(-1.0f, 0.0f)) :
			(inv_velocity.y < 0.0f ? Vect(0.0f, 1.0f) : Vect(0.0f, -1.0f));
	}
	m_ball.on_brick_collision(debug_data, brick, elapsed, ball.get_position() + ball.get_velocity() * t_entry, normal, t_entry);
	remaining_time = elapsed - t_entry; // Update remaining time

	return remaining_time; 
}

void ArkanoidImpl::draw(ImGuiIO& io, ImDrawList& draw_list)
{

	m_ball.draw_trajectory(draw_list, world_to_screen); // Draw trajectory first
	m_ball.draw(draw_list, world_to_screen); // Draw the ball on top
	//m_paddle.draw(draw_list, world_to_screen);
	m_bricks_manager.draw(draw_list, world_to_screen);

	//DEBUG
	//m_brick.draw(draw_list, world_to_screen);
	

	draw_list.AddLine(Vect(0, world_size.y / 2) * world_to_screen,
		Vect(world_size.x, world_size.y / 2) * world_to_screen, ImColor(255, 255, 255, 120));

	draw_list.AddLine(Vect(world_size.x / 2, 0) * world_to_screen,
		Vect(world_size.x / 2, world_size.y) * world_to_screen, ImColor(255, 255, 255, 120));
}

