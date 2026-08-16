#ifndef COLORS01945855
#define COLORS01945855

enum class Color 
{
	Green,
	DarkGreen,
	Blue,
	Brown,
	Silver,
	White,
	Orange,
	Pink,
	DeepForest
};

constexpr const char* COLOR_RESET{ "\033[0m" };

const char* colorCode(Color color);

#endif