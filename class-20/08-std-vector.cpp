#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> ints;
    ints.push_back(10);
    ints.push_back(20);
    std::cout << ints[1] << '\n';

    std::vector<std::string> names;
    names.push_back("Alice");
    names.push_back("Bob");
    auto copy = names;
    names[0] = "David";
    std::cout << names[0] << '\n' << copy[0] << '\n';
}
