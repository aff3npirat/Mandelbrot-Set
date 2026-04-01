#include "MandelbrotMenge.h"


MandelbrotMenge::MandelbrotMenge()
{
	max_x_ = 1.0f;
	min_x_ = -2.0f;
	max_y_ = 1.0f;
	min_y_ = -1.0f;
	
	zoom_state_ = 1;

	color_mode_ = ColorModeStates::STOP;
	color_mode_interval_ = 1.0f;

	rgb_offset_[0] = 1;
	rgb_offset_[1] = 5;
	rgb_offset_[2] = 3;
}


MandelbrotMenge::~MandelbrotMenge()
{
}


void MandelbrotMenge::Init(int width, int height)
{
	width_ = width;
	height_ = height;

	texture = malloc(height_ * width_);

	pixel_data_array = (PixelData*)malloc(sizeof(PixelData) * height_ * width_);

	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			(pixel_data_array + width_ * y + x)->x_n = 0;
			(pixel_data_array + width_ * y + x)->y_n = 0;
			(pixel_data_array + width_ * y + x)->colored = false;
		}
	}

	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			*(((unsigned char*)texture) + width_ * y + x) = 0x00;
		}
	}
}


void MandelbrotMenge::InitCalculation()
{
	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			(pixel_data_array + width_ * y + x)->x_n = 0;
			(pixel_data_array + width_ * y + x)->y_n = 0;
			(pixel_data_array + width_ * y + x)->colored = false;
		}
	}
}


