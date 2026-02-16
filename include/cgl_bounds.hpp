#pragma once
#include "cgl_vector.hpp"

namespace cgl {
	struct Bounds {
		float x;
		float y;
		float width;
		float height;

		bool Contains(Vector2 point) const {
			return point.x >= x && point.x <= x + width &&
				point.y >= y && point.y <= y + height;
		}

		bool Intersects(const Bounds& other) const {
			return !(x + width < other.x ||
				x > other.x + other.width ||
				y + height < other.y ||
				y > other.y + other.height);
		}
	};
}