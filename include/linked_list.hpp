#pragma once

#include <cstddef>
#include <iostream>
#include <iterator>
#include <utility>

template <typename T>
class LinkedList {
  private:
    struct Node {
        Node* next = nullptr;
        Node* prev = nullptr;
        T data;

        explicit Node(const T& value) : data(value) {}
        explicit Node(T&& value) : data(std::move(value)) {}
    };

  public:
    class Iterator {
      public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        Iterator() = default;
        explicit Iterator(Node* current, Node* tail = nullptr)
            : current_(current), tail_(tail) {}

        Iterator& operator++() {
            current_ = current_->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator copy(*this);
            ++(*this);
            return copy;
        }

        Iterator& operator--() {
            current_ = (current_ != nullptr) ? current_->prev : tail_;
            return *this;
        }

        Iterator operator--(int) {
            Iterator copy(*this);
            --(*this);
            return copy;
        }

        bool operator==(const Iterator& rhs) const {
            return current_ == rhs.current_;
        }

        bool operator!=(const Iterator& rhs) const {
            return current_ != rhs.current_;
        }

        reference operator*() const {
            return current_->data;
        }

        pointer operator->() const {
            return &(current_->data);
        }

      private:
        Node* current_ = nullptr;
        Node* tail_ = nullptr;
    };

    LinkedList() = default;

    template <typename InputIt>
    LinkedList(InputIt first, InputIt last) {
        for (InputIt it = first; it != last; ++it) {
            insert_back(*it);
        }
    }

    LinkedList(std::initializer_list<T> init) {
        for (const auto& value : init) {
            insert_back(value);
        }
    }

    LinkedList(const LinkedList& other) {
        copy_from(other);
    }

    LinkedList& operator=(const LinkedList& rhs) {
        if (this != &rhs) {
            clear();
            copy_from(rhs);
        }
        return *this;
    }

    LinkedList(LinkedList&& other) noexcept
        : head_(std::exchange(other.head_, nullptr)),
          tail_(std::exchange(other.tail_, nullptr)),
          length_(std::exchange(other.length_, 0)) {}

