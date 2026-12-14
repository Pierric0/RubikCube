#pragma once
#include "CubieRenderer.h"
#include <glm/ext/quaternion_float.hpp>
enum class Axis {
	X,
	Y,
	Z
};

class Cube
{
	struct Coord {
		int x, y, z;
		Coord(int X, int Y, int Z) {
			x = X;
			y = Y;
			z = Z;
		}

	};
	
public:
	
	Cube(int x, int y, int z);
	void Initialize();
	void RenderCube(glm::mat4 compound);
	glm::quat CreateRotateQuat(const float angle, glm::vec3 axis);
	void Rotate(float degree, Axis rotationAngle);
	void UpdateRotateCoord(int& firstCoord, int& secondCoord, const float& degree);
	void ResetRotateCoord();
	Coord rotateCoord;

private:

	Coord translateCoord;
	glm::quat cubeRotation;
	static CubieRenderer cubieRenderer;
	const static float offset;
	const static float pi;
};



