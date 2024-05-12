#pragma once
#include "Entity.hpp"



class Ball : public Entity
{
public:
	~Ball() override;
	Ball();

	static int get_instances_amount();

	void update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed) override;
	void draw(ImDrawList& draw_list, const Vect& world_to_screen) override;

	//setting and getting parameters
	void set_properties(const ArkanoidSettings& settings, const Vect& direction = { 0.f,0.f });
	void set_radius(float radius);
	float get_radius() const;



	//paddle interaction
	void attach_to_paddle(Paddle& paddle);
	bool is_attached_to_paddle() const;
	void on_edge_hit(ArkanoidDebugData& debug_data, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time) override;
	void on_paddle_collision(ArkanoidDebugData& debug_data, Paddle& paddle, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time) override;
	void on_brick_collision(ArkanoidDebugData& debug_data, Brick& brick, float elapsed, const Vect& collision_point, const Vect& collision_normal, float collision_time) override;
	void launch();
	void set_position_on_paddle();
	void reflect_velocity(const Vect& normal);
	static void add_debug_hit(ArkanoidDebugData& debug_data, const Vect& world_pos, const Vect& normal);
	void draw_trajectory(ImDrawList& draw_list, const Vect& world_to_screen) const;

	Vect old_pos{};
	Vect new_post{};
private:
	float m_radius;
	float m_attached_pos_offset;

	Paddle* m_attached_paddle;
	inline static int m_instances_count = 0;

	bool m_is_launched;

	std::vector<Vect> m_trajectory_history;
	size_t m_max_history_size = 50;


};



