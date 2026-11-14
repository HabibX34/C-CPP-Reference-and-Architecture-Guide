#include <iostream>

//! inheritance
//? allows a new class to inherit member var and member fun from an existing class 

//& create Entity class
class Entity {
public:
	float X, Y;

	void Move(float x, float y) {
		X += x;
		Y += Y;
	}
};


//& class Player
class Player : public Entity /// this will add every thing at Public Entity
/// if you want to inherit one more class write ',' after that the second inheritance
{
public:
	std::string Name;

	Player() {
		Name = "None";
		X = 0.0f;
		Y = 0.0f;
	}

	Player(std::string name, float x, float y) {
		Name = name;
		X = x;
		Y = y;
	}

	void PrintInfo() const {
		std::cout << "Player Name: " << Name << std::endl;
		std::cout << "Player X: " << X << std::endl;
		std::cout << "Player Y: " << Y << std::endl;
	 }

};

int main() {
    //& create an object
	Player P1("Person", 433.5f, 22.6f);
	P1.PrintInfo();
	P1.Move(4.5f, 2.4f);
	P1.PrintInfo();
    std::cout << P1.X << std::endl;
	return 0;
}