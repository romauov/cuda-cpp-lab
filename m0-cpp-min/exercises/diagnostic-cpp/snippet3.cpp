#include <cstdio>
#include <vector>

struct Item {
    int id;
    double weight;
};

double total_weight(const std::vector<Item>& items) {
    double sum = 0.0;
    for (const Item& it : items) sum += it.weight;
    return sum;
}

int main() {
    std::vector<Item> v{{1, 1.5}, {2, 2.5}, {3, 3.0}};
    double before = total_weight(v);
    for (Item it : v) it.weight = 0.0;
    double after_copy = total_weight(v);
    for (Item& it : v) it.weight *= 2.0;
    double after_ref = total_weight(v);
    printf("%.1f %.1f %.1f\n", before, after_copy, after_ref);
}
