#include <cstddef>
#include <iostream>
#include <list>
#include <unordered_map>

int main() {
    std::size_t capacity, n;
    if (!(std::cin >> capacity >> n)) {
        return 1;
    }

    std::list<int> cache;
    std::unordered_map<int, std::list<int>::iterator> index;
    std::size_t hits = 0;

    for (std::size_t i = 0; i < n; ++i) {
        int key;
        if (!(std::cin >> key)) {
            return 1;
        }
        if (capacity == 0) {
            continue;
        }
        auto it = index.find(key);
        if (it != index.end()) {
            ++hits;
            cache.splice(cache.begin(), cache, it->second);
            continue;
        }
        if (cache.size() == capacity) {
            index.erase(cache.back());
            cache.pop_back();
        }
        cache.push_front(key);
        index[key] = cache.begin();
    }

    std::cout << hits << '\n';
}
