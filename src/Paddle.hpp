#pragma once
#include "Entity.hpp"

class Paddle final : public Entity
{
public:
	Paddle();


	void set_properties(float speed, float width);
	bool is_attachable() const;

	void update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed) override;
	void draw(ImDrawList& draw_list, const Vect& world_to_screen) override;
private:

	bool m_attachable;
};


