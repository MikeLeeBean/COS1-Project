#include <iostream> 

class Example
{
private:
    int num = 0;
public:
    void DisplayPrompt()
    {
        std::cout << "What is up!" << num;
    }
};

int main()
{
    Example* object = new Example();
    object = nullptr;
    object->DisplayPrompt();
}
