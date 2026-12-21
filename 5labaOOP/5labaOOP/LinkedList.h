#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <stdexcept>
#include <cstddef>

template <class T>
class LinkedList {
private:
    class ListNode {
    public:
        T data_;
        ListNode* next_;

        ListNode(const T& data)
            : data_(data), next_(nullptr) {
        }
    };

    ListNode* head_;
    std::size_t size_;

public:

    class ConstIterator;

    class Iterator {
    private:
        ListNode* node_;

    public:
        Iterator(ListNode* node = nullptr) : node_(node) {}

        T& operator*() {
            return node_->data_;
        }

        Iterator& operator++() {
            node_ = node_->next_;
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return node_ == other.node_;
        }

        bool operator!=(const Iterator& other) const {
            return node_ != other.node_;
        }

        friend class LinkedList<T>;
        friend class ConstIterator;
    };

    class ConstIterator {
    private:
        const ListNode* node_;

    public:
        ConstIterator(const ListNode* node = nullptr)
            : node_(node) {
        }

        ConstIterator(const Iterator& other)
            : node_(other.node_) {
        }

        const T& operator*() const {
            return node_->data_;
        }

        ConstIterator& operator++() {
            node_ = node_->next_;
            return *this;
        }

        bool operator==(const ConstIterator& other) const {
            return node_ == other.node_;
        }

        bool operator!=(const ConstIterator& other) const {
            return node_ != other.node_;
        }

        friend class LinkedList<T>;
    };

    LinkedList() : head_(nullptr), size_(0) {}

    LinkedList(const T* array, std::size_t size)
        : head_(nullptr), size_(0) {
        if (array == nullptr && size != 0) {
            throw std::invalid_argument("Null array");
        }

        try {
            for (std::size_t i = 0; i < size; i++) {
                pushBack(array[i]);
            }
        }
        catch (...) {
            clear();
            throw;
        }
    }

    LinkedList(const LinkedList& other)
        : head_(nullptr), size_(0) {
        try {
            for (ListNode* current = other.head_;
                current != nullptr;
                current = current->next_) {
                pushBack(current->data_);
            }
        }
        catch (...) {
            clear();
            throw;
        }
    }

    LinkedList(LinkedList&& other) noexcept
        : head_(other.head_), size_(other.size_) {
        other.head_ = nullptr;
        other.size_ = 0;
    }

