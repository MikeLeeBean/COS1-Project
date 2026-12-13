#pragma once

#include <string>
#include "Helper.h"
#include "Enums.h"

class Prize
{
public:
	Prize(std::string& name, Quality quality, unsigned int quantity = 0)
		: _name(name), _quality(quality), _quantity(quantity) {}

	~Prize();

	// Prints prize's stats
	static void PrintPrize(const Prize& prize);
	// Converts the prize's Quality into a monetary value
	int QualityValue() const;
	// Increases quantity by the given amount
	void GivePrize(int add);
	// Decreases quantity by the given amount
	void TakePrize(int sub);

	// Getters
	std::string GetName() const;
	Quality GetQuality() const;
	unsigned int GetQuantity() const;

private:
	std::string _name;
	Quality _quality;
	unsigned int _quantity;
};

