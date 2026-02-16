#include "cgl.hpp"
#include <iostream>
#include <string>

using namespace cgl;


Window window(800, 600, "Test");

Rectangle square = ShapePremade::DefaultSquare(window.GetVGContext(), { 400, 300 }, Color::Magenta);

Circle coin(window.GetVGContext(), { 300, 200 }, 20, Color::Yellow);

void movement() {
	if (Input::IsKeyDown(Key::W)) {
		square.MoveUp(2);
	}
	if (Input::IsKeyDown(Key::S)) {
		square.MoveDown(2);
	}
	if (Input::IsKeyDown(Key::A)) {
		square.MoveLeft(2);
	}
	if (Input::IsKeyDown(Key::D)) {
		square.MoveRight(2);
	}
}

void coinTouch() {
	if (square.GetBounds().Intersects(coin.GetBounds())) {
		std::cout << "Coin collected!" << std::endl;
		coin.SetPosition(cgl::Random::GetVector(window));
	}
}

int main() {

	Input::SetWindow(window.GetHandle());

	while (!window.ShouldClose()) {
		window.ClearColorBufferBit();
		window.PollEvents();

		Draw::BeginDraw(window);

		square.Draw();
		coin.Draw();

		movement();
		coinTouch();

		Draw::EndDraw(window);

		window.SwapBuffers();
	}
}