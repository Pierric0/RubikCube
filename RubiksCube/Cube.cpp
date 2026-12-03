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
		break;
	case Axis::Y:
		rotationAngle = glm::vec3(0.0f, 1.0f, 0.0f);
		break;
	case Axis::Z:
		rotationAngle = glm::vec3(0.0f, 0.0f, 1.0f);
		break;
	default:
		throw std::invalid_argument("Axis does not exist");
	}
	
	glm::quat testRotation = CreateRotateQuat(degree, rotationAngle);	
	cubeRotation = testRotation * cubeRotation;
	
	//hier setzen wir die rotateCoord neu 
	int sinusDegree;
	if (degree > 0) {
		sinusDegree = 1;
	}
	else
	{
		sinusDegree = -1;
	}

		

	/*if (rotateCoord.x == 0) {
		glm::quat newRotation = CreateRotateQuat(90, glm::vec3(1.0f, 0.0f, 0.0f));	// (0,0,0) -> (0,2,0) -> (0,2,2) -> (0,0,2) ->  /\ (-1,-1) -> (1,-1) -> (1,1) -> (-1,1) ->
																					// (0,1,0) -> (0,2,1) -> (0,1,1) -> (0,0,1) ->
		cubeRotation = newRotation * cubeRotation;
	}*/
}


// (-1,-1,-1) ist unten rechts vorne. x nach links, y nach oben, z nach hinten

//ist tatsächlich so gewollt damit wir die cubeplätze uns merken können (B variante)
		//glm::mat4 compound = globalTransformation; //A
		//glm::mat4 compound = glm::translate(globalTransformation, glm::vec3((i - 1) * offset, (j - 1) * offset, (k - 1) * offset)); //B

		/*if (j == 2 && i != 0 || i == 0 && k == 0) {

			compound = glm::rotate(compound, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));


		}
		*/
		/*if (cube.x == 0) {
			compound = glm::rotate(compound, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		}*/

		//compound = glm::rotate(compound, glm::radians(45.0f) * (cubePosition.x % 2), glm::vec3(1.0f, 0.0f, 0.0f));
		//compound = glm::rotate(compound, glm::radians(90.0f) * (j % 2), glm::vec3(0.0f, 1.0f, 0.0f));
		//compound = glm::rotate(compound, glm::radians(90.0f) * (k % 2), glm::vec3(0.0f, 0.0f, 1.0f));
		// i geht nach links, j nach oben, und k nach hinten (also ist 0,0,0 der cube der unten rechts ganz vorne ist)


		//compound = glm::translate(compound, glm::vec3((cubePosition.x - 1) * offset, (cubePosition.y - 1) * offset, (cubePosition.z - 1) * offset)); //Verschiebt die Cubie dann tatsächlich vom local Space in den global Space //A

//m_cubieRenderer.Render(compound);