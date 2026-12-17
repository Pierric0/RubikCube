#pragma once
#include "CubieRenderer.h"
#include "GameInterface.h"
#include "InputSystem.h"
#include "Cube.h"
#include <glm/ext/quaternion_float.hpp>
#include <glm/vec3.hpp>
#include <string>

class CompoundCube : public GameInterface
{
	
	struct Sides {
		std::string name;
		glm::vec3 direction;
		Sides(std::string Name, glm::vec3 Direction)
		{
			name = Name;
			direction = Direction;
		}
	};

public:

	virtual void Initialize(GLFWwindow* window);
	virtual void Render(float aspectRatio);
	virtual void ClearResources();
	virtual void Update(double deltaTime);



private:
	InputSystem m_input;
	glm::quat m_orientationQuaternion;
	std::vector<Cube> m_cubePositions;
	const glm::vec3 frontSideVec = glm::vec3(0, 0, -1);
	const glm::vec3 upSideVec = glm::vec3(0, 1, 0);
	std::vector<Sides> sides;
	Sides* frontSide = nullptr;
	Sides* upSide = nullptr;
	void FindFrontSide();
	
};



