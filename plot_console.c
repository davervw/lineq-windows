#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include "plot_console.h"

#define PLOT_Y_RADIUS 10.0
#define PLOT_CHARACTER_ASPECT_RATIO 0.5
#define DEFAULT_CONSOLE_WIDTH 80
#define DEFAULT_CONSOLE_HEIGHT 25

struct plot_equation
{
	double slope;
	double intercept;
	double vertical_x;
	int is_vertical;
	int is_point;
	double point_x;
	double point_y;
	int is_valid;
};

struct pixel_point
{
	int x;
	int y;
};

static double frac_to_double(struct frac value)
{
	return value.d == 0 ? 0.0 : (double)value.n / value.d;
}

static int make_plot_equation(struct line line, struct plot_equation* equation)
{
	double slope;
	double intercept;

	equation->is_valid = 0;
	equation->is_vertical = 0;
	equation->is_point = 0;

	switch (line.type)
	{
	case LINE_TYPE_STANDARD_FORM:
	{
		double a = frac_to_double(line.a);
		double b = frac_to_double(line.b);
		double c = frac_to_double(line.c);
		if (a == 0.0 && b == 0.0)
			return 0;
		if (b == 0.0)
		{
			equation->is_vertical = 1;
			equation->vertical_x = c / a;
		}
		else
		{
			equation->slope = -a / b;
			equation->intercept = c / b;
		}
		break;
	}
	case LINE_TYPE_SLOPE_INTERCEPT_FORM:
		equation->slope = frac_to_double(line.slope);
		equation->intercept = frac_to_double(line.y_intercept);
		break;
	case LINE_TYPE_POINT_SLOPE_FORM:
	case LINE_TYPE_POINT_AND_SLOPE:
		slope = frac_to_double(line.slope);
		equation->slope = slope;
		equation->intercept = frac_to_double(line.point.y) - slope * frac_to_double(line.point.x);
		break;
	case LINE_TYPE_TWO_POINTS:
	{
		double x1 = frac_to_double(line.point.x);
		double y1 = frac_to_double(line.point.y);
		double x2 = frac_to_double(line.point2.x);
		double y2 = frac_to_double(line.point2.y);
		if (x1 == x2 && y1 == y2)
		{
			equation->is_point = 1;
			equation->point_x = x1;
			equation->point_y = y1;
		}
		else if (x1 == x2)
		{
			equation->is_vertical = 1;
			equation->vertical_x = x1;
		}
		else
		{
			equation->slope = (y2 - y1) / (x2 - x1);
			equation->intercept = y1 - equation->slope * x1;
		}
		break;
	}
	case LINE_TYPE_POINT:
		equation->is_point = 1;
		equation->point_x = frac_to_double(line.point.x);
		equation->point_y = frac_to_double(line.point.y);
		break;
	default:
		return 0;
	}

	equation->is_valid = 1;
	return 1;
}

static struct pixel_point map_to_pixel(double x, double y, double x_min, double x_max, double y_min, double y_max, int width, int height)
{
	struct pixel_point point;
	point.x = (int)(((x - x_min) / (x_max - x_min)) * (width - 1) + 0.5);
	point.y = (int)(((y_max - y) / (y_max - y_min)) * (height - 1) + 0.5);
	return point;
}

static void add_intersection(struct pixel_point* points, int* count, double x, double y, double x_min, double x_max, double y_min, double y_max, int width, int height)
{
	if (x < x_min || x > x_max || y < y_min || y > y_max)
		return;

	struct pixel_point point = map_to_pixel(x, y, x_min, x_max, y_min, y_max, width, height);
	for (int i = 0; i < *count; ++i)
	{
		if (points[i].x == point.x && points[i].y == point.y)
			return;
	}
	if (*count < 4)
		points[(*count)++] = point;
}

static void draw_segment(unsigned char* pixels, int width, int height, struct pixel_point start, struct pixel_point end)
{
	int dx = abs(end.x - start.x);
	int sx = start.x < end.x ? 1 : -1;
	int dy = -abs(end.y - start.y);
	int sy = start.y < end.y ? 1 : -1;
	int error = dx + dy;

	for (;;)
	{
		if (start.x >= 0 && start.x < width && start.y >= 0 && start.y < height)
			pixels[(size_t)start.y * width + start.x] = 1;
		if (start.x == end.x && start.y == end.y)
			break;

		int doubled_error = 2 * error;
		if (doubled_error >= dy)
		{
			error += dy;
			start.x += sx;
		}
		if (doubled_error <= dx)
		{
			error += dx;
			start.y += sy;
		}
	}
}

