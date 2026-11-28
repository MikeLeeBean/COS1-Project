#include "Prize.h"
#include "Helper.h"	
#include <vector>
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

class Inventory
{
public:
	Inventory(std::string name, int money) 
		: _name(name), _money(money) {}

	void CreatePrize();

	//Getters
	std::string GetName() const;
	int GetMoney() const;

	//Setters
	void SetName(std::string& name);
	void SetMoney(int money);
private:
	std::string _name;
	int _money;

	std::vector<Prize> _trash;
	std::vector<Prize> _mundane;
	std::vector<Prize> _common;
	std::vector<Prize> _rare;
	std::vector<Prize> _unique;
};

