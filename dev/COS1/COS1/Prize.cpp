#include "Prize.h"
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

Prize::~Prize()
{
}

void Prize::PrintPrize(const Prize& prize) // prints out the name and quality of the prize
{
	std::string strQual = "Trash";

	switch (prize._quality) {
	case TRASH:
		break;
	case MUNDANE:
		strQual = "Mundane";
		break;
	case COMMON:
		strQual = "Common";
		break;
	case RARE:
		strQual = "Rare";
		break;
	case UNIQUE:
		strQual = "Unique";
		break;
	};

	std::cout << "Prize Name: " << prize._name << std::endl;
	std::cout << "Quality: " << strQual << std::endl;
	std::cout << "Owned: " << prize._quantity << std::endl;
}

int Prize::QualityValue() const // returns an integer based on the prize's quality
{
	int value = 0;
	switch (_quality) {
	case TRASH:
		break;
	case MUNDANE:
		value = 1;
		break;
	case COMMON:
		value = 10;
		break;
	case RARE:
		value = 100;
		break;
	case UNIQUE:
		value = 1000;
		break;
	};
	return value;
}

void Prize::GivePrize(int add)
{
	_quantity += add;
}

void Prize::TakePrize(int sub)
{
	_quantity -= sub;
}

std::string Prize::GetName() const
{
	return _name;
}

Quality Prize::GetQuality() const
{
	return _quality;
}

unsigned int Prize::GetQuantity() const
{
	return _quantity;
}
