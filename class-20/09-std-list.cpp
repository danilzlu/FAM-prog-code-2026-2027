#include <iostream>
#include <list>

int main() {
    std::list<int> values;
    values.push_front(10);
    values.push_front(20);
    values.push_front(30);
    std::cout << values.front() << ' ' << values.back() << '\n';
    values.pop_back();
    std::cout << values.back() << '\n';
}
