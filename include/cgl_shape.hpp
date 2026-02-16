#pragma once
#include <nanovg.h>
#include "cgl_vector.hpp"
#include "cgl_color.hpp"
#include "cgl_bounds.hpp"

namespace cgl {

    class Shape {
    protected:
        NVGcontext* vg;
        Color color;
        bool visible = true;
        Vector2 position;
        float rotation = 0.0f;
        bool alive = true;
    public:
        struct MoveDirection {
            float x = 0;
            float y = 0;
            Shape* owner = nullptr;

            void Stop() { x = 0; y = 0; }

            cgl::Vector2 ToVector2() const { return cgl::Vector2{ x, y }; }
        };

        MoveDirection moveDir;

        explicit Shape(NVGcontext* vg, Vector2 position, Color color)
            : vg(vg), color(color), position(position) {
            moveDir.owner = this;
        }

        virtual ~Shape() = default;

        virtual void Draw() = 0;
        virtual void Scale(float scaleX, float scaleY) = 0;

        virtual Bounds GetBounds() const = 0;

        bool IsMouseHovering() const;

        void Show() { visible = true; }
        void Hide() { visible = false; }

        void SetColor(const Color& newColor) { color = newColor; }

        void MoveUp(float amount) {
            if (!alive) return;
            position.y -= amount;
            moveDir.x = 0;
            moveDir.y = -amount;
        }
        void MoveDown(float amount) { 
			if (!alive) return;
            position.y += amount;
            moveDir.x = 0;
            moveDir.y = amount;
        }
        void MoveLeft(float amount) { 
			if (!alive) return;
            position.x -= amount;
            moveDir.x = -amount;
            moveDir.y = 0;
        }
        void MoveRight(float amount) { 
            if (!alive) return;
            position.x += amount;
            moveDir.x = amount;
            moveDir.y = 0;
        }

        void SetRotation(float angle) { rotation = angle; }
        void Rotate(float amount) { rotation += amount; }
        float GetRotation() { return rotation; }

        void SetPosition(Vector2 newPos) { position = newPos; }
        Vector2 GetPosition() { return position; }
        const Vector2 GetPosition() const { return position; };

        MoveDirection& GetMoveDirection() { return moveDir; }

        Vector2 RotatePoint(const Vector2& point, float angleDeg) const {
            float rad = angleDeg * NVG_PI / 180.0f;
            float cosA = cos(rad);
            float sinA = sin(rad);
            return {
                point.x * cosA - point.y * sinA,
                point.x * sinA + point.y * cosA
            };
        }
        
        virtual void Destroy() { visible = false; alive = false; moveDir.Stop(); }
		bool isAlive() const { return alive; }

    };

    class Triangle : public Shape {
    public:
        Triangle(
            NVGcontext* vg,
            Vector2 position,
            Vector2 p1,
            Vector2 p2,
            Vector2 p3,
            Color color
        )
            : Shape(vg, position, color), p1(p1), p2(p2), p3(p3) {
        }

        void Draw() override;
        void Scale(float scalex, float ScaleY) override;

        Bounds GetBounds() const override;

        void SetPoints(Vector2 newP1, Vector2 newP2, Vector2 newP3);

    private:
        Vector2 p1, p2, p3;
    };

    class Rectangle : public Shape {
    public:
        Rectangle(
            NVGcontext* vg,
            Vector2 position,
            Vector2 p1,
            Vector2 p2,
            Vector2 p3,
            Vector2 p4,
            Color color
        )
            : Shape(vg, position, color), p1(p1), p2(p2), p3(p3), p4(p4) {
        }

        void Draw() override;
        void Scale(float scaleX, float scaleY) override;

        Bounds GetBounds() const override;

        void SetPoints(Vector2 newP1, Vector2 newP2, Vector2 newP3, Vector2 newP4);

    private:
        Vector2 p1, p2, p3, p4;
    };

    class Circle : public Shape {
    public:
        Circle(
            NVGcontext* vg,
            Vector2 position,
            float radius,
            Color color
        )
            : Shape(vg, position, color), radius(radius) {
        }

        void Draw() override;

        Bounds GetBounds() const override;

        void SetRadius(float newRadius) { radius = newRadius; }
        float GetRadius() { return radius; }
        void Scale(float scaleX, float scaleY) override;

    private:
        float radius;
    };

    class Ellipse : public Shape {
    public:
        Ellipse(
            NVGcontext* vg,
            Vector2 position,
            float radiusX,
            float radiusY,
            Color color
        )
            : Shape(vg, position, color), radiusX(radiusX), radiusY(radiusY) {
        }

        void Draw() override;

        Bounds GetBounds() const override;

        void SetRadius(float newRadiusX, float NewRadiusY) { radiusX = newRadiusX, radiusY = NewRadiusY; }
        float GetRadius() { return radiusX, radiusY; }
        void Scale(float scaleX, float scaleY) override;

    private:
        float radiusX,  radiusY;
    };

    class ShapePremade {
    public:
        static Triangle DefaultTriangle(NVGcontext* vg, Vector2 position, Color color) {
            return Triangle(
                vg,
                position,
                { 0, -25 },
                { -25, 25 },
                { 25, 25 },
                color
            );
        }

        static Rectangle DefaultSquare(NVGcontext* vg, Vector2 position, Color color) {
            return Rectangle(
                vg,
                position,
                { -25, -25 },
                { 25, -25 },
                { 25,  25 },
                { -25,  25 },
                color
            );
        }

        static Ellipse DefaultEllipse(NVGcontext* vg, Vector2 position, Color color) {
            return Ellipse(
                vg,
                position,
                25,
                20,
                color
            );
        }
    };

}
