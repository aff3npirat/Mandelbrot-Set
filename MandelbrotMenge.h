#pragma once
#include <stdlib.h>		//malloc
#include <math.h>		//sqrt
#include <GL\glew.h>	//Glint
#include <iostream>		//cout, cin, endl;
#include <thread>		//thread
#include <atomic>		//atomic
#include <GLFW/glfw3.h>	//GLFWwindow
#include <Windows.h>


enum class ZoomModes { FAST_ZOOM, NORMAL_ZOOM, LONG_ZOOM };
enum class ColorModeStates { FORWARD, BACKWARD, STOP };

struct PixelData
{
	double x_n, y_n;

	bool colored;
};

class MandelbrotMenge
{
public:
	MandelbrotMenge();
	~MandelbrotMenge();

	ColorModeStates get_color_mode() { return color_mode_; }
	float get_color_mode_interval() { return color_mode_interval_; }
	int get_color_offset() { return color_offset_; }
	int get_rgb_offset(int i) { return rgb_offset_[i]; }
	bool get_palette() { return palette_; }

	void set_color_offset(int new_color_offset) { color_offset_ = new_color_offset; }
	void set_color_offset_pos(int new_color_offset_pos) { color_offset_pos_ = new_color_offset_pos; }
	void set_rgb_offset(int i, int new_rgb_offset) { rgb_offset_[i] = new_rgb_offset; }
	void set_rgb_offset_pos(int i, int new_rgb_offset_pos) { rgb_offset_pos_[i] = new_rgb_offset_pos; }
	void set_color_mode_interval(float new_interval) { color_mode_interval_ = new_interval; }
	void set_palette(bool new_palette) { palette_ = new_palette; }
	void set_palette_pos(GLint new_palette_pos) { palette_pos_ = new_palette_pos; }

	void Init(int width, int height);

	void InitCalculation();

	void* StartCalculating(int start_d, int stop_d, int threadsSupported);

	int Zoom(double x_pix_pos, double y_pix_pos, ZoomModes zoom_mode);

	void Reset();

	void SwitchColorMode();

	void Update();

private:
	void ManageThread(int start_d, int stop_d);

	void Calculate(int start_d, int stop_d, int start_y, int stop_y);

	const float kZoom_ = 0.1f;
	const int kPixelLinesArea = 4;

	std::atomic<int> area_counter_ = 0;		//Only one thread can access atomic Values

	int zoom_state_;
	int height_, width_;
	double max_x_, min_x_, max_y_, min_y_;

	GLint color_offset_pos_;
	int color_offset_;

	GLint rgb_offset_pos_[3];
	int rgb_offset_[3];

	GLint palette_pos_;
	bool palette_ = false;

	float color_mode_interval_;

	void* texture;

	PixelData* pixel_data_array;

	ColorModeStates color_mode_;
};

