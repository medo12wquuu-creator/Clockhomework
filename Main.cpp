// GLProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Polygon.cpp"

using namespace glm;

int width = 1300;
int height = 1000;

vec3 cameraPos = vec3(0.0f, 0.0f, 4.0f);

vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow *window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 0.02f; 
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		cameraPos += cross(cameraFront,normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		cameraPos -= cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, 1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, -1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
}


int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(width, height, "Lecture 3", NULL, NULL);
	glfwMakeContextCurrent(window);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	glEnable(GL_DEPTH_TEST);

	Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");

	std::vector<vec3> vertices0 = {};
	vertices0.push_back(vec3(0.01f, -3.0f, 0.0f));
	vertices0.push_back(vec3(-0.01f, -3.0f, 0.0f));
	vertices0.push_back(vec3(-0.01f, 3.0f, 0.0f));
	vertices0.push_back(vec3(0.01f, 3.0f, 0.0f));
	Polygon axis = Polygon(vertices0, vec3(0.9f, 0.9f, 0.9f));
	std::vector<vec3> vertices1 = {};
	vertices1.push_back(vec3(-2.5f, 4.0f, 0.0f));
	vertices1.push_back(vec3(2.5f, 4.0f, 0.0f));
	vertices1.push_back(vec3(2.5f, -4.0f, 0.0f));
	vertices1.push_back(vec3(-2.5f, -4.0f, 0.0f));
	Polygon Polygon1 = Polygon(vertices1, vec3(0.36f, 0.22f, 0.12f));

	std::vector<vec3> vertices2 = {};
	vertices2.push_back(vec3(2.5f, 4.0f, 0.0f));
	vertices2.push_back(vec3(2.5f, -4.0f, 0.0f));
	vertices2.push_back(vec3(3.0f, -4.0f, -1.5f));
	vertices2.push_back(vec3(3.0f, 4.0f, -1.5f));
	Polygon Polygon2 = Polygon(vertices2, vec3(0.50f, 0.32f, 0.18f));

	std::vector<vec3> vertices3 = {};
	vertices3.push_back(vec3(2.5f, 4.0f, 0.0f));
	vertices3.push_back(vec3(3.0f, 4.0f, -1.5f));
	vertices3.push_back(vec3(-2.0f, 4.0f, -1.5f));
	vertices3.push_back(vec3(-2.5f, 4.0f, 0.0f));
	Polygon Polygon3 = Polygon(vertices3, vec3(0.62f, 0.42f, 0.22f));

	std::vector<vec3> vertices4 = {};
	vertices4.push_back(vec3(-2.5f, 4.0f, 0.0f));
	vertices4.push_back(vec3(-2.5f, -4.0f, 0.0f));
	vertices4.push_back(vec3(-2.0f, -4.0f, -1.5f));
	vertices4.push_back(vec3(-2.0f, 4.0f, -1.5f));
	Polygon Polygon4 = Polygon(vertices4, vec3(0.50f, 0.32f, 0.18f));

	std::vector<vec3> vertices5 = {};
	vertices5.push_back(vec3(2.5f, -4.0f, 0.0f));
	vertices5.push_back(vec3(-2.5f, -4.0f, 0.0f));
	vertices5.push_back(vec3(3.0f, -4.0f, -1.5f));
	vertices5.push_back(vec3(-2.0f, -4.0f, -1.5f));
	Polygon Polygon5 = Polygon(vertices5, vec3(0.62f, 0.42f, 0.22f));

	std::vector<vec3> vertices6 = {};
	vertices6.push_back(vec3(3.0f, -4.0f, -1.5f));
	vertices6.push_back(vec3(-2.0f, -4.0f, -1.5f));
	vertices6.push_back(vec3(-2.0f, 4.0f, -1.5f));
	vertices6.push_back(vec3(3.0f, 4.0f, -1.5f));
	Polygon Polygon6 = Polygon(vertices6, vec3(0.15f, 0.10f, 0.06f));
	
	std::vector<vec3> vertices7 = {};
	vec3 center = vec3(0.0f, 1.5f, 0.01f);
	vertices7.push_back(center);
	for (float i = 0; i <= radians(360.1f); i += radians(360.0f / 30)) {
		vec3 offset = vec3(2*cos(i), 2*sin(i), 0);
		vertices7.push_back(center + offset);
	}
	
	Polygon Polygon7 = Polygon(vertices7, vec3(0.90f, 0.75f, 0.30f));

	std::vector<vec3> hourVertices = {
		vec3(-0.05f, 0.0f, 0.02f),
		vec3(0.05f, 0.0f, 0.02f),
		vec3(0.05f, 1.2f, 0.02f),
		vec3(-0.05f, 1.2f, 0.02f)
	};
	Polygon hourHand = Polygon(hourVertices, vec3(0.36f, 0.22f, 0.12f));

	std::vector<vec3> minVertices = {
		vec3(-0.04f, 0.0f, 0.02f),
		vec3(0.04f, 0.0f, 0.02f),
		vec3(0.04f, 1.7f, 0.02f),
		vec3(-0.04f, 1.7f, 0.02f)
	};
	Polygon minuteHand = Polygon(minVertices, vec3(1.0f, 0.6f, 0.0f));

	std::vector<vec3> secVertices = {
		vec3(-0.02f, 0.0f, 0.02f),
		vec3(0.02f, 0.0f, 0.02f),
		vec3(0.02f, 2.0f, 0.02f),
		vec3(-0.02f, 2.0f, 0.02f)
	};
	Polygon secondHand = Polygon(secVertices, vec3(0.70f, 0.10f, 0.10f));

	std::vector<vec3> pendulumRodVertices = {
		vec3(-0.03f, 0.0f, 0.05f),
		vec3(0.03f, 0.0f, 0.05f),
		vec3(0.03f, -2.5f, 0.05f),
		vec3(-0.03f, -2.5f, 0.05f)
	};
	Polygon pendulumRod = Polygon(pendulumRodVertices, vec3(1.0f, 0.8f, 0.0f));

	std::vector<vec3> pendulumBallVertices = {};
	vec3 pCenter = vec3(0.0f, -2.9f, 0.05f);

	pendulumBallVertices.push_back(pCenter);
	for (float a = 0; a <= radians(360.0f); a += radians(360.0f / 30))
	{
		pendulumBallVertices.push_back(pCenter + vec3(0.4f * cos(a), 0.4f * sin(a), 0.0f));
	}

	Polygon pendulumBall = Polygon(pendulumBallVertices, vec3(1.0f, 0.6f, 0.0f));


	ourShader.use();

	mat4 projection = mat4(1.0f);
	projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
	ourShader.setMat4("projection", projection);

	while (!glfwWindowShouldClose(window))
	{
		processInput(window);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		mat4 view = mat4(1.0f);
		view = translate(view, vec3(0.0f, 0.0f, -4.0f));
		view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		ourShader.setMat4("view", view);
		
		mat4 transformation = mat4(1.0f);
		float t = glfwGetTime();

		float secondAngle = -t * 6.0f * 3.14159f / 180.0f;   
		float minuteAngle = -(t / 60.0f) * 6.0f * 3.14159f / 180.0f;
		float hourAngle = -(t / 3600.0f) * 30.0f * 3.14159f / 180.0f;

		mat4 secTrans = mat4(1.0f);
		secTrans = translate(secTrans, vec3(0.0f, 1.5f, 0.02f)); 
		secTrans = rotate(secTrans, secondAngle, vec3(0, 0, 1));
		secondHand.transformation(secTrans);
		secondHand.draw(ourShader);

		mat4 minTrans = mat4(1.0f);
		minTrans = translate(minTrans, vec3(0.0f, 1.5f, 0.02f));
		minTrans = rotate(minTrans, minuteAngle, vec3(0, 0, 1));
		minuteHand.transformation(minTrans);
		minuteHand.draw(ourShader);

		mat4 hourTrans = mat4(1.0f);
		hourTrans = translate(hourTrans, vec3(0.0f, 1.5f, 0.02f));
		hourTrans = rotate(hourTrans, hourAngle, vec3(0, 0, 1));
		hourHand.transformation(hourTrans);
		hourHand.draw(ourShader);

		float swingAngle = sin(t * 2.0f) * radians(20.0f);
		mat4 pendulumTrans = mat4(1.0f);
		pendulumTrans = translate(pendulumTrans, vec3(0.0f, -3.5f, 0.05f)); 
		pendulumTrans = rotate(pendulumTrans, swingAngle, vec3(0, 0, 1));
		pendulumTrans = translate(pendulumTrans, vec3(0.0f, 3.5f, -0.05f)); 

		pendulumRod.transformation(pendulumTrans);
		pendulumRod.draw(ourShader);

		pendulumBall.transformation(pendulumTrans);
		pendulumBall.draw(ourShader);


		axis.draw(ourShader);
		Polygon1.transformation(transformation);
		Polygon1.draw(ourShader);

		Polygon2.transformation(transformation);
		Polygon2.draw(ourShader);

		Polygon3.transformation(transformation);
		Polygon3.draw(ourShader);

		Polygon4.transformation(transformation);
		Polygon4.draw(ourShader);

		Polygon5.transformation(transformation);
		Polygon5.draw(ourShader);

		Polygon6.transformation(transformation);
		Polygon6.draw(ourShader);
		
		Polygon7.transformation(transformation);
		Polygon7.draw(ourShader);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}