#pragma once
#include <cmath>
#include "Vec3.h"

const float PI = 3.14159265f;

struct Mat4
{
	float m[16];

	Mat4()
	{
		for (int i = 0; i < 16; i++)
		{
			m[i] = 0.0f;
		}
	}

	static Mat4 identity()
	{
		Mat4 mat4;
		for (int col = 0; col < 4; col++)
		{
			for (int row = 0; row < 4; row++)
			{
				if (col == row)
				{
					mat4.m[col * 4 + row] = 1.0f;
				}
			}
		}

		return mat4;
	}

	static Mat4 translate(Vec3 trans)
	{
		Mat4 mat4 = identity();
		mat4.m[12] = trans.x;
		mat4.m[13] = trans.y;
		mat4.m[14] = trans.z;

		return mat4;
	}

	static Mat4 scale(Vec3 scale)
	{
		Mat4 mat4 = identity();
		mat4.m[0] = scale.x;
		mat4.m[5] = scale.y;
		mat4.m[10] = scale.z;

		return mat4;
	}

	static Mat4 rotateZ(float rad)
	{
		float c = std::cos(rad);
		float s = std::sin(rad);
		Mat4 mat4 = identity();
		mat4.m[0] = c;
		mat4.m[1] = s;
		mat4.m[4] = -s;
		mat4.m[5] = c;

		return mat4;
	}

	static Mat4 rotateY(float rad)
	{
		float c = std::cos(rad);
		float s = std::sin(rad);
		Mat4 mat4 = identity();
		mat4.m[0] = c;
		mat4.m[2] = -s;
		mat4.m[8] = s;
		mat4.m[10] = c;

		return mat4;
	}

	static Mat4 rotateX(float rad)
	{
		float c = std::cos(rad);
		float s = std::sin(rad);
		Mat4 mat4 = identity();
		mat4.m[5] = c;
		mat4.m[6] = s;
		mat4.m[9] = -s;
		mat4.m[10] = c;

		return mat4;
	}

	static Mat4 perspective(float fovY, float aspect, float nearZ, float farZ)
	{
		float f = 1.0f / tan(fovY / 2.0f);
		float A = (farZ + nearZ) / (nearZ - farZ);
		float B = 2.0f * farZ * nearZ / (nearZ - farZ);
		Mat4 mat4 = identity();
		mat4.m[0] = f / aspect;
		mat4.m[5] = f;
		mat4.m[10] = A;
		mat4.m[11] = -1.0f;
		mat4.m[14] = B;
		mat4.m[15] = 0;

		return mat4;
	}
};

inline Mat4 operator* (const Mat4& a, const Mat4& b)
{
	Mat4 returnMat4;
	for (int col = 0; col < 4; col++)
	{
		for (int row = 0; row < 4; row++)
		{
			float sum = 0.0f;
			for (int k = 0; k < 4; k++)
			{
				sum += a.m[k * 4 + row] * b.m[col * 4 + k];
			}
			
			returnMat4.m[col * 4 + row] = sum;
		}
	}

	return returnMat4;
}

inline Mat4 transpose(const Mat4& mat4)
{
	Mat4 returnMat4;
	for (int col = 0; col < 4; col++)
	{
		for (int row = 0; row < 4; row++)
		{
			returnMat4.m[col * 4 + row] = mat4.m[row * 4 + col];

		}
	}

	return returnMat4;
}

inline Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up)
{
	Vec3 f = normalize(target - eye);
	Vec3 r = normalize(cross(f, up));
	Vec3 u = cross(r, f);

	Mat4 rotation = Mat4::identity();
	rotation.m[0] = r.x;
	rotation.m[1] = r.y;
	rotation.m[2] = r.z;
	rotation.m[4] = u.x;
	rotation.m[5] = u.y;
	rotation.m[6] = u.z;
	rotation.m[8] = f.x * -1.0f;
	rotation.m[9] = f.y * -1.0f;
	rotation.m[10] = f.z * -1.0f;

	return transpose(rotation) * Mat4::translate(eye * -1.0f);
}

inline Vec3 transformPoint(const Mat4& mat4, const Vec3& vec3)
{
	float vecArray[] = { vec3.x, vec3.y, vec3.z, 1 };
	float retArray[] = { 0, 0, 0 };
	
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			retArray[i] += mat4.m[j * 4 + i] * vecArray[j];
		}
	}

	return Vec3(retArray[0], retArray[1], retArray[2]);
}

inline Vec3 projectPoint(const Mat4& mat4, const Vec3& vec3)
{
	float vecArray[] = { vec3.x, vec3.y, vec3.z, 1 };
	float retArray[] = { 0, 0, 0, 0 };

	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			retArray[i] += mat4.m[j * 4 + i] * vecArray[j];
		}
	}

	retArray[0] /= retArray[3];
	retArray[1] /= retArray[3];
	retArray[2] /= retArray[3];

	return Vec3(retArray[0], retArray[1], retArray[2]);
}