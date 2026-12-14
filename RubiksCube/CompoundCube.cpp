#include "CompoundCube.h"
#include <GLFW/glfw3.h>
#include <glm/ext/quaternion_float.hpp>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <iostream>
#include <string>
#include <glm/gtx/string_cast.hpp>


void CompoundCube::Initialize(GLFWwindow* window)
{
	m_input.SetWindow(window);
	m_input.ObserveKey(GLFW_KEY_SPACE);
	m_input.ObserveKey(GLFW_KEY_D);
	m_input.ObserveKey(GLFW_KEY_A);
	m_input.ObserveKey(GLFW_KEY_W);
	m_input.ObserveKey(GLFW_KEY_S);
	m_input.ObserveKey(GLFW_KEY_E);
	m_input.ObserveKey(GLFW_KEY_Q);
	m_input.ObserveKey(GLFW_KEY_KP_DECIMAL);
	m_input.ObserveKey(GLFW_KEY_KP_1);
	m_input.ObserveKey(GLFW_KEY_KP_3);
	m_input.ObserveKey(GLFW_KEY_KP_4);
	m_input.ObserveKey(GLFW_KEY_KP_6);
	m_input.ObserveKey(GLFW_KEY_KP_7);
	m_input.ObserveKey(GLFW_KEY_KP_9);
	m_input.ObserveKey(GLFW_KEY_KP_0);
	m_input.ObserveKey(GLFW_KEY_LEFT);
	m_input.ObserveKey(GLFW_KEY_RIGHT);
	m_input.ObserveKey(GLFW_KEY_UP);
	m_input.ObserveKey(GLFW_KEY_DOWN);

	

	for (int i = -1; i < 2; ++i)
	{
		for (int j = -1; j < 2; ++j)
		{
			for (int k = -1; k < 2; ++k)
			{
				m_cubePositions.push_back(Cube(i, j, k));
			}
		}
	}
	m_cubePositions[0].Initialize();
}

void CompoundCube::Render(float aspectRatio)
{
	glm::mat4 globalTransformation = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f) * // zuständig ein 3d objekt auf einem 2d bildschirm perspektivisch anzuzeigen : Projection-Matrix
		glm::lookAt(glm::vec3(0.0f, 0.0f, -9.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)) * // zuständig die Kamera zu setzen (theoretisch dreht und verschiebt das hier auch den Cube aber man kann sich vorstellen das die Kamera hier gesetzt wird) : View-Matrix
		glm::mat4_cast(m_orientationQuaternion); // zuständig den würfel aus dem local space in den global Space zu drehen (dadurch das wir quaternions benutzen casten wir das einfach auf eine matrix anstatt hier extra rotation() auszuführen) (translation wird später im code, tatsächlich aber durch rechts nach links regel früher, durchgeführt) : Modell-Matrix

	for (Cube& cube : m_cubePositions)
	{
		cube.RenderCube(globalTransformation);
	}
}


void CompoundCube::ClearResources()
{

}