static void draw_line(unsigned char* pixels, int width, int height, const struct plot_equation* equation, double x_min, double x_max, double y_min, double y_max)
{
	if (!equation->is_valid)
		return;

	if (equation->is_point)
	{
		if (equation->point_x >= x_min && equation->point_x <= x_max && equation->point_y >= y_min && equation->point_y <= y_max)
		{
			struct pixel_point point = map_to_pixel(equation->point_x, equation->point_y, x_min, x_max, y_min, y_max, width, height);
			pixels[(size_t)point.y * width + point.x] = 1;
		}
		return;
	}

	struct pixel_point intersections[4];
	int intersection_count = 0;
	if (equation->is_vertical)
	{
		if (equation->vertical_x < x_min || equation->vertical_x > x_max)
			return;
		add_intersection(intersections, &intersection_count, equation->vertical_x, y_min, x_min, x_max, y_min, y_max, width, height);
		add_intersection(intersections, &intersection_count, equation->vertical_x, y_max, x_min, x_max, y_min, y_max, width, height);
	}
	else
	{
		add_intersection(intersections, &intersection_count, x_min, equation->slope * x_min + equation->intercept, x_min, x_max, y_min, y_max, width, height);
		add_intersection(intersections, &intersection_count, x_max, equation->slope * x_max + equation->intercept, x_min, x_max, y_min, y_max, width, height);
		if (equation->slope != 0.0)
		{
			add_intersection(intersections, &intersection_count, (y_min - equation->intercept) / equation->slope, y_min, x_min, x_max, y_min, y_max, width, height);
			add_intersection(intersections, &intersection_count, (y_max - equation->intercept) / equation->slope, y_max, x_min, x_max, y_min, y_max, width, height);
		}
	}

	if (intersection_count == 1)
		draw_segment(pixels, width, height, intersections[0], intersections[0]);
	else if (intersection_count > 1)
		draw_segment(pixels, width, height, intersections[0], intersections[1]);
}

static void draw_axes(unsigned char* pixels, int width, int height, double x_min, double x_max, double y_min, double y_max)
{
	struct pixel_point origin = map_to_pixel(0.0, 0.0, x_min, x_max, y_min, y_max, width, height);
	int has_x_axis = y_min <= 0.0 && y_max >= 0.0;
	int has_y_axis = x_min <= 0.0 && x_max >= 0.0;

	if (has_x_axis)
	{
		for (int x = 0; x < width; ++x)
			pixels[(size_t)origin.y * width + x] = 1;
	}
	if (has_y_axis)
	{
		for (int y = 0; y < height; ++y)
			pixels[(size_t)y * width + origin.x] = 1;
	}

	if (has_x_axis)
	{
		for (int tick = (int)ceil(x_min); tick <= (int)floor(x_max); ++tick)
		{
			if (tick == 0)
				continue;

			int pixel_x = map_to_pixel((double)tick, 0.0, x_min, x_max, y_min, y_max, width, height).x;
			for (int offset = -1; offset <= 0; ++offset)
			{
				int pixel_y = origin.y + offset;
				if (pixel_y >= 0 && pixel_y < height)
					pixels[(size_t)pixel_y * width + pixel_x] = 1;
			}
		}
	}
	if (has_y_axis)
	{
		for (int tick = (int)ceil(y_min); tick <= (int)floor(y_max); ++tick)
		{
			if (tick == 0)
				continue;

			int pixel_y = map_to_pixel(0.0, (double)tick, x_min, x_max, y_min, y_max, width, height).y;
			for (int offset = -1; offset <= 0; ++offset)
			{
				int pixel_x = origin.x + offset;
				if (pixel_x >= 0 && pixel_x < width)
					pixels[(size_t)pixel_y * width + pixel_x] = 1;
			}
		}
	}
}

static double get_character_aspect_ratio(HANDLE output, int is_console)
{
	CONSOLE_FONT_INFOEX font_info;
	font_info.cbSize = sizeof(font_info);
	if (is_console && GetCurrentConsoleFontEx(output, FALSE, &font_info) && font_info.dwFontSize.X > 0 && font_info.dwFontSize.Y > 0)
		return (double)font_info.dwFontSize.X / font_info.dwFontSize.Y;
	return PLOT_CHARACTER_ASPECT_RATIO;
}

