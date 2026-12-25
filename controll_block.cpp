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
    printf("unique_ptr size: %zu\nshared_ptr size: %zu\nweak_ptr size: %zu\n",
                sizeof(std::unique_ptr<int>),
                sizeof(std::shared_ptr<int>),
                sizeof(std::weak_ptr<int>));
    mallocs = 0;    
    std::make_shared<T>();
    std::cout << "mallocs with std::shared_ptr<T>(new T): " << mallocs << '\n';
    mallocs = 0;
    std::shared_ptr<T>(new T);

    std::cout << "mallocs with std::make_shared<T>() "<< mallocs << '\n';
}