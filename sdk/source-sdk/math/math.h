#pragma once
#include <cmath>

#include "vector.h"

namespace math
{
	constexpr float PI_F = 3.14159265358979323846f;
	constexpr double PI_D = 3.14159265358979323846;
	constexpr float RAD_PI_F = 57.295779513082f;

	template <typename T>
	T rad2deg(T x)
	{
		return static_cast<T>(static_cast<double>(x) * (180.0 / PI_D));
	}

	template <typename T>
	T deg2rad(T x)
	{
		return static_cast<T>(static_cast<double>(x) * (PI_D / 180.0));
	}

	void angle_to_vectors(const q_angle& ang, c_vector& forward, c_vector& right, c_vector& up);
	void angle_to_vector(const q_angle& ang, c_vector& forward);
	void vector_to_angle(const c_vector& forward, q_angle& out);
	void vector_transform(const c_vector& vector, const matrix3x4& matrix, c_vector& out);
	float normalize_yaw(float yaw);
	float normalize_pitch(float pitch);
	q_angle calc_angle(const c_vector& from, const c_vector& to);
	void vector_rotate(const c_vector& in, const c_vector& axis, float angle, c_vector& out);

	inline void angle_matrix(const q_angle& angles, const c_vector& position, matrix3x4& out)
	{
		c_vector forward, right, up;
		angle_to_vectors(angles, forward, right, up);

		out[0][0] = forward.x; out[0][1] = right.x; out[0][2] = up.x; out[0][3] = position.x;
		out[1][0] = forward.y; out[1][1] = right.y; out[1][2] = up.y; out[1][3] = position.y;
		out[2][0] = forward.z; out[2][1] = right.z; out[2][2] = up.z; out[2][3] = position.z;
	}

	inline void normalize_angle(q_angle& ang)
	{
		// pitch
		ang.x = std::fmod(ang.x, 360.0f);
		if (ang.x > 180.0f) ang.x -= 360.0f;
		if (ang.x < -180.0f) ang.x += 360.0f;

		// yaw
		ang.y = std::fmod(ang.y, 360.0f);
		if (ang.y > 180.0f) ang.y -= 360.0f;
		if (ang.y < -180.0f) ang.y += 360.0f;

		// roll
		ang.z = std::fmod(ang.z, 360.0f);
		if (ang.z > 180.0f) ang.z -= 360.0f;
		if (ang.z < -180.0f) ang.z += 360.0f;
	}
}