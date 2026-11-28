#include <string>
#include <iostream>

enum Quality {
	TRASH, // valueless
	MUNDANE,
	COMMON,
	RARE,
	UNIQUE // one-of-a-kind
};

class Prize
{
public:
	Prize(std::string& name, Quality& quality) 
		: _name(name), _quality(quality) {}

	static void PrintPrize(Prize prize);
	int QualityValue();

	// Getters
	std::string GetName();
	Quality GetQuality();

private:
	std::string _name;
	Quality _quality;
};

