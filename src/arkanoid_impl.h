#pragma once

#include <iostream>

#include "arkanoid.h"
#include "Ball.hpp"
#include "BricksManager.hpp"
#include "Entity.hpp"
#include "Paddle.hpp"

#define USE_ARKANOID_IMPL


//DEBUG

struct DebugForBall {
	Vect pos;
	Vect velocity;
	float t_entry;
	float t_exit;
	float elapsed;
	Vect inflated_rect_min;
	Vect inflated_rect_max;
	Vect rect_min;
	Vect rect_max;
	Vect inv_velocity;
	Vect t1;
	Vect t2;
	Vect t_min;
	Vect t_max;

	DebugForBall(const Vect& pos_, const Vect& velocity_, float t_entry_, float t_exit_,
		float elapsed_, const Vect& inflated_rect_min_, const Vect& inflated_rect_max_,
		const Vect& rect_min_, const Vect& rect_max_, const Vect& inv_velocity_,
		const Vect& t1_, const Vect& t2_, const Vect& t_min_, const Vect& t_max_)
		: pos(pos_), velocity(velocity_), t_entry(t_entry_), t_exit(t_exit_),
		elapsed(elapsed_), inflated_rect_min(inflated_rect_min_), inflated_rect_max(inflated_rect_max_),
		rect_min(rect_min_), rect_max(rect_max_), inv_velocity(inv_velocity_),
		t1(t1_), t2(t2_), t_min(t_min_), t_max(t_max_) {}

	void logBallCollisionDebug() {
		std::cout << "Ball Position: " << pos << std::endl;
		std::cout << "Ball Velocity: " << velocity << std::endl;
		std::cout << "Time of Entry (Collision): " << t_entry << std::endl;
		std::cout << "Time of Exit (Collision): " << t_exit << std::endl;
		std::cout << "Elapsed Time: " << elapsed << std::endl;
		std::cout << "Inflated Rectangle Min: " << inflated_rect_min << std::endl;
		std::cout << "Inflated Rectangle Max: " << inflated_rect_max << std::endl;
		std::cout << "Actual Rectangle Min: " << rect_min << std::endl;
		std::cout << "Actual Rectangle Max: " << rect_max << std::endl;
		std::cout << "Inverse Velocity: " << inv_velocity << std::endl;
		std::cout << "Potential Collision Time 1: " << t1 << std::endl;
		std::cout << "Potential Collision Time 2: " << t2 << std::endl;
		std::cout << "t_min: " << t_min << std::endl;
		std::cout << "t_max: " << t_max << std::endl;
	}

};



class ArkanoidImpl : public Arkanoid
{
public:
	ArkanoidImpl();
	~ArkanoidImpl() override;
	void reset(const ArkanoidSettings& settings) override;

	void update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed) override;

	void handle_input(ImGuiIO& io) override;


	inline static Vect world_size = Vect(0.0f);
	inline static Vect world_to_screen = Vect(0.0f);

private:
	void draw(ImGuiIO& io, ImDrawList& draw_list) override;

	void handle_collisions(ArkanoidDebugData& debug_data, float elapsed);
	float check_screen_collision(const Ball& ball, ArkanoidDebugData& debug_data, float elapsed);
	float check_paddle_collision(const Ball& ball, const Paddle& paddle, ArkanoidDebugData& debug_data, float elapsed);
	float check_bricks_collision(const Ball& ball, const BricksManager& bricks_manager, ArkanoidDebugData& debug_data, float elapsed);

	int m_score;
	int m_lives;


	BricksManager& m_bricks_manager;


	Paddle m_paddle;
	Ball m_ball;

	//DEBUG
	Brick m_brick;


	//DEBUG
	std::vector<DebugForBall> deb;
	size_t max_deb_size = 5;
};
