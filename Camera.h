#pragma once
#include <iostream>
#include "Vector2.h"
#include "Timer.h"

class Camera
{
public:
	Camera() {
		timer_shake.set_one_shot(true);
		timer_shake.set_callback([&]() {
			is_shaking = false;
			reset();
			});
	}
	~Camera() = default;

	const Vector2& getPos() const {
		return pos;
	}

	void reset() {
		pos.x = 0;
		pos.y = 0;
	}

	void setPos(float x, float y) {
		pos.x = x;
		pos.y = y;
	}

	void onUpdate(float delta) {
		timer_shake.on_update(delta);

		if (is_shaking)
		{
			pos.x += (-50 + rand() % 100) / 50.0f * shaking_strength;
			pos.y += (-50 + rand() % 100) / 50.0f * shaking_strength;
		}
	}

	void shake(float strength, float duration) {
		is_shaking = true;
		shaking_strength = strength;

		timer_shake.set_wait_time(duration);
		timer_shake.restart();
	}

private:
	Vector2 pos;
	Timer timer_shake;
	bool is_shaking = false;
	float shaking_strength = 0;
};