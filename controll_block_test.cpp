#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <cstdlib>

long unsigned mallocs;

class T {};

void* operator new(std::size_t size) {
    void* p = std::malloc(size);
    if (p) {
        mallocs++;
        return p;
    }
    throw std::bad_alloc{};
}

int main() {
    int num = 98;
    std::shared_ptr ptr1 = std::make_shared<int>(num);
    std::cout << "uses "<< ptr1.use_count() << '\n';
    std::shared_ptr ptr2 = ptr1;
    std::weak_ptr ptr3 = ptr1;
    std::cout << "uses "<< ptr1.use_count() << '\n';
    ptr2.reset();
    std::cout << "uses "<< ptr1.use_count() << '\n';
}