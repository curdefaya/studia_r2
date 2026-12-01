#include <iostream>
#include <vector>
#include <string>

class BookStack {
private:
    std::vector<std::string> stack;

public:
    void push(const std::string& title) {
        stack.push_back(title);
    }

    void pop() {
        if (stack.empty()) {
            std::cout << "Stos jest pusty, nie można zdjąć książki." << std::endl;
            return;
        }
        std::cout << "Zdjęto: " << stack.back() << std::endl;
        stack.pop_back();
    }

    void top() const {
        if (stack.empty()) {
            std::cout << "Na wierzchu: (brak - stos pusty)" << std::endl;
            return;
        }
        std::cout << "Na wierzchu: " << stack.back() << std::endl;
    }

    void list() const {
        std::cout << "Stos: ";
        if (stack.empty()) {
            std::cout << "(pusty)" << std::endl;
            return;
        }
        for (size_t i = 0; i < stack.size(); ++i) {
            std::cout << stack[i];
            if (i + 1 < stack.size()) {
                std::cout << " -> ";
            }
        }
        std::cout << std::endl;
    }
};

int main() {
    BookStack library;

    library.push("Algorytmy");
    library.push("Struktury danych");
    library.top();
    library.list();
    library.pop();
    library.top();

    return 0;
}