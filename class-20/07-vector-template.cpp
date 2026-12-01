#include <cstddef>
#include <iostream>

// A non-owning view, not a fully implemented dynamic array.
template <typename T>
struct VectorView {
    T *data;
    std::size_t size;

    T &get(std::size_t index) {
        return data[index]; // precondition: index < size
    }
};

int main() {
    int a[] = {10, 20};
    double b[] = {1.5, 2.5};
    VectorView<int> ints{a, 2};
    VectorView<double> doubles{b, 2};
    ints.get(1) = 42;
    std::cout << ints.get(1) << ' ' << doubles.get(0) << '\n';
    // double *bad = &ints.get(0); // compile-time type error
}
