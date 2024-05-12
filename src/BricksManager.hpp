#pragma once

#include <list>

#include "Brick.hpp"

class BricksManager
{
public:

	static BricksManager& get_instance();
	void set_bricks_settings(const ArkanoidSettings& settings);
	void draw(ImDrawList& draw_list, const Vect& world_to_screen) const;


	void check_collisions(Ball& ball, Vect& normal);

	std::list<Brick>& get_bricks();
private:
	//DEBUG
	std::list<Brick> m_bricks;

	float m_initial_upper_padding;
	float m_initial_side_padding;


	ImColor m_start_colour;
	ImColor m_end_colour;
	ImColor interpolate_colour(const ImColor& start, const ImColor& end, float t);

	BricksManager();
	~BricksManager();
};

