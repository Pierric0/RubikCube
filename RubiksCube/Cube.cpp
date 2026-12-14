#include "Cube.h"
#include "CubieRenderer.h"
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <iostream>

CubieRenderer Cube::cubieRenderer;
const float Cube::offset = 1.1f;
const float Cube::pi = 3.14159;


Cube::Cube(int x, int y, int z) : translateCoord(x,y,z), rotateCoord(x,y,z)
{

	cubeRotation = glm::quat(1.0f, glm::vec3(0.0f, 0.0f, 0.0f));
}

void Cube::Initialize()
{
	cubieRenderer.Initialize();
}

void Cube::RenderCube(glm::mat4 transform)
{
	transform *= glm::mat4_cast(cubeRotation);

	transform = glm::translate(transform, glm::vec3((translateCoord.x) * offset, (translateCoord.y) * offset, (translateCoord.z) * offset));
	
	cubieRenderer.Render(transform);
}


glm::quat Cube::CreateRotateQuat(const float angle, glm::vec3 axis)
{
	float radian = angle * pi/180;
	float real = cos(radian/2);
	for (int i = 0; i < 3; i++)
	{
		axis[i] = sin(radian/2) * axis[i];
	}
	return glm::quat(real,axis);
}

void Cube::Rotate(float degree, Axis axis)
{
	glm::vec3 rotationAngle;
	switch (axis)
	{
	case Axis::X:
		rotationAngle = glm::vec3(1.0f, 0.0f, 0.0f);
		UpdateRotateCoord(rotateCoord.y, rotateCoord.z, degree);
		break;
	case Axis::Y:
		rotationAngle = glm::vec3(0.0f, 1.0f, 0.0f);
		UpdateRotateCoord(rotateCoord.z, rotateCoord.x, degree);
		break;
	case Axis::Z:
		rotationAngle = glm::vec3(0.0f, 0.0f, 1.0f);
		UpdateRotateCoord(rotateCoord.x, rotateCoord.y, degree);
		break;
	default:
		throw std::invalid_argument("Axis does not exist");
	}
	
	glm::quat testRotation = CreateRotateQuat(degree, rotationAngle);	
	cubeRotation = testRotation * cubeRotation;
}

void Cube::UpdateRotateCoord(int& firstCoord, int& secondCoord, const float& degree)
{
	int sinusDegree;
	if (degree > 0) {
		sinusDegree = 1;
	}
	else
	{
		sinusDegree = -1;
	}

	int tempCoord = firstCoord;
	firstCoord = -1 * sinusDegree * secondCoord;
	secondCoord = sinusDegree * tempCoord;
}

void Cube::ResetRotateCoord()
{
	rotateCoord.x = translateCoord.x;
	rotateCoord.y = translateCoord.y;
	rotateCoord.z = translateCoord.z;
}