static int get_plot_dimensions(HANDLE output, int* columns, int* rows, int* is_console)
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	DWORD console_mode;
	*is_console = GetConsoleMode(output, &console_mode) != 0;

	if (*is_console)
	{
		COORD fullscreen_dimensions;
		if (!SetConsoleDisplayMode(output, CONSOLE_FULLSCREEN_MODE, &fullscreen_dimensions))
		{
			HWND console_window = GetConsoleWindow();
			if (console_window != NULL)
				ShowWindow(console_window, SW_MAXIMIZE);
			else
				fprintf(stderr, "Fullscreen mode is unavailable and no console window can be maximized.\n");
		}

		if (GetConsoleScreenBufferInfo(output, &info))
		{
			*columns = info.srWindow.Right - info.srWindow.Left + 1;
			*rows = info.srWindow.Bottom - info.srWindow.Top + 1;
			if (*columns > 0 && *rows > 0)
				return 1;
		}
	}

	*columns = DEFAULT_CONSOLE_WIDTH - 1;
	*rows = DEFAULT_CONSOLE_HEIGHT - 1;
	return 1;
}

static wchar_t glyph_for_mask(unsigned int mask)
{
	static const wchar_t glyphs[16] = {
		L' ', 0x2598, 0x259D, 0x2580,
		0x2596, 0x258C, 0x259E, 0x259B,
		0x2597, 0x259A, 0x2590, 0x259C,
		0x2584, 0x2599, 0x259F, 0x2588
	};
	return glyphs[mask & 0x0F];
}

static size_t encode_utf8(wchar_t character, char* output)
{
	unsigned int codepoint = (unsigned int)character;
	if (codepoint < 0x80)
	{
		output[0] = (char)codepoint;
		return 1;
	}
	output[0] = (char)(0xE0 | (codepoint >> 12));
	output[1] = (char)(0x80 | ((codepoint >> 6) & 0x3F));
	output[2] = (char)(0x80 | (codepoint & 0x3F));
	return 3;
}

void plot_line(struct line line)
{
	HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
	int columns;
	int rows;
	int is_console;
	get_plot_dimensions(output, &columns, &rows, &is_console);
	if (columns < 1 || rows < 1)
	{
		fprintf(stderr, "Unable to determine a usable console area for plotting.\n");
		return;
	}

	int width = columns * 2;
	int height = rows * 2;
	if ((size_t)width > SIZE_MAX / (size_t)height)
	{
		fprintf(stderr, "Console area is too large to plot.\n");
		return;
	}

	size_t pixel_count = (size_t)width * height;
	unsigned char* pixels = (unsigned char*)calloc(pixel_count, sizeof(unsigned char));
	wchar_t* output_row = (wchar_t*)malloc((size_t)columns * sizeof(wchar_t));
	char* utf8_row = (char*)malloc((size_t)columns * 3);
	if (pixels == NULL || output_row == NULL || utf8_row == NULL)
	{
		free(pixels);
		free(output_row);
		free(utf8_row);
		fprintf(stderr, "Unable to allocate memory for the line plot.\n");
		return;
	}

	double character_aspect_ratio = get_character_aspect_ratio(output, is_console);
	double x_radius = PLOT_Y_RADIUS * ((double)width / height) * character_aspect_ratio;
	double x_min = -x_radius;
	double x_max = x_radius;
	double y_min = -PLOT_Y_RADIUS;
	double y_max = PLOT_Y_RADIUS;

	struct plot_equation equation;
	if (make_plot_equation(line, &equation))
		draw_line(pixels, width, height, &equation, x_min, x_max, y_min, y_max);
	draw_axes(pixels, width, height, x_min, x_max, y_min, y_max);

	for (int row = 0; row < rows; ++row)
	{
		size_t utf8_length = 0;
		for (int column = 0; column < columns; ++column)
		{
			int pixel_x = column * 2;
			int pixel_y = row * 2;
			unsigned int mask = 0;
			mask |= pixels[(size_t)pixel_y * width + pixel_x] ? 1u : 0u;
			mask |= pixels[(size_t)pixel_y * width + pixel_x + 1] ? 2u : 0u;
			mask |= pixels[(size_t)(pixel_y + 1) * width + pixel_x] ? 4u : 0u;
			mask |= pixels[(size_t)(pixel_y + 1) * width + pixel_x + 1] ? 8u : 0u;

			wchar_t glyph = glyph_for_mask(mask);
			output_row[column] = glyph;
			utf8_length += encode_utf8(glyph, utf8_row + utf8_length);
		}

		if (is_console)
		{
			DWORD written;
			if (!WriteConsoleW(output, output_row, (DWORD)columns, &written, NULL) || written != (DWORD)columns ||
				(row + 1 < rows && (!WriteConsoleW(output, L"\r\n", 2, &written, NULL) || written != 2)))
			{
				fprintf(stderr, "Failed to write the line plot to the console.\n");
				break;
			}
		}
		else
		{
			if (fwrite(utf8_row, 1, utf8_length, stdout) != utf8_length || fwrite("\n", 1, 1, stdout) != 1)
			{
				fprintf(stderr, "Failed to write the line plot.\n");
				break;
			}
		}
	}

	free(pixels);
	free(output_row);
	free(utf8_row);
}
