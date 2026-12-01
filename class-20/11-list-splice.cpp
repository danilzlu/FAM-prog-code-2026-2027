#include <iostream>
#include <list>

int main() {
    std::list<int> values = {10, 20, 30};
    auto it = values.begin();
    ++it;
    values.splice(values.begin(), values, it);
    for (int x : values) {
        std::cout << x << ' ';
    }
    std::cout << '\n' << *it << '\n';
}
