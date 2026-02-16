#include "cgl.hpp"
#include <cmath>


namespace cgl {

	bool Shape::IsMouseHovering() const {
		return GetBounds().Contains(Input::GetMousePosition());
	}

	void Triangle::Draw() {
		if (!visible) return;
		else if (!vg) {
			std::cerr << "Error: Trying to draw without NanoVG context!" << std::endl;
			return;
		}

		nvgSave(vg);

		nvgTranslate(vg, position.x, position.y);
		if (rotation != 0.0f) nvgRotate(vg, rotation * NVG_PI / 180.0f);

		nvgBeginPath(vg);
		nvgMoveTo(vg, p1.x, p1.y);
		nvgLineTo(vg, p2.x, p2.y);
		nvgLineTo(vg, p3.x, p3.y);
		nvgClosePath(vg);

		nvgFillColor(vg, nvgRGBA(color.r, color.g, color.b, color.a));
		nvgFill(vg);

		nvgRestore(vg);
	}

	void Triangle::SetPoints(Vector2 newP1, Vector2 newP2, Vector2 newP3) {
		p1 = newP1;
		p2 = newP2;
		p3 = newP3;
	}

	void Triangle::Scale(float scaleX, float scaleY) {
		p1.x *= scaleX; p1.y *= scaleY;
		p2.x *= scaleX; p2.y *= scaleY;
		p3.x *= scaleX; p3.y *= scaleY;
	}

	Bounds Triangle::GetBounds() const {
		Vector2 rp1 = RotatePoint(p1, rotation);
		Vector2 rp2 = RotatePoint(p2, rotation);
		Vector2 rp3 = RotatePoint(p3, rotation);

		float minX = std::min({ rp1.x, rp2.x, rp3.x });
		float minY = std::min({ rp1.y, rp2.y, rp3.y });
		float maxX = std::max({ rp1.x, rp2.x, rp3.x });
		float maxY = std::max({ rp1.y, rp2.y, rp3.y });

		return { position.x + minX, position.y + minY, maxX - minX, maxY - minY };
	}

	void Rectangle::Draw() {
		if (!visible) return;
		else if (!vg) {
			std::cerr << "Error: Trying to draw without NanoVG context!" << std::endl;
			return;
		}

		nvgSave(vg);

		nvgTranslate(vg, position.x, position.y);
		if (rotation != 0.0f) nvgRotate(vg, rotation * NVG_PI / 180.0f);

		nvgBeginPath(vg);
		nvgMoveTo(vg, p1.x, p1.y);
		nvgLineTo(vg, p2.x, p2.y);
		nvgLineTo(vg, p3.x, p3.y);
		nvgLineTo(vg, p4.x, p4.y);
		nvgClosePath(vg);

		nvgFillColor(vg, nvgRGBA(color.r, color.g, color.b, color.a));
		nvgFill(vg);

		nvgRestore(vg);
	}

	void Rectangle::SetPoints(Vector2 newP1, Vector2 newP2, Vector2 newP3, Vector2 newP4) {
		p1 = newP1;
		p2 = newP2;
		p3 = newP3;
		p4 = newP4;
	}

	void Rectangle::Scale(float scaleX, float scaleY) {
		p1.x *= scaleX;
		p1.y *= scaleY;

		p2.x *= scaleX;
		p2.y *= scaleY;

		p3.x *= scaleX;
		p3.y *= scaleY;

		p4.x *= scaleX;
		p4.y *= scaleY;
	}

	Bounds Rectangle::GetBounds() const {
		Vector2 rp1 = RotatePoint(p1, rotation);
		Vector2 rp2 = RotatePoint(p2, rotation);
		Vector2 rp3 = RotatePoint(p3, rotation);
		Vector2 rp4 = RotatePoint(p4, rotation);

		float minX = std::min({ rp1.x, rp2.x, rp3.x, rp4.x });
		float minY = std::min({ rp1.y, rp2.y, rp3.y, rp4.y });
		float maxX = std::max({ rp1.x, rp2.x, rp3.x, rp4.x });
		float maxY = std::max({ rp1.y, rp2.y, rp3.y, rp4.y });

		return { position.x + minX, position.y + minY, maxX - minX, maxY - minY };
	}

	void Circle::Draw() {
		if (!visible) return;
		else if (!vg) {
			std::cerr << "Error: Trying to draw without NanoVG context!" << std::endl;
			return;
		}

		nvgSave(vg);

		nvgTranslate(vg, position.x, position.y);
		if (rotation != 0.0f) nvgRotate(vg, rotation * NVG_PI / 180.0f);

		nvgBeginPath(vg);
		nvgCircle(vg, 0, 0, radius);
		nvgFillColor(vg, nvgRGBA(color.r, color.g, color.b, color.a));
		nvgFill(vg);

		nvgRestore(vg);
	}

	void Circle::Scale(float scaleX, float scaleY) {
		float scale = (scaleX + scaleY) / 2.0f;

		radius *= scale;
	}

	Bounds Circle::GetBounds() const {
		return {
			position.x - radius,
			position.y - radius,
			radius * 2.0f,
			radius * 2.0f
		};
	}

	void Ellipse::Draw() {
		if (!visible) return;
		else if (!vg) {
			std::cerr << "Error: Trying to draw without NanoVG context!" << std::endl;
			return;
		}

		nvgSave(vg);

		nvgTranslate(vg, position.x, position.y);
		if (rotation != 0.0f) nvgRotate(vg, rotation * NVG_PI / 180.0f);

		nvgBeginPath(vg);
		nvgEllipse(vg, 0, 0, radiusX, radiusY);
		nvgFillColor(vg, nvgRGBA(color.r, color.g, color.b, color.a));
		nvgFill(vg);

		nvgRestore(vg);
	}

	void Ellipse::Scale(float scaleX, float scaleY) {
		radiusX *= scaleX;
		radiusY *= scaleY;
	}

	Bounds Ellipse::GetBounds() const {
		float absCos = std::abs(cos(rotation * NVG_PI / 180.0f));
		float absSin = std::abs(sin(rotation * NVG_PI / 180.0f));
		float w = radiusX * absCos + radiusY * absSin;
		float h = radiusX * absSin + radiusY * absCos;
		return { position.x - w, position.y - h, w * 2, h * 2 };
	};

}