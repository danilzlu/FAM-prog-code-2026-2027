#include <iostream>
#include <unordered_map>

int main() {
    std::unordered_map<int, int> values;
    values[10] = 100;
    values[20] = 200;
    auto it = values.find(20);
    if (it != values.end()) {
        std::cout << it->second << '\n';
    }
    values.erase(10);
}
