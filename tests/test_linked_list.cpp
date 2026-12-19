#include "linked_list.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

namespace {

template <typename T>
std::vector<T> to_vector(const LinkedList<T>& list) {
    std::vector<T> result;
    for (const auto& value : list) {
        result.push_back(value);
    }
    return result;
}

template <typename T>
std::vector<T> to_reverse_vector(const LinkedList<T>& list) {
    std::vector<T> result;
    auto it = list.end();
    while (it != list.begin()) {
        --it;
        result.push_back(*it);
    }
    return result;
}

template <typename T>
void assert_links_consistent(const LinkedList<T>& list, const std::vector<T>& expected) {
    assert(list.size() == static_cast<int>(expected.size()));
    assert(list.empty() == expected.empty());
    assert(to_vector(list) == expected);

    std::vector<T> expected_rev(expected.rbegin(), expected.rend());
    assert(to_reverse_vector(list) == expected_rev);
}

void test_insert_and_iterators() {
    LinkedList<int> list;
    assert_links_consistent(list, {});

    list.insert_front(2);
    list.insert_front(1);
    list.insert_back(3);
    list.insert_back(4);
    assert_links_consistent(list, {1, 2, 3, 4});

    auto it = list.begin();
    assert(*it == 1);
    assert(*(it++) == 1);
    assert(*it == 2);
    assert(*(++it) == 3);
    assert(*(it--) == 3);
    assert(*it == 2);
    assert(*(--it) == 1);
    assert(it == list.begin());

    LinkedList<int> copy(list);
    copy.insert_back(5);
    assert_links_consistent(list, {1, 2, 3, 4});
    assert_links_consistent(copy, {1, 2, 3, 4, 5});

    LinkedList<int> moved(std::move(copy));
    assert_links_consistent(moved, {1, 2, 3, 4, 5});
    assert_links_consistent(copy, {});
}

void test_reverse_and_reverse_nth() {
    LinkedList<int> empty;
    empty.reverse();
    empty.reverse_nth(3);
    assert_links_consistent(empty, {});

    LinkedList<int> single{42};
    single.reverse();
    single.reverse_nth(2);
    assert_links_consistent(single, {42});

    LinkedList<int> list{1, 2, 3, 4, 5, 6, 7};
    std::map<int, const int*> addrs;
    for (const auto& v : list) {
        addrs[v] = &v;
    }

    list.reverse();
    assert_links_consistent(list, {7, 6, 5, 4, 3, 2, 1});
    for (const auto& v : list) {
        assert(&v == addrs[v]);
    }

    list.reverse();
    list.reverse_nth(1);
    assert_links_consistent(list, {1, 2, 3, 4, 5, 6, 7});

    list.reverse_nth(3);
    assert_links_consistent(list, {3, 2, 1, 6, 5, 4, 7});
    for (const auto& v : list) {
        assert(&v == addrs[v]);
    }

    list.reverse_nth(10);
    assert_links_consistent(list, {7, 4, 5, 6, 1, 2, 3});
}

void test_waterfall() {
    LinkedList<int> two{1, 2};
    two.waterfall();
    assert_links_consistent(two, {1, 2});

    LinkedList<int> list{1, 2, 3, 4, 5, 6, 7, 8};
    std::map<int, const int*> addrs;
    for (const auto& v : list) {
        addrs[v] = &v;
    }

    list.waterfall();
    assert_links_consistent(list, {1, 3, 5, 7, 2, 6, 4, 8});
    for (const auto& v : list) {
        assert(&v == addrs[v]);
    }
}

void test_split_and_address_stability() {
    LinkedList<int> list{10, 20, 30, 40, 50};
    std::map<int, const int*> addrs;
    for (const auto& v : list) {
        addrs[v] = &v;
    }

    LinkedList<int> overflow = list.split(10);
    assert_links_consistent(list, {10, 20, 30, 40, 50});
    assert_links_consistent(overflow, {});

    LinkedList<int> right = list.split(2);
    assert_links_consistent(list, {10, 20});
    assert_links_consistent(right, {30, 40, 50});
    for (const auto& v : list) {
        assert(&v == addrs[v]);
    }
    for (const auto& v : right) {
        assert(&v == addrs[v]);
    }

    LinkedList<int> all = right.split(0);
    assert_links_consistent(right, {});
    assert_links_consistent(all, {30, 40, 50});
}

void test_merge_with_and_stability() {
    struct Entry {
        int key;
        std::string tag;

        bool operator<(const Entry& other) const {
            return key < other.key;
        }
    };

    LinkedList<Entry> a{{1, "a1"}, {3, "a3"}, {5, "a5"}};
    LinkedList<Entry> b{{1, "b1"}, {2, "b2"}, {3, "b3"}, {6, "b6"}};
    const Entry* a1_addr = &a.front();

    a.merge_with(b);
    assert(b.empty());
    assert(&a.front() == a1_addr);

    std::vector<std::string> tags;
    for (const auto& e : a) {
        tags.push_back(e.tag);
    }
    assert((tags == std::vector<std::string>{"a1", "b1", "b2", "a3", "b3", "a5", "b6"}));

    LinkedList<int> empty_left;
    LinkedList<int> nonempty_right{1, 2, 3};
    empty_left.merge_with(nonempty_right);
    assert_links_consistent(empty_left, {1, 2, 3});
    assert_links_consistent(nonempty_right, {});
}

void test_mergesort_exhaustive() {
    LinkedList<int> empty;
    empty.sort();
    assert_links_consistent(empty, {});

    LinkedList<int> reversed{5, 4, 3, 2, 1};
    reversed.sort();
    assert_links_consistent(reversed, {1, 2, 3, 4, 5});

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(-50, 50);
    LinkedList<int> random_list;
    std::vector<int> expected;
    std::map<int, std::vector<const int*>> orig_addrs;

    for (int i = 0; i < 200; ++i) {
        int val = dist(rng);
        random_list.insert_back(val);
        expected.push_back(val);
    }
    for (const auto& v : random_list) {
        orig_addrs[v].push_back(&v);
    }

    random_list.sort();
    std::sort(expected.begin(), expected.end());
    assert_links_consistent(random_list, expected);

    std::map<int, std::vector<const int*>> sorted_addrs;
    for (const auto& v : random_list) {
        sorted_addrs[v].push_back(&v);
    }
    assert(sorted_addrs == orig_addrs);
}

}  // namespace

int main() {
    test_insert_and_iterators();
    test_reverse_and_reverse_nth();
    test_waterfall();
    test_split_and_address_stability();
    test_merge_with_and_stability();
    test_mergesort_exhaustive();
    std::cout << "All LinkedList tests passed.\n";
    return 0;
}
