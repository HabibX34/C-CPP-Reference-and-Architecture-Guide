#include <iostream>
#include <deque>

int main() {
	std::deque<int> de;
	de.push_back(1);
	de.push_front(2);
	de.push_back(3);
	de.push_front(4);
	de.push_back(5);
	de.push_front(6);

	for (auto itr = de.begin(); itr != de.end(); itr++) {
		std::cout << (*itr) << ' ';
	}


	
    return 0;
}