#include <iostream>
#include <deque>
#include <string>

enum class PassengerType { VIP, REG };

class AirportCheckIn {
private:
    std::deque<std::string> vipQueue;
    std::deque<std::string> regQueue;

    std::string formatQueue(const std::deque<std::string>& q) const {
        if (q.empty()) {
            return "(pusta)";
        }
        std::string result;
        for (size_t i = 0; i < q.size(); ++i) {
            result += q[i];
            if (i + 1 < q.size()) {
                result += " <- ";
            }
        }
        return result;
    }

public:
    void arrive(const std::string& name, PassengerType type) {
        if (type == PassengerType::VIP) {
            vipQueue.push_back(name);
        } else {
            regQueue.push_back(name);
        }
    }

    void serve() {
        if (!vipQueue.empty()) {
            std::cout << "Obsłużono: " << vipQueue.front() << " (VIP)" << std::endl;
            vipQueue.pop_front();
        } else if (!regQueue.empty()) {
            std::cout << "Obsłużono: " << regQueue.front() << " (REG)" << std::endl;
            regQueue.pop_front();
        } else {
            std::cout << "Brak pasażerów" << std::endl;
        }
    }

    void peek() const {
        if (!vipQueue.empty()) {
            std::cout << "Następny: " << vipQueue.front() << " (VIP)" << std::endl;
        } else if (!regQueue.empty()) {
            std::cout << "Następny: " << regQueue.front() << " (REG)" << std::endl;
        } else {
            std::cout << "Brak pasażerów" << std::endl;
        }
    }

    void queue(PassengerType type) const {
        if (type == PassengerType::VIP) {
            std::cout << "VIP: " << formatQueue(vipQueue) << std::endl;
        } else {
            std::cout << "REG: " << formatQueue(regQueue) << std::endl;
        }
    }

    void status() const {
        std::cout << "VIP: " << formatQueue(vipQueue) 
                  << " | REG: " << formatQueue(regQueue) << std::endl;
    }

    size_t count() const {
        return vipQueue.size() + regQueue.size();
    }
};

int main() {
    AirportCheckIn airport;

    airport.arrive("Anna", PassengerType::REG);
    airport.arrive("Bartek", PassengerType::VIP);
    airport.arrive("Celina", PassengerType::REG);

    airport.peek();
    airport.serve();
    airport.serve();
    airport.status();
    std::cout << airport.count() << std::endl;
    airport.serve();
    airport.serve();

    return 0;
}