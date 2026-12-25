// Day 119 · Coding Problems II: Design Questions in C++
// A parking-lot design with classes, enums and ownership
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

enum class Size { Bike, Car, Truck };

struct Vehicle { std::string plate; Size size; };

class Spot {
public:
    Spot(int id, Size s) : id_(id), size_(s) {}
    bool fits(const Vehicle& v) const { return !taken_ && static_cast<int>(v.size) <= static_cast<int>(size_); }
    void park(const Vehicle& v) { taken_ = v.plate; }
    void leave() { taken_.reset(); }
    int id() const { return id_; }
    bool free() const { return !taken_; }
private:
    int id_;
    Size size_;
    std::optional<std::string> taken_;
};

class ParkingLot {
public:
    explicit ParkingLot(const std::vector<Size>& layout) { for (std::size_t i = 0; i < layout.size(); ++i) spots_.emplace_back(static_cast<int>(i) + 1, layout[i]); }
    std::optional<int> enter(const Vehicle& v, int hour) {
        for (auto& s : spots_)                                   // smallest suitable spot first (spots are sorted by size)
            if (s.fits(v)) { s.park(v); tickets_[v.plate] = {s.id(), hour}; return s.id(); }
        return std::nullopt;
    }
    std::optional<int> exit(const std::string& plate, int hour) {
        auto it = tickets_.find(plate);
        if (it == tickets_.end()) return std::nullopt;
        spots_[static_cast<std::size_t>(it->second.first - 1)].leave();
        int fee = std::max(1, hour - it->second.second) * 20;
        tickets_.erase(it);
        return fee;
    }
    int freeSpots() const { int n = 0; for (const auto& s : spots_) n += s.free(); return n; }
private:
    std::vector<Spot> spots_;
    std::map<std::string, std::pair<int, int>> tickets_;         // plate -> (spot, entry hour)
};

int main() {
    ParkingLot lot({Size::Bike, Size::Bike, Size::Car, Size::Car, Size::Truck});
    std::vector<Vehicle> arrivals{{"HR07-B1", Size::Bike}, {"HR07-C1", Size::Car}, {"HR07-T1", Size::Truck}, {"HR07-C2", Size::Car}, {"HR07-C3", Size::Car}};
    for (const auto& v : arrivals) {
        auto spot = lot.enter(v, 9);
        std::cout << v.plate << (spot ? " -> spot " + std::to_string(*spot) : std::string(" -> lot full for this size")) << '\n';
    }
    std::cout << "free spots: " << lot.freeSpots() << '\n';
    std::cout << "HR07-C1 pays Rs " << *lot.exit("HR07-C1", 12) << '\n';
    std::cout << "unknown plate: " << (lot.exit("XX", 12) ? "paid" : "no ticket") << ", HR07-C3 now gets spot " << *lot.enter({"HR07-C3", Size::Car}, 12) << '\n';
}