    ~LinkedList() {
        clear();
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            LinkedList temp(other);
            swap(temp);
        }
        return *this;
    }

    LinkedList& operator=(LinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            size_ = other.size_;
            other.head_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    std::size_t getSize() const {
        return size_;
    }

    bool isEmpty() const {
        return size_ == 0;
    }

    Iterator begin() {
        return Iterator(head_);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    ConstIterator begin() const {
        return ConstIterator(head_);
    }

    ConstIterator end() const {
        return ConstIterator(nullptr);
    }

    ConstIterator cbegin() const {
        return ConstIterator(head_);
    }

    ConstIterator cend() const {
        return ConstIterator(nullptr);
    }

    void pushFront(const T& value) {
        ListNode* node = new ListNode(value);
        node->next_ = head_;
        head_ = node;
        size_++;
    }

    void pushBack(const T& value) {
        ListNode* node = new ListNode(value);

        if (head_ == nullptr) {
            head_ = node;
        }
        else {
            ListNode* current = head_;

            while (current->next_ != nullptr) {
                current = current->next_;
            }

            current->next_ = node;
        }

        size_++;
    }

    void insertAt(std::size_t index, const T& value) {
        if (index > size_) {
            throw std::out_of_range("Wrong index");
        }

        if (index == 0) {
            pushFront(value);
            return;
        }

        ListNode* current = head_;

        for (std::size_t i = 0; i < index - 1; i++) {
            current = current->next_;
        }

        ListNode* node = new ListNode(value);
        node->next_ = current->next_;
        current->next_ = node;
        size_++;
    }

    bool insertAfter(const T& key, const T& value) {
        ListNode* current = head_;

        while (current != nullptr) {
            if (current->data_ == key) {
                ListNode* node = new ListNode(value);
                node->next_ = current->next_;
                current->next_ = node;
                size_++;
                return true;
            }

            current = current->next_;
        }

        return false;
    }

    Iterator insert(Iterator position, const T& value) {
        if (position.node_ == head_) {
            pushFront(value);
            return begin();
        }

        ListNode* current = head_;

        while (current != nullptr && current->next_ != position.node_) {
            current = current->next_;
        }

        if (current == nullptr) {
            pushBack(value);
            return Iterator(nullptr);
        }

        ListNode* node = new ListNode(value);
        node->next_ = position.node_;
        current->next_ = node;
        size_++;

        return Iterator(node);
    }

    Iterator find(const T& key) {
        ListNode* current = head_;

        while (current != nullptr) {
            if (current->data_ == key) {
                return Iterator(current);
            }

            current = current->next_;
        }

        return end();
    }

    ConstIterator find(const T& key) const {
        ListNode* current = head_;

        while (current != nullptr) {
            if (current->data_ == key) {
                return ConstIterator(current);
            }

            current = current->next_;
        }

        return end();
    }

    void popFront() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }

        ListNode* temp = head_;
        head_ = head_->next_;
        delete temp;
        size_--;
    }

    void popBack() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }

        if (head_->next_ == nullptr) {
            delete head_;
            head_ = nullptr;
        }
        else {
            ListNode* current = head_;

            while (current->next_->next_ != nullptr) {
                current = current->next_;
            }

            delete current->next_;
            current->next_ = nullptr;
        }

        size_--;
    }

    void removeAt(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Wrong index");
        }

        if (index == 0) {
            popFront();
            return;
        }

        ListNode* current = head_;

        for (std::size_t i = 0; i < index - 1; i++) {
            current = current->next_;
        }

        ListNode* temp = current->next_;
        current->next_ = temp->next_;

        delete temp;
        size_--;
    }

    bool remove(const T& key) {
        if (head_ == nullptr) {
            return false;
        }

        if (head_->data_ == key) {
            popFront();
            return true;
        }

        ListNode* current = head_;

        while (current->next_ != nullptr) {
            if (current->next_->data_ == key) {
                ListNode* temp = current->next_;
                current->next_ = temp->next_;

                delete temp;
                size_--;
                return true;
            }

            current = current->next_;
        }

        return false;
    }

    Iterator erase(Iterator position) {
        if (position.node_ == nullptr) {
            return end();
        }

        if (position.node_ == head_) {
            popFront();
            return begin();
        }

        ListNode* current = head_;

        while (current->next_ != position.node_) {
            current = current->next_;
        }

        ListNode* temp = current->next_;
        current->next_ = temp->next_;

        Iterator next(current->next_);

        delete temp;
        size_--;

        return next;
    }

    Iterator erase(Iterator first, Iterator last) {
        while (first != last) {
            first = erase(first);
        }

        return last;
    }

    T& getMin() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }

        T* result = &head_->data_;
        ListNode* current = head_;

        while (current != nullptr) {
            if (current->data_ < *result) {
                result = &current->data_;
            }
            current = current->next_;
        }

        return *result;
    }

    T& getMax() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }

        T* result = &head_->data_;
        ListNode* current = head_;

        while (current != nullptr) {
            if (*result < current->data_) {
                result = &current->data_;
            }
            current = current->next_;
        }

        return *result;
    }

    void clear() noexcept {
        while (head_ != nullptr) {
            ListNode* temp = head_;
            head_ = head_->next_;
            delete temp;
        }

        size_ = 0;
    }

    void sort() {
        for (std::size_t i = 0; i < size_; i++) {
            ListNode* current = head_;

            while (current != nullptr && current->next_ != nullptr) {
                if (current->data_ > current->next_->data_) {
                    T temp = current->data_;
                    current->data_ = current->next_->data_;
                    current->next_->data_ = temp;
                }

                current = current->next_;
            }
        }
    }

    T& operator[](std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Wrong index");
        }

        ListNode* current = head_;

        for (std::size_t i = 0; i < index; i++) {
            current = current->next_;
        }

        return current->data_;
    }

    const T& operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Wrong index");
        }

        ListNode* current = head_;

        for (std::size_t i = 0; i < index; i++) {
            current = current->next_;
        }

        return current->data_;
    }

    bool operator==(const LinkedList& other) const {
        if (size_ != other.size_) {
            return false;
        }

        ListNode* a = head_;
        ListNode* b = other.head_;

        while (a != nullptr) {
            if (a->data_ != b->data_) {
                return false;
            }

            a = a->next_;
            b = b->next_;
        }

        return true;
    }

    bool operator!=(const LinkedList& other) const {
        return !(*this == other);
    }

    LinkedList operator+(const LinkedList& other) const {
        LinkedList result(*this);

        ListNode* current = other.head_;

        while (current != nullptr) {
            result.pushBack(current->data_);
            current = current->next_;
        }

        return result;
    }

    LinkedList& operator+=(const LinkedList& other) {
        if (this == &other) {
            LinkedList temp(other);
            ListNode* current = temp.head_;

            while (current != nullptr) {
                pushBack(current->data_);
                current = current->next_;
            }
        }
        else {
            ListNode* current = other.head_;

            while (current != nullptr) {
                pushBack(current->data_);
                current = current->next_;
            }
        }

        return *this;
    }

    friend std::ostream& operator<<(
        std::ostream& out, const LinkedList& list) {
        ListNode* current = list.head_;

        out << "[";

        while (current != nullptr) {
            out << current->data_;

            if (current->next_ != nullptr) {
                out << ", ";
            }

            current = current->next_;
        }

        out << "]";
        return out;
    }

    friend std::istream& operator>>(
        std::istream& in, LinkedList& list) {
        std::size_t count;

        if (!(in >> count)) {
            return in;
        }

        LinkedList temp;

        for (std::size_t i = 0; i < count; i++) {
            T value;

            if (!(in >> value)) {
                return in;
            }

            temp.pushBack(value);
        }

        list.swap(temp);
        return in;
    }

    void swap(LinkedList& other) noexcept {
        ListNode* tempHead = head_;
        head_ = other.head_;
        other.head_ = tempHead;

        std::size_t tempSize = size_;
        size_ = other.size_;
        other.size_ = tempSize;
    }
};

#endif