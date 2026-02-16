#include "cgl_time.hpp"
#include <thread>


namespace cgl {
	void Time::WaitForSeconds(double seconds) {
		std::this_thread::sleep_for(std::chrono::duration<double>(seconds));
	}

	void Time::Timer::Start() {
		elapsed = 0.0;
		done = false;
		running = true;
	}

	void Time::Timer::Stop() {
		running = false;
	}

	void Time::Timer::Update() {
		if (!running || done) return;

		elapsed += cgl::Time::DeltaTime();
		if (elapsed >= duration) {
			done = true;
			running = false;
			if (callback) callback();
		}
	}
}