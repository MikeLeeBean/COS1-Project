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
	Prize(std::string& name, Quality& quality, unsigned int quantity = 0)
		: _name(name), _quality(quality), _quantity(quantity) {}

	static void PrintPrize(const Prize& prize);
	int QualityValue() const;

	// Getters
	std::string GetName() const;
	Quality GetQuality() const;

private:
	std::string _name;
	Quality _quality;
	unsigned int _quantity;
};

