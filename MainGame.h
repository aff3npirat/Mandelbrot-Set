#pragma once
#include "MandelbrotMenge.h"

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm\vec2.hpp>		//vec2

class MainGame
{
public:
	MainGame();
	~MainGame();
	
	void Run();

private:
	void Init();

	void GameLoop();

	void ProcessInput();

	void Update();

	void Draw();

	int width_, height_;
	const unsigned concurentThreadsSupported = std::thread::hardware_concurrency();

	MandelbrotMenge mandelbrot_menge;

	GLFWwindow* window_;

	const GLchar* vertexSource;
	const GLchar* fragmentSource;
};

