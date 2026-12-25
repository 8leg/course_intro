#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <cstdlib>

class Row;

class Glyph {
public:
    std::weak_ptr<Row> parent;
    std::string text;
};

class Row : public std::enable_shared_from_this<Row>{
public:
    std::vector<std::shared_ptr<Glyph>> children;
    Row() {
        std::shared_ptr<Glyph> glyph = std::make_shared<Glyph>(); 
        children.push_back(glyph);
        glyph->parent = shared_from_this();
        std::cout << "B\n";
    }
};

int main() {
    std::shared_ptr row = std::make_shared<Row>();
}