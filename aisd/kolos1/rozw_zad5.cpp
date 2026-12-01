#include <iostream>
#include <string>
#include <map>

using namespace std;

map<char, char> dopasowania = {
    {'(', ')'},
    {'[', ']'},
    {'{', '}'}
};

struct Node {
    char val;
    Node* next;
};

struct Stack {
    Node* top = nullptr;
    
    void push(char value) {
        Node* newN = new Node();
        newN->val = value;
        newN->next = top;
        top = newN;
    }
    
    void pop() {
        if (top == nullptr) return;
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    
    char peek() const {
        if (top != nullptr) {
            return top->val;
        }
        return '\0';
    }
    
    bool isEmpty() const {
        return top == nullptr;
    }
    
    ~Stack() {
        while (top != nullptr) {
            pop();
        }
    }
};

string validate(const string& s) {
    Stack stos;
    int n = s.length();

    for (int i = 0; i < n; i++) {
        char znak = s[i];

        if (dopasowania.count(znak)) {
            stos.push(znak);
        } 
        else if (znak == ')' || znak == ']' || znak == '}') {
            if (stos.isEmpty()) {
                return "BŁĄD @ " + to_string(i) + ": niespodziewany zamykający " + znak;
            }

        char peak = stos.peek();
            char oczekiwanyZ = dopasowania[peak];

            if (znak == oczekiwanyZ) {
                stos.pop();
            } 
            else {
                return "BŁĄD @ " + to_string(i) + ": oczekiwano " + oczekiwanyZ + ", otrzymano " + znak;
            }
        }
    }

    if (!stos.isEmpty()) {
        char brakujaceZ = dopasowania[stos.peek()];
        return "BŁĄD: koniec wejścia, brak zamknięcia dla " + string(1, brakujaceZ);
    }

    return "OK";
}

int main() {
    string testy[] = {
        "a*(b+[c-d])",
        "( [ ] }",
        "([a+b]",
        "())",
        "(a + b] * [c - {d / e}]",
        "a*(d+c)]"
    };

    for (const string& s : testy) {
        cout << "s = \"" << s << "\" -> " << validate(s) << endl;
    }

    return 0;
}
