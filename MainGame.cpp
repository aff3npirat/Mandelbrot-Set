#include "MainGame.h"


MainGame::MainGame()
{
	vertexSource = 
		"#version 150 core\n"
		"in vec2 position;"
		"in vec2 texcoord;"
		"out vec2 Texcoord;"
		"void main()"
		"{"
		"	 Texcoord = texcoord;"
		"    gl_Position = vec4(position, 0.0, 1.0);"
		"}";

	fragmentSource =
		"#version 150 core\n"
		"in vec2 Texcoord;"
		"out vec4 outColor;"
		"uniform sampler2D tex;"
		"uniform int colorOffset;"
		"uniform int R;"
		"uniform int G;"
		"uniform int B;"
		"uniform bool colorPalette;"
		"uniform mat3 colorPaletteR;"
		"uniform mat3 colorPaletteG;"
		"uniform mat3 colorPaletteB;"
		"void main()"
		"{"
		"    float d = texture2D(tex, Texcoord).x;"
		"    int r, c;"
		"    c = int(mod(d * 8, 3));"
		"    if (d == 0) { outColor = vec4(0.0, 0.0, 0.0, 1.0); }"
		"    else if (colorPalette == false) {"
		"    outColor.x = mod(((d * 255 + colorOffset) * R) / 255, 1);"
		"    outColor.y = mod(((d * 255 + colorOffset) * G) / 255, 1);"
		"    outColor.z = mod(((d * 255 + colorOffset) * B) / 255, 1);"
		"    outColor.w = 1.0;"
		"    } else {"
		"    int r = int(mod(d * 255 + colorOffset, 9));"
		"    int c = int(mod(r, 3));"
		"    r = r / 3;"
		"    outColor.x = colorPaletteR[r][c] / 255;"
		"    outColor.y = colorPaletteG[r][c] / 255;"
		"    outColor.z = colorPaletteB[r][c] / 255;"
		"    outColor.w = 1.0;"
		"    }"
		"}";
}


MainGame::~MainGame()
{
	glfwTerminate();
}


void MainGame::Run()
{
	Init();
	GameLoop();
}


void MainGame::Init()
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_FOCUSED, GLFW_FALSE);

	char tmp;
	std::cout << "Enable Fullscreen?(J/N): ";
	std::cin >> tmp;
	if (tmp == 'J')
	{
		width_ = 1920;
		height_ = 1280;
		glfwWindowHint(GLFW_DECORATED, GL_FALSE);
		window_ = glfwCreateWindow(width_, height_, "Apfelmaennchen", nullptr, nullptr); // Fullscreened
	}
	else
	{
		std::cout << "Please enter a window width: ";
		std::cin >> width_;
		std::cout << std::endl << "Please enter a window height: ";
		std::cin >> height_;
		glfwWindowHint(GLFW_DECORATED, GL_TRUE);
		window_ = glfwCreateWindow(width_, height_, "Apfelmaennchen", nullptr, nullptr); // Windowed
	}


	mandelbrot_menge.Init(width_, height_);

	glfwMakeContextCurrent(window_);

	glewExperimental = GL_TRUE;
	glewInit();

	glfwSwapInterval(1);

	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLuint vbo;
	glGenBuffers(1, &vbo);

	GLfloat vertices[] = {
		//  Position      Color         Texcoords
		-1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, // Top-left
		-1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, // Top-right
		1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, // Bottom-right
		1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f  // Bottom-left
	};

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	GLuint ebo;
	glGenBuffers(1, &ebo);

	GLuint elements[] = {
		0, 1, 2,
		2, 3, 0
	};

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	// Create and compile the vertex shader

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertexShader, 1, &vertexSource, NULL);

	glCompileShader(vertexShader);

	// Create and compile the fragment shader

	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragmentShader, 1, &fragmentSource, NULL);

	glCompileShader(fragmentShader);

	// Link the vertex and fragment shader into a shader program

	GLuint shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, vertexShader);

	glAttachShader(shaderProgram, fragmentShader);

	glLinkProgram(shaderProgram);
	glUseProgram(shaderProgram);

	// Specify the layout of the vertex data
	GLint posAttrib = glGetAttribLocation(shaderProgram, "position");
	glEnableVertexAttribArray(posAttrib);
	glVertexAttribPointer(posAttrib, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(GLfloat), 0);

	mandelbrot_menge.set_color_offset_pos(glGetUniformLocation(shaderProgram, "colorOffset"));
	mandelbrot_menge.set_rgb_offset_pos(0, glGetUniformLocation(shaderProgram, "R"));
	mandelbrot_menge.set_rgb_offset_pos(1, glGetUniformLocation(shaderProgram, "G"));
	mandelbrot_menge.set_rgb_offset_pos(2, glGetUniformLocation(shaderProgram, "B"));

	mandelbrot_menge.set_palette_pos(glGetUniformLocation(shaderProgram, "colorPalette"));
	GLint clPaletteR = glGetUniformLocation(shaderProgram, "colorPaletteR");
	GLint clPaletteG = glGetUniformLocation(shaderProgram, "colorPaletteG");
	GLint clPaletteB = glGetUniformLocation(shaderProgram, "colorPaletteB");

	float R[9] = {
		252.0f, 252.0f, 190.0f,
		190.0f, 190.0f, 190.0f,
		190.0f, 190.0f, 190.0f
	};
	glUniformMatrix3fv(clPaletteR, 1, GL_FALSE, R);

	float G[9] = {
		58.0f, 58.0f, 190.0f,
		190.0f, 190.0f, 190.0f,
		190.0f, 190.0f, 190.0f
	};
	glUniformMatrix3fv(clPaletteG, 1, GL_FALSE, G);
	
	float B[9] = {
		24.0f, 24.0f, 190.0f,
		190.0f, 190.0f, 190.0f,
		190.0f, 190.0f, 190.0f
	};
	glUniformMatrix3fv(clPaletteB, 1, GL_FALSE, B);

	GLint texAttrib = glGetAttribLocation(shaderProgram, "texcoord");
	glEnableVertexAttribArray(texAttrib);
	glVertexAttribPointer(texAttrib, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(5 * sizeof(float)));

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	if (concurentThreadsSupported == 0)
	{
		std::cout << "Unable to detect number of Cores" << std::endl;
		std::cout << "Continue with only using the main Thread" << std::endl;
	}
	else
	{
		std::cout << concurentThreadsSupported << " Cores detected" << std::endl;
	}

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width_, height_, 0, GL_RED, GL_UNSIGNED_BYTE, mandelbrot_menge.StartCalculating(0, 255, concurentThreadsSupported));
}


void MainGame::GameLoop()
{
	while(!glfwWindowShouldClose(window_))
	{
		ProcessInput();
		Update();
		Draw();
	}
}


void MainGame::ProcessInput()
{
	double x_pix_pos, y_pix_pos;

	static int selectedColor = 0;		//0 = red, 1 = green, 2 = blue
	static bool lft_btn_press = false, rght_btn_press = false, mddl_btn_press = false, spc_press = false, r_press = false, red_press = false, green_press = false, blue_press = false, p_press = false;

	if (mandelbrot_menge.get_color_mode() == ColorModeStates::STOP)
	{
		glfwWaitEvents();
	}
	else
	{
		glfwPollEvents();
	}

	glfwGetCursorPos(window_, &x_pix_pos, &y_pix_pos);

	//Key pressed
	if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS || glfwGetKey(window_, GLFW_KEY_Q) == GLFW_PRESS)
		glfwSetWindowShouldClose(window_, GL_TRUE);

	if ((glfwGetKey(window_, GLFW_KEY_SPACE) == GLFW_PRESS) && (spc_press == false))
	{
		spc_press = true;

		mandelbrot_menge.SwitchColorMode();
	}
	else if(glfwGetKey(window_, GLFW_KEY_UP) == GLFW_PRESS)
	{
		mandelbrot_menge.set_color_mode_interval(mandelbrot_menge.get_color_mode_interval() + 0.05f);
		std::cout << "Interval for Color Mode is: " << mandelbrot_menge.get_color_mode_interval() << std::endl;
	}
	else if (glfwGetKey(window_, GLFW_KEY_DOWN) == GLFW_PRESS)
	{
		if (mandelbrot_menge.get_color_mode_interval() >= 1.05f)
		{
			mandelbrot_menge.set_color_mode_interval(mandelbrot_menge.get_color_mode_interval() - 0.05f);
			std::cout << "Interval for Color Mode is: " << mandelbrot_menge.get_color_mode_interval() << std::endl;
		}
	}
	else if (glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS && !r_press)
	{
		r_press = true;

		mandelbrot_menge.Reset();
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width_, height_, 0, GL_RED, GL_UNSIGNED_BYTE, mandelbrot_menge.StartCalculating(0, 255, concurentThreadsSupported));

		std::cout << "Finished reseting!" << std::endl;
	}
	else if (glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && !lft_btn_press)
	{
		lft_btn_press = true;

		int d = mandelbrot_menge.Zoom(x_pix_pos, y_pix_pos, ZoomModes::NORMAL_ZOOM);

		mandelbrot_menge.InitCalculation();

		for (int i = 0; i <= d; ++i)
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width_, height_, 0, GL_RED, GL_UNSIGNED_BYTE, mandelbrot_menge.StartCalculating(i, i + 1, concurentThreadsSupported));
			Update();
			Draw();
		}

		std::cout << "Finished Zooming!" << std::endl << std::endl;
	}
	else  if (glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS && !rght_btn_press)
	{
		rght_btn_press = true;

		int d = mandelbrot_menge.Zoom(x_pix_pos, y_pix_pos, ZoomModes::LONG_ZOOM);

		mandelbrot_menge.InitCalculation();

		for (int i = 0; i <= d; ++i)
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width_, height_, 0, GL_RED, GL_UNSIGNED_BYTE, mandelbrot_menge.StartCalculating(i, i + 1, concurentThreadsSupported));
			Update();
			Draw();

		}

		std::cout << "Finished Zooming!" << std::endl << std::endl;
	}
	else if (glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS && !mddl_btn_press)
	{
		mddl_btn_press = true;

		int d = mandelbrot_menge.Zoom(x_pix_pos, y_pix_pos, ZoomModes::FAST_ZOOM);

		mandelbrot_menge.InitCalculation();

		for (int i = 0; i <= d; ++i)
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width_, height_, 0, GL_RED, GL_UNSIGNED_BYTE, mandelbrot_menge.StartCalculating(i, i + 1, concurentThreadsSupported));
			Update();
			Draw();
		}

		std::cout << "Finished Zooming!" << std::endl << std::endl;
	}
	else if (glfwGetKey(window_, GLFW_KEY_COMMA) == GLFW_PRESS)
	{
		if (mandelbrot_menge.get_rgb_offset(selectedColor) >= 1)
		{
			mandelbrot_menge.set_rgb_offset(selectedColor, mandelbrot_menge.get_rgb_offset(selectedColor) - 1);
			std::cout << "New Value for selected Color is: " << mandelbrot_menge.get_rgb_offset(selectedColor) << std::endl;
		}
	}
	else if (glfwGetKey(window_, GLFW_KEY_PERIOD) == GLFW_PRESS)
	{
		if (mandelbrot_menge.get_rgb_offset(selectedColor) <= 253)
		{
			mandelbrot_menge.set_rgb_offset(selectedColor, mandelbrot_menge.get_rgb_offset(selectedColor) + 1);
			std::cout << "New Value for selected Color is: " << mandelbrot_menge.get_rgb_offset(selectedColor) << std::endl;
		}
	}
	else if (glfwGetKey(window_, GLFW_KEY_1) == GLFW_PRESS && !red_press)
	{
		red_press = true;
		std::cout << "Red is selected" << std::endl;
		selectedColor = 0;
	}
	else if (glfwGetKey(window_, GLFW_KEY_2) == GLFW_PRESS && !green_press)
	{
		green_press = true;
		std::cout << "Green is selected" << std::endl;
		selectedColor = 1;

	}
	else if (glfwGetKey(window_, GLFW_KEY_3) == GLFW_PRESS && !blue_press)
	{
		blue_press = true;
		std::cout << "Blue is selected" << std::endl;
		selectedColor = 2;
	}
	else if (glfwGetKey(window_, GLFW_KEY_P) == GLFW_PRESS && !p_press)
	{
		p_press = true;
		std::cout << "Switched palette" << std::endl;
		if (mandelbrot_menge.get_palette() == false)
		{
			mandelbrot_menge.set_palette(true);
		}
		else
		{
			mandelbrot_menge.set_palette(false);
		}

	}

	//Key released
	if ((glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) && (lft_btn_press == true))
	{
		lft_btn_press = false;
	}
	else if ((glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_RELEASE) && (rght_btn_press == true))
	{
		rght_btn_press = false;
	}

	else if ((glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_RELEASE) && (mddl_btn_press == true))
	{
		mddl_btn_press = false;
	}

	else if ((glfwGetKey(window_, GLFW_KEY_SPACE) == GLFW_RELEASE) && (spc_press == true))
	{
		spc_press = false;
	}

	else if ((glfwGetKey(window_, GLFW_KEY_R) == GLFW_RELEASE) && (r_press == true))
	{
		r_press = false;
	}
	else if (glfwGetKey(window_, GLFW_KEY_1) == GLFW_RELEASE && red_press)
	{
		red_press = false;
	}
	else if (glfwGetKey(window_, GLFW_KEY_2) == GLFW_RELEASE && green_press)
	{
		green_press = false;
	}
	else if (glfwGetKey(window_, GLFW_KEY_3) == GLFW_RELEASE && blue_press)
	{
		blue_press = false;
	}
	else if (glfwGetKey(window_, GLFW_KEY_P) == GLFW_RELEASE && p_press)
	{
		p_press = false;
	}

}


void MainGame::Update()
{
	if (mandelbrot_menge.get_color_mode() == ColorModeStates::FORWARD)
	{
		mandelbrot_menge.set_color_offset(mandelbrot_menge.get_color_offset() + 1);
	}
	else if (mandelbrot_menge.get_color_mode() == ColorModeStates::BACKWARD)
	{
		mandelbrot_menge.set_color_offset(mandelbrot_menge.get_color_offset() - 1);
	}

	mandelbrot_menge.Update();
}


void MainGame::Draw()
{
	glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	glfwSwapBuffers(window_);
}
