#include "Color.h"

const char* colorCode(Color color)
{
	switch (color)
	{
		case Color::Green:
			return "\033[38;5;46m";
		case Color::DarkGreen:
			return "\033[38;5;22m";
		case Color::Blue:
			return "\033[38;5;33m";
		case Color::Brown:
			return "\033[38;5;130m";
		case Color::Silver:
			return "\033[38;5;250m";
		case Color::White:
			return "\033[38;5;231m";
		case Color::Orange:
			return "\033[38;5;208m";
		case Color::Pink:
			return "\033[38;5;218m";
		case Color::DeepForest:
			return "\033[38;5;23m";
		default:
			return colorCode(Color::White);
	}
}