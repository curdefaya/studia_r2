#include <iostream>
#include <queue>
#include <vector>
#include <string>

struct Message {
    std::string id;
    int priority;
    int timestamp;
};

struct MessageComparator {
    bool operator()(const Message& a, const Message& b) const {
        // W priority_queue na szczycie ląduje element uznany za "największy",
        // więc zwracamy true, gdy 'a' ma niższy priorytet niż 'b'.
        if (a.priority != b.priority) {
            return a.priority < b.priority; // Wyższy priorytet (np. 5 > 3) ma pierwszeństwo
        }
        return a.timestamp > b.timestamp;   // Mniejszy timestamp (starszy) ma pierwszeństwo
    }
};

class MessageBuffer {
private:
    std::priority_queue<Message, std::vector<Message>, MessageComparator> buffer;

public:
    void addMessage(const std::string& id, int priority, int timestamp) {
        if (priority < 1 || priority > 5) {
            std::cout << "Błąd: priorytet musi być z zakresu 1-5." << std::endl;
            return;
        }
        buffer.push({id, priority, timestamp});
    }

    void processNext() {
        if (buffer.empty()) {
            std::cout << "Bufor jest pusty." << std::endl;
            return;
        }
        Message topMsg = buffer.top();
        buffer.pop();
        std::cout << "Przetworzono: " << topMsg.id 
                  << " (priorytet: " << topMsg.priority 
                  << ", czas: " << topMsg.timestamp << ")" << std::endl;
    }

    void displayBuffer() const {
        if (buffer.empty()) {
            std::cout << "Stan bufora: (pusty)" << std::endl;
            return;
        }

        // Kopia kolejki pozwala wyświetlić elementy w kolejności przetwarzania bez usuwania ich z oryginału
        auto temp = buffer;
        std::cout << "Stan bufora (kolejność przetwarzania): ";
        while (!temp.empty()) {
            std::cout << temp.top().id;
            temp.pop();
            if (!temp.empty()) {
                std::cout << " -> ";
            }
        }
        std::cout << std::endl;
    }
};

int main() {
    MessageBuffer sys;

    sys.addMessage("A", 3, 80);
    sys.addMessage("B", 5, 90);
    sys.addMessage("C", 5, 120);
    sys.addMessage("D", 3, 100);

    sys.displayBuffer();

    std::cout << "\nPrzetwarzanie wszystkich komunikatów:\n";
    sys.processNext();
    sys.processNext();
    sys.processNext();
    sys.processNext();

    return 0;
}