void CompoundCube::Update(double deltaTime)
{
	m_input.Update();
	if (m_input.WasKeyPressed(GLFW_KEY_SPACE))
	{
		m_orientationQuaternion = glm::quat(1.0f, glm::vec3(0.0f, 0.0f, 0.0f));
	}

	//Horizontale Drehungen
	if (m_input.WasKeyPressed(GLFW_KEY_KP_9))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.y == 1)
			{
				cube.Rotate(90, Axis::Y);	// (-1,1,-1	
																// (0,2,0) -> (0,2,2) -> (2,2,2) -> (2,2,0) ->
																// (1,2,0) -> (0,2,1) -> (1,2,2) -> (2,2,1) ->
			}
		}
	}

	if (m_input.WasKeyPressed(GLFW_KEY_KP_DECIMAL))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.y == -1)
			{
				cube.Rotate(90, Axis::Y);	// (0,0,0) -> (0,0,2) -> (2,0,2) -> (2,0,0) ->
																// (1,0,0) -> (0,0,1) -> (1,0,2) -> (2,0,1) ->
			}
		}
	}

	if (m_input.WasKeyPressed(GLFW_KEY_KP_7))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.y == 1)
			{
				cube.Rotate(-90, Axis::Y);	// <- (0,2,0) <- (0,2,2) <- (2,2,2) <- (2,2,0) 
																// <- (1,2,0) <- (0,2,1) <- (1,2,2) <- (2,2,1) 
			}
		}
		
	}

	if (m_input.WasKeyPressed(GLFW_KEY_KP_0))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.y == -1)
			{
				cube.Rotate(-90, Axis::Y);	// <- (0,0,0) <- (0,0,2) <- (2,0,2) <- (2,0,0) 
																// <- (1,0,0) <- (0,0,1) <- (1,0,2) <- (2,0,1) 
			}
		}

	}
	//Ende Horizontal Drehungen

	//Face Drehungen
	if (m_input.WasKeyPressed(GLFW_KEY_RIGHT))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.z == -1)
			{
				cube.Rotate(90, Axis::Z);
			}
		}

	}

	if (m_input.WasKeyPressed(GLFW_KEY_DOWN))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.z == 1)
			{
				cube.Rotate(90, Axis::Z);
			}
		}

	}

	if (m_input.WasKeyPressed(GLFW_KEY_LEFT))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.z == -1)
			{
				cube.Rotate(-90, Axis::Z);
			}
		}

	}

	if (m_input.WasKeyPressed(GLFW_KEY_UP))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.z == 1)
			{
				cube.Rotate(-90, Axis::Z);
			}
		}

	}
	//Ende Face Drehungen

	//Senkrechte Drehungen
	if (m_input.WasKeyPressed(GLFW_KEY_KP_4))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.x == 1)
			{
				cube.Rotate(90, Axis::X);
			}
		}

	}

	if (m_input.WasKeyPressed(GLFW_KEY_KP_6))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.x == -1)
			{
				cube.Rotate(90, Axis::X);
			}
		}

	}

	if (m_input.WasKeyPressed(GLFW_KEY_KP_1))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.x == 1)
			{
				cube.Rotate(-90, Axis::X);
			}
		}

	}

	if (m_input.WasKeyPressed(GLFW_KEY_KP_3))
	{
		for (Cube& cube : m_cubePositions)
		{
			if (cube.rotateCoord.x == -1)
			{
				cube.Rotate(-90, Axis::X);
			}
		}

	}
	//Ende Senkrechte Drehungen
	


	float xVel = 0.0f;
	if (m_input.IsKeyDown(GLFW_KEY_W))
	{
		xVel = glm::radians(90.0f);
	}
	if (m_input.IsKeyDown(GLFW_KEY_S))
	{
		xVel = glm::radians(-90.0f);
	}

	float yVel = 0.0f;
	if (m_input.IsKeyDown(GLFW_KEY_A))
	{
		yVel = glm::radians(-90.0f);
	}
	if (m_input.IsKeyDown(GLFW_KEY_D))
	{
		yVel = glm::radians(90.0f);
	}

	float zVel = 0.0f;
	if (m_input.IsKeyDown(GLFW_KEY_E))
	{
		zVel = glm::radians(90.0f);
	}
	if (m_input.IsKeyDown(GLFW_KEY_Q))
	{
		zVel = glm::radians(-90.0f);
	}

	glm::quat velocityQuaternion = glm::quat(0.0f, glm::vec3(xVel, yVel, zVel));

	// hier geschiet die tatsächliche Rechnung des rotationsquaternions die du dir am besten nochmal anschaust
	m_orientationQuaternion += 0.5f * ((float)deltaTime) * velocityQuaternion * m_orientationQuaternion;
	//glm::mat4 tempmatrix = glm::mat4_cast(m_orientationQuaternion);
	//std::cout << glm::to_string(tempmatrix) << std::endl;
	//std::cout << "Degree: " << glm::degrees(glm::angle(m_orientationQuaternion)) << "\tAchseX: " << glm::axis(m_orientationQuaternion).x << "\tAchseY: " << glm::axis(m_orientationQuaternion).y << "\tAchseZ: " << glm::axis(m_orientationQuaternion).z << "\n";
	m_orientationQuaternion = normalize(m_orientationQuaternion);

	glm::mat3 rotation = glm::mat3_cast(m_orientationQuaternion);

	glm::vec3 right = rotation * glm::vec3(1, 0, 0);
	glm::vec3 up = rotation * glm::vec3(0, 1, 0);
	glm::vec3 front = rotation * glm::vec3(0, 0, 1);
	if (xVel != 0 || yVel != 0 || zVel != 0) {
		std::cout << glm::to_string(right) << std::endl;
		std::cout << glm::to_string(up) << std::endl;
		std::cout << glm::to_string(front) << std::endl;
		std::cout << "\n\n";
	}
}