void* MandelbrotMenge::StartCalculating(int start_d, int stop_d, int threadsSupported)
{
	area_counter_ = 0;

	switch (threadsSupported)
	{
	case 0:
		ManageThread(start_d, stop_d);
		break;

	case 2:
	{
		std::thread t_one(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_two(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		t_one.join();
		t_two.join();
		break;
	}
		
	case 4:
	{
		std::thread t_one(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_two(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_three(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_four(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		t_one.join();
		t_two.join();
		t_three.join();
		t_four.join();
		break;
	}
		
	default:
	{
		std::thread t_one(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_two(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_three(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_four(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_fife(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_six(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_seven(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		std::thread t_eight(&MandelbrotMenge::ManageThread, this, start_d, stop_d);
		t_one.join();
		t_two.join();
		t_three.join();
		t_four.join();
		t_fife.join();
		t_six.join();
		t_seven.join();
		t_eight.join();
		break;
	}
	}

	return texture;
}


int MandelbrotMenge::Zoom(double x_pix_pos, double y_pix_pos, ZoomModes zoom_mode)
{
	double x_pos = (((double)x_pix_pos / width_) * (max_x_ - min_x_) + min_x_);
	double y_pos = (((double)y_pix_pos / height_) * (max_y_ - min_y_) + min_y_);

	++zoom_state_;

	std::cout << "Zooming to (" << x_pos << "|" << y_pos << ")..." << std::endl;
	std::cout << "Zoom state is: " << zoom_state_ << std::endl;
	std::cout << "Zoom factor is: " << kZoom_ << std::endl;

	max_x_ = (max_x_ - x_pos) * kZoom_ + x_pos;
	min_x_ = (min_x_ - x_pos) * kZoom_ + x_pos;
	min_y_ = (min_y_ - y_pos) * kZoom_ + y_pos;
	max_y_ = (max_y_ - y_pos) * kZoom_ + y_pos;

	int d = 0;

	if (zoom_mode == ZoomModes::FAST_ZOOM)
	{
		d = 50;
	}
	else if (zoom_mode == ZoomModes::NORMAL_ZOOM)
	{
		d = (int)(255 * pow(1.08f, zoom_state_));
	}
	else if (zoom_mode == ZoomModes::LONG_ZOOM)
	{
		std::cout << "Please Enter a desired depth Value: ";
		std::cin >> d;
		std::cout << std::endl;
	}

	std::cout << "Depth is: " << d << std::endl;

	return d;
}


void MandelbrotMenge::Reset()
{
	std::cout << "Reseting..." << std::endl;

	color_mode_ = ColorModeStates::STOP;
	color_mode_interval_ = 2;
	zoom_state_ = 1;
	max_x_ = 1.0f;
	min_x_ = -2.0f;
	min_y_ = -1.0f;
	max_y_ = 1.0f;

	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			*(((unsigned char*)texture) + width_ * y + x) = 0x00;
		}
	}

	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			(pixel_data_array + width_ * y + x)->x_n = 0;
			(pixel_data_array + width_ * y + x)->y_n = 0;
			(pixel_data_array + width_ * y + x)->colored = false;
		}
	}

	std::cout << "Zoom state is: " << zoom_state_ << std::endl;
	std::cout << "Zoom factor is: " << kZoom_ << std::endl << std::endl;

	color_offset_ = 0;

	rgb_offset_[0] = 1;
	rgb_offset_[1] = 5;
	rgb_offset_[2] = 3;
}


void MandelbrotMenge::SwitchColorMode()
{
	if (color_mode_ == ColorModeStates::FORWARD)
	{
		std::cout << "Color Mode is set to Backward" << std::endl;
		std::cout << "Interval for Color Mode is: " << color_mode_interval_ << std::endl;
		color_mode_ = ColorModeStates::BACKWARD;
	}
	else if (color_mode_ == ColorModeStates::BACKWARD)
	{
		std::cout << "Color Mode is stopped" << std::endl;
		std::cout << "Interval for Color Mode is: " << color_mode_interval_ << std::endl;
		color_mode_ = ColorModeStates::STOP;
	}
	else
	{
		std::cout << "Color Mode is set to Forward" << std::endl;
		std::cout << "Interval for Color Mode is: " << color_mode_interval_ << std::endl;
		color_mode_ = ColorModeStates::FORWARD;
	}

	std::cout << std::endl;
}


void MandelbrotMenge::Update()
{
	glUniform1i(color_offset_pos_, color_offset_ / color_mode_interval_);
	glUniform1i(rgb_offset_pos_[0], rgb_offset_[0]);
	glUniform1i(rgb_offset_pos_[1], rgb_offset_[1]);
	glUniform1i(rgb_offset_pos_[2], rgb_offset_[2]);
	glUniform1i(palette_pos_, palette_);
}


void MandelbrotMenge::ManageThread(int start_d, int stop_d)
{
	int counter, startLine = 0;

	while (true)
	{
		counter = area_counter_.fetch_add(1);		//returns the value before adding 1 to it

		startLine = counter * kPixelLinesArea;

		if (startLine + kPixelLinesArea > height_)
		{
			break;
		}

		Calculate(start_d, stop_d, startLine, startLine + kPixelLinesArea);
	}
}


void MandelbrotMenge::Calculate(int start_d, int stop_d, int start_y, int stop_y)
{
	if (start_d > 0 && stop_d > 0)
	{
		if (start_d > stop_d)
		{
			int tmp = start_d;
			start_d = stop_d;
			stop_d = tmp;
		}
	}
	else
	{
		if (start_d < 0)
		{
			start_d *= -1;
		}

		if (stop_d < 0)
		{
			stop_d *= -1;
		}
	}

	for (int p_y = start_y; p_y < stop_y; ++p_y)
	{
		for (int p_x = 0; p_x < width_; ++p_x)
		{
			PixelData* pixel = pixel_data_array + width_ * p_y + p_x;

			double x = ((double)p_x / width_) * (max_x_ - min_x_) + min_x_;
			double y = ((double)p_y / height_) * (max_y_ - min_y_) + min_y_;
			double x_n = x;
			double y_n = y;

			if (pixel->x_n != 0 || pixel->y_n != 0)
			{
				x_n = pixel->x_n;
				y_n = pixel->y_n;
			}

			int d;
			if (pixel->colored == false)
			{
				for (d = start_d; d <= stop_d; ++d)
				{
					if (sqrt(x_n * x_n + y_n * y_n) > 2)
					{
						break;
					}

					double x_new = x_n * x_n - y_n * y_n + x;
					double y_new = 2 * x_n * y_n + y;

					x_n = x_new;
					y_n = y_new;
				}

				pixel->x_n = x_n;
				pixel->y_n = y_n;
			}
			else
			{
				continue;
			}

			if (d <= stop_d)
			{
				unsigned char * ppc = (((unsigned char*)texture) + p_y * width_ + p_x);
				*ppc = (d % 254) + 1;

				pixel->colored = true;
			}
			else
			{
				if (start_d == 0)
					*(((unsigned char*)texture) + width_ * p_y + p_x) = 0x00;
			}
		}
	}
}
