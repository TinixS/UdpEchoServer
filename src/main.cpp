#include <iostream>

class Character
{
public:
    int *health;
    Character(int hp = 100)
    {
        health = new int(hp);
    }
    Character(const Character &other)
    {
        health = new int(*other.health);
    }
    ~Character()
    {
        delete health;
    }
};

int main()
{
    Character first;
    Character second = first;
    *first.health -= 50;
    std::cout << "first: " << *first.health << std::endl;
    std::cout << "second: " << *second.health << std::endl;

}