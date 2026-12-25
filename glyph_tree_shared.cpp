#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <cstdlib>  

class Row;

class Glyph {
public:
    std::shared_ptr<Row> parent;
    std::string text;
};

class Row{
public:
    std::vector<std::shared_ptr<Glyph>> children;
};

std::shared_ptr<Glyph> make_glyph(std::shared_ptr<Row>& row, std::string text) {
    std::shared_ptr<Glyph> glyph = std::make_shared<Glyph>();
    glyph->text = text;
    glyph->parent = row;
    row->children.push_back(glyph);
    return glyph;
}

int main() {
    std::shared_ptr<Row> row = std::make_shared<Row>();
    make_glyph(row, "hello, there is nothing here, sorry");
    row.reset();
    std::cout << "program ended, everything is okay\n"; 
}