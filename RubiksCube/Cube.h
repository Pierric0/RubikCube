#pragma once
#include "CubieRenderer.h"
#include <glm/ext/quaternion_float.hpp>
class Cube
{
	struct Coord {
		int x, y, z;
		Coord(int X, int Y, int Z) {
			x = X;
			y = Y;
			z = Z;
		}
		//Coord() {}
	};
public:
	
	Cube(int x, int y, int z);
	void Initialize();
	void RenderCube(glm::mat4 compound);
	glm::quat CreateRotateQuat(const float angle, glm::vec3 axis);
	Coord translateCoord;
	Coord rotateCoord;
	//glm::quat MatToQuat(const glm::mat4& matrix);


private:
	glm::quat cubeRotation;
	static CubieRenderer cubieRenderer;
	const static float offset;
	const static float pi;
};