    LinkedList& operator=(LinkedList&& rhs) noexcept {
        if (this != &rhs) {
            clear();
            head_ = std::exchange(rhs.head_, nullptr);
            tail_ = std::exchange(rhs.tail_, nullptr);
            length_ = std::exchange(rhs.length_, 0);
        }
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    int size() const {
        return length_;
    }

    bool empty() const {
        return length_ == 0;
    }

    Iterator begin() const {
        return Iterator(head_, tail_);
    }

    Iterator end() const {
        return Iterator(nullptr, tail_);
    }

    const T& front() const {
        return head_->data;
    }

    const T& back() const {
        return tail_->data;
    }

    void clear() {
        Node* current = head_;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        length_ = 0;
    }

    void insert_front(const T& value) {
        Node* node = new Node(value);
        if (length_ == 0) {
            head_ = node;
            tail_ = node;
        } else {
            node->next = head_;
            head_->prev = node;
            head_ = node;
        }
        ++length_;
    }

    void insert_back(const T& value) {
        Node* node = new Node(value);
        if (length_ == 0) {
            head_ = node;
            tail_ = node;
        } else {
            node->prev = tail_;
            tail_->next = node;
            tail_ = node;
        }
        ++length_;
    }

    // Moves every other node (starting at index 1) to the back without allocating.
    void waterfall() {
        if (length_ <= 2) {
            return;
        }
        Node* current = head_;
        for (int index = 0; current != tail_; ++index) {
            Node* next = current->next;
            if (index % 2 != 0) {
                current->prev->next = current->next;
                current->next->prev = current->prev;
                tail_->next = current;
                current->prev = tail_;
                current->next = nullptr;
                tail_ = current;
            }
            current = next;
        }
    }

    // Reverses the entire list in place without allocating.
    void reverse() {
        Node* s = head_;
        Node* e = tail_;
        reverse_range(s, e);
    }

    // Reverses contiguous blocks of size n in place without allocating.
    void reverse_nth(int n) {
        if (length_ <= 1 || n <= 1) {
            return;
        }
        if (n >= length_) {
            reverse();
            return;
        }

        Node* block_start = head_;
        while (block_start != nullptr) {
            Node* block_end = block_start;
            for (int step = 1; step < n && block_end->next != nullptr; ++step) {
                block_end = block_end->next;
            }
            reverse_range(block_start, block_end);
            block_start = block_end->next;
        }
    }

    // Splits the list at split_point without reallocating nodes and returns the tail segment.
    LinkedList<T> split(int split_point) {
        if (split_point >= length_) {
            return LinkedList<T>();
        }
        if (split_point < 0) {
            split_point = 0;
        }

        Node* second_head = split_nodes(head_, split_point);
        const int original_length = length_;

        if (second_head == head_) {
            head_ = nullptr;
            tail_ = nullptr;
            length_ = 0;
        } else {
            tail_ = head_;
            while (tail_->next != nullptr) {
                tail_ = tail_->next;
            }
            length_ = split_point;
        }

        LinkedList<T> second;
        second.head_ = second_head;
        second.tail_ = second_head;
        if (second.tail_ != nullptr) {
            while (second.tail_->next != nullptr) {
                second.tail_ = second.tail_->next;
            }
        }
        second.length_ = original_length - split_point;
        return second;
    }

    // Merges another sorted list into this sorted list in place, leaving other empty.
    void merge_with(LinkedList<T>& other) {
        if (this == &other || other.empty()) {
            return;
        }
        if (empty()) {
            head_ = std::exchange(other.head_, nullptr);
            tail_ = std::exchange(other.tail_, nullptr);
            length_ = std::exchange(other.length_, 0);
            return;
        }

        head_ = merge_nodes(head_, other.head_);
        tail_ = head_;
        while (tail_->next != nullptr) {
            tail_ = tail_->next;
        }
        length_ += other.length_;

        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.length_ = 0;
    }

    // Sorts the list stably using recursive merge sort without allocating nodes.
    void sort() {
        if (length_ <= 1) {
            return;
        }
        head_ = mergesort_nodes(head_, length_);
        tail_ = head_;
        while (tail_->next != nullptr) {
            tail_ = tail_->next;
        }
    }

    void print(std::ostream& os = std::cout) const {
        os << "<";
        for (Node* current = head_; current != nullptr; current = current->next) {
            os << " " << current->data;
        }
        os << " >";
    }

  private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int length_ = 0;

    void copy_from(const LinkedList& other) {
        for (Node* current = other.head_; current != nullptr; current = current->next) {
            insert_back(current->data);
        }
    }

    static Node* split_nodes(Node* start, int split_point) {
        if (start == nullptr || split_point == 0) {
            return start;
        }
        Node* current = start;
        for (int step = 0; step < split_point && current != nullptr; ++step) {
            current = current->next;
        }
        if (current != nullptr && current->prev != nullptr) {
            current->prev->next = nullptr;
            current->prev = nullptr;
        }
        return current;
    }

    void reverse_range(Node*& start, Node*& end) {
        if (start == nullptr || end == nullptr || start == end) {
            return;
        }

        // Snapshot pointers so calls like reverse_range(head_, tail_) avoid aliasing.
        Node* orig_start = start;
        Node* orig_end = end;
        Node* before = orig_start->prev;
        Node* after = orig_end->next;

        Node* current = orig_start;
        while (current != after) {
            Node* next = current->next;
            current->next = current->prev;
            current->prev = next;
            current = next;
        }

        if (before != nullptr) {
            before->next = orig_end;
        } else {
            head_ = orig_end;
        }
        orig_end->prev = before;

        if (after != nullptr) {
            after->prev = orig_start;
        } else {
            tail_ = orig_start;
        }
        orig_start->next = after;

        start = orig_end;
        end = orig_start;
    }

    static Node* merge_nodes(Node* first, Node* second) {
        if (first == nullptr) {
            return second;
        }
        if (second == nullptr) {
            return first;
        }

        Node* merged_head = nullptr;
        if (second->data < first->data) {
            merged_head = second;
            second = second->next;
        } else {
            merged_head = first;
            first = first->next;
        }
        merged_head->prev = nullptr;

        Node* merged_tail = merged_head;
        while (first != nullptr && second != nullptr) {
            if (second->data < first->data) {
                merged_tail->next = second;
                second->prev = merged_tail;
                second = second->next;
            } else {
                merged_tail->next = first;
                first->prev = merged_tail;
                first = first->next;
            }
            merged_tail = merged_tail->next;
        }

        Node* remainder = (first != nullptr) ? first : second;
        merged_tail->next = remainder;
        remainder->prev = merged_tail;
        return merged_head;
    }

    static Node* mergesort_nodes(Node* start, int chain_length) {
        if (start == nullptr || chain_length <= 1) {
            if (start != nullptr) {
                start->prev = nullptr;
                start->next = nullptr;
            }
            return start;
        }

        const int left_length = chain_length / 2;
        const int right_length = chain_length - left_length;

        Node* middle = start;
        for (int i = 0; i < left_length; ++i) {
            middle = middle->next;
        }
        middle->prev->next = nullptr;
        middle->prev = nullptr;

        Node* left = mergesort_nodes(start, left_length);
        Node* right = mergesort_nodes(middle, right_length);
        return merge_nodes(left, right);
    }
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const LinkedList<T>& list) {
    list.print(os);
    return os;
}
