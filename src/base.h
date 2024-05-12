#pragma once
#include <mathfu/rect.h>
#include <mathfu/vector.h>
#include <iostream>

using Rect = mathfu::Rect<float>;
using Vect = mathfu::Vector<float, 2>;


inline std::ostream& operator<<(std::ostream& os, const Vect& v) {
	os << "Vect(" << v.x << ", " << v.y << ")";
	return os;
}

#define IM_VEC2_CLASS_EXTRA                         \
        ImVec2(const Vect& f) { x = f.x; y = f.y; } \
        operator Vect() const { return Vect(x,y); }

#include <imgui.h>
