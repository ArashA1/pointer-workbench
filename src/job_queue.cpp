#include "linked_list.hpp"

#include <iostream>
#include <string>
#include <vector>

struct Job {
    int priority;
    std::string label;

    bool operator<(const Job& other) const {
        return priority < other.priority;
    }
};

int main() {
    LinkedList<Job> incoming{{2, "health-check"}, {1, "read"}, {1, "validate"}};
    const Job* health_check_addr = &incoming.front();

    LinkedList<Job> remaining = incoming.split(1);
    remaining.sort();
    remaining.merge_with(incoming);

    std::vector<std::string> order;
    const Job* final_health_check_addr = nullptr;
    for (const auto& job : remaining) {
        order.push_back(job.label);
        if (job.label == "health-check") {
            final_health_check_addr = &job;
        }
    }

    if (!incoming.empty()
        || order != std::vector<std::string>{"read", "validate", "health-check"}
        || final_health_check_addr != health_check_addr) {
        std::cerr << "Merge or sort did not preserve stability, ownership, or node addresses.\n";
        return 1;
    }

    std::cout << order[0] << " -> " << order[1] << " -> " << order[2] << '\n';
    return 0;
}
