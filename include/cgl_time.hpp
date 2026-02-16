#pragma once
#include "cgl_window.hpp"
#include <iostream>
#include <functional>
#include <chrono>

namespace cgl {
	class Time {
	public:
		void WaitForSeconds(double seconds);

		static double DeltaTime() {
			return Window::GetDeltaTime();
		}

		static double FPS() {
			return Window::GetFPS();
		}

		class Timer {
			double duration;
			double elapsed = 0.0;
			bool running = false;
			bool done = false;
			std::function<void()> callback;

		public:
			Timer(double seconds, std::function<void()> cb) : duration(seconds), callback(cb) {}

			void Start();
			void Stop();
			void Update();
			bool finished() const { return done; }
			bool Running() const { return running; }
		};
	};
}