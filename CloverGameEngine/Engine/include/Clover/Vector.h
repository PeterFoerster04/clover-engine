#pragma once
#include "GlmTransformMath.h"

//basic glm vector wrapper
struct Vector
{


	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;

	Vector() = default;
	
	Vector(const float x,const float y,const float z) : X(x),Y(y),Z(z)
	{
		
	}
	Vector(const glm::vec3& vector) : X(vector.x), Y(vector.y), Z(vector.z)
	{
		
	}
	Vector(const float scalar) : X(scalar), Y(scalar), Z(scalar)
	{

	}
		
	

	//operations

	Vector operator+(const Vector& other) const {
		return Vector(X + other.X, Y + other.Y, Z + other.Z);
	}

	Vector& operator+=(const Vector& other) {
		X += other.X;
		Y += other.Y;
		Z += other.Z;
		return *this;
	}
	bool Equals(const Vector& other, float epsilon = 1e-5f) const {
		return std::abs(X - other.X) < epsilon &&
			std::abs(Y - other.Y) < epsilon &&
			std::abs(Z - other.Z) < epsilon;
	}

	bool operator==(const Vector& other) const {
		return Equals(other);
	}
	
	float Length() const { return glm::length(ToGlmVec()); }

	Vector Normalize() const {
		glm::vec3 norm = glm::normalize(ToGlmVec());
		return { norm };
	}

	//conversions between glm and glm vector wrapper

	static Vector GlmVecToVector(const glm::vec3& vec)
	{
		return { vec.x, vec.y, vec.z };
	}

	static glm::vec3 VectorToGlmVec(const Vector& vec)
	{

		return {vec.X, vec.Y, vec.Z};
	}

	glm::vec3 ToGlmVec() const
	{
		return { X,Y,Z };
	}
	glm::vec3 ToGlmVec()
	{
		return { X,Y,Z };
	}

	Vector operator*(float scalar) const {
		return Vector(X * scalar, Y * scalar, Z * scalar);
	}

};
