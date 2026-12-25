#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <cstdlib>

class Document;

class View_Window : public std::enable_shared_from_this<View_Window> {
public:
    std::shared_ptr<Document> parent;
    std::string displayed_text;
    void open_document(std::shared_ptr<Document> doc);
};

class Document {
public:
    std::vector<std::weak_ptr<View_Window>> windows;
    
    // Goes through all the open windows and changes text in them according to changes in document. Returns ammount of windows changed
    int redact_text(std::string new_text) {
        doc_text = new_text;
        int change_counter = 0;
        for (long unsigned i = 0; i < windows.size();) {
            std::shared_ptr curr_window = windows[i].lock();
            if (curr_window) {
                i++;
                change_counter++;
                curr_window->displayed_text = doc_text;
            } else {
                windows.erase(windows.begin()+i);
            }
        }
        return change_counter;
    }
    // refresh all the text in all the windows. Same as redact but without redacting
    int refresh_text() {
        int change_counter = 0;
        for (long unsigned i = 0; i < windows.size();) {
            std::shared_ptr curr_window = windows[i].lock();
            if (curr_window) {
                i++;
                change_counter++;
                curr_window->displayed_text = doc_text;
            } else {
                windows.erase(windows.begin()+i);
            }
        }
        return change_counter;
    }
    int print_all_windows() {
        int print_counter = 0;
        for (long unsigned i = 0; i < windows.size();) {
            std::shared_ptr curr_window = windows[i].lock();
            if (curr_window) {
                i++;
                std::cout << "window number " << print_counter << ": " << curr_window->displayed_text << "\n";
                print_counter++;
            } else {
                windows.erase(windows.begin()+i);
            }
        }
        return print_counter;
    }
private:
    std::string doc_text;
};

// I hate doing this but I guess I'll just be doing class methods seperately from now on
void View_Window::open_document(std::shared_ptr<Document> doc) {
    parent = doc;
    doc->windows.push_back(shared_from_this());
    doc->refresh_text();
}

int main() {
    std::cout << "first I create one window just to show it\n";
    std::shared_ptr<Document> document = std::make_shared<Document>();
    document->redact_text("something something");
    std::shared_ptr<View_Window> window1 = std::make_shared<View_Window>();
    window1->open_document(document);
    document->print_all_windows();
    
    std::cout << "\nthen we make two new windows and change text on all of them\n";
    std::shared_ptr<View_Window> window2 = std::make_shared<View_Window>();
    window2->open_document(document);
    std::shared_ptr<View_Window> window3 = std::make_shared<View_Window>();
    window2->open_document(document);
    document->redact_text("new text!!!!");
    document->print_all_windows();
    
    std::cout << "\nfinally we reset() one window to show that if the window terminates document successfully skips over it\n";
    window1.reset();
    document->print_all_windows();
}