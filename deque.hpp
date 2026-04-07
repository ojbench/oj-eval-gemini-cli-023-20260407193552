#ifndef SJTU_DEQUE_HPP
#define SJTU_DEQUE_HPP

#include "exceptions.hpp"
#include <cstddef>

namespace sjtu {

template <class T> class deque {
private:
    static const int M = 500;
    struct Node {
        T* elements[M + 1];
        int first;
        int size;
        Node* next;
        Node* prev;
        
        Node() : first(0), size(0), next(nullptr), prev(nullptr) {
            for (int i = 0; i <= M; ++i) elements[i] = nullptr;
        }
        ~Node() {
            for (int i = 0; i < size; ++i) {
                delete elements[(first + i) % (M + 1)];
            }
        }
        
        void push_back(T* val) {
            elements[(first + size) % (M + 1)] = val;
            size++;
        }
        
        void push_front(T* val) {
            first = (first - 1 + M + 1) % (M + 1);
            elements[first] = val;
            size++;
        }
        
        T* pop_back() {
            size--;
            T* val = elements[(first + size) % (M + 1)];
            elements[(first + size) % (M + 1)] = nullptr;
            return val;
        }
        
        T* pop_front() {
            T* val = elements[first];
            elements[first] = nullptr;
            first = (first + 1) % (M + 1);
            size--;
            return val;
        }
        
        T* get(int index) const {
            return elements[(first + index) % (M + 1)];
        }
        
        void set(int index, T* val) {
            elements[(first + index) % (M + 1)] = val;
        }
        
        void insert(int index, T* val) {
            for (int i = size; i > index; --i) {
                set(i, get(i - 1));
            }
            set(index, val);
            size++;
        }
        
        T* erase(int index) {
            T* val = get(index);
            for (int i = index; i < size - 1; ++i) {
                set(i, get(i + 1));
            }
            set(size - 1, nullptr);
            size--;
            return val;
        }
        
        Node* split() {
            Node* new_node = new Node();
            int half = size / 2;
            for (int i = half; i < size; ++i) {
                new_node->push_back(get(i));
                set(i, nullptr);
            }
            size = half;
            return new_node;
        }
        
        void merge(Node* next_node) {
            for (int i = 0; i < next_node->size; ++i) {
                push_back(next_node->get(i));
            }
            next_node->size = 0;
        }
    };

    Node* head;
    Node* tail;
    size_t size_;

public:
    class const_iterator;
    class iterator {
    public:
        deque* dq;
        Node* node;
        int index;

        iterator() : dq(nullptr), node(nullptr), index(0) {}
        iterator(deque* dq, Node* node, int index) : dq(dq), node(node), index(index) {}

        int get_rank() const {
            if (!node) return dq->size_;
            int rank = index;
            Node* curr = dq->head;
            while (curr && curr != node) {
                rank += curr->size;
                curr = curr->next;
            }
            return rank;
        }

        iterator operator+(const int &n) const {
            if (n == 0) return *this;
            if (n < 0) return operator-(-n);
            iterator res = *this;
            res.index += n;
            while (res.node && res.index >= res.node->size) {
                res.index -= res.node->size;
                res.node = res.node->next;
            }
            if (!res.node) res.index = 0;
            return res;
        }

        iterator operator-(const int &n) const {
            if (n == 0) return *this;
            if (n < 0) return operator+(-n);
            iterator res = *this;
            if (res.node == nullptr) {
                res.node = res.dq->tail;
                res.index = res.node ? res.node->size : 0;
            }
            res.index -= n;
            while (res.node && res.index < 0) {
                res.node = res.node->prev;
                if (res.node) res.index += res.node->size;
            }
            return res;
        }

        int operator-(const iterator &rhs) const {
            if (dq != rhs.dq) throw invalid_iterator();
            return get_rank() - rhs.get_rank();
        }

        iterator &operator+=(const int &n) {
            *this = *this + n;
            return *this;
        }

        iterator &operator-=(const int &n) {
            *this = *this - n;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            *this = *this + 1;
            return tmp;
        }

        iterator &operator++() {
            *this = *this + 1;
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            *this = *this - 1;
            return tmp;
        }

        iterator &operator--() {
            *this = *this - 1;
            return *this;
        }

        T &operator*() const {
            if (!node || index >= node->size) throw invalid_iterator();
            return *(node->get(index));
        }

        T *operator->() const noexcept {
            return node->get(index);
        }

        bool operator==(const iterator &rhs) const {
            return dq == rhs.dq && node == rhs.node && index == rhs.index;
        }

        bool operator==(const const_iterator &rhs) const {
            return dq == rhs.dq && node == rhs.node && index == rhs.index;
        }

        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }

        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    class const_iterator {
    public:
        const deque* dq;
        Node* node;
        int index;

        const_iterator() : dq(nullptr), node(nullptr), index(0) {}
        const_iterator(const deque* dq, Node* node, int index) : dq(dq), node(node), index(index) {}
        const_iterator(const iterator& other) : dq(other.dq), node(other.node), index(other.index) {}

        int get_rank() const {
            if (!node) return dq->size_;
            int rank = index;
            Node* curr = dq->head;
            while (curr && curr != node) {
                rank += curr->size;
                curr = curr->next;
            }
            return rank;
        }

        const_iterator operator+(const int &n) const {
            if (n == 0) return *this;
            if (n < 0) return operator-(-n);
            const_iterator res = *this;
            res.index += n;
            while (res.node && res.index >= res.node->size) {
                res.index -= res.node->size;
                res.node = res.node->next;
            }
            if (!res.node) res.index = 0;
            return res;
        }

        const_iterator operator-(const int &n) const {
            if (n == 0) return *this;
            if (n < 0) return operator+(-n);
            const_iterator res = *this;
            if (res.node == nullptr) {
                res.node = res.dq->tail;
                res.index = res.node ? res.node->size : 0;
            }
            res.index -= n;
            while (res.node && res.index < 0) {
                res.node = res.node->prev;
                if (res.node) res.index += res.node->size;
            }
            return res;
        }

        int operator-(const const_iterator &rhs) const {
            if (dq != rhs.dq) throw invalid_iterator();
            return get_rank() - rhs.get_rank();
        }

        const_iterator &operator+=(const int &n) {
            *this = *this + n;
            return *this;
        }

        const_iterator &operator-=(const int &n) {
            *this = *this - n;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            *this = *this + 1;
            return tmp;
        }

        const_iterator &operator++() {
            *this = *this + 1;
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            *this = *this - 1;
            return tmp;
        }

        const_iterator &operator--() {
            *this = *this - 1;
            return *this;
        }

        const T &operator*() const {
            if (!node || index >= node->size) throw invalid_iterator();
            return *(node->get(index));
        }

        const T *operator->() const noexcept {
            return node->get(index);
        }

        bool operator==(const iterator &rhs) const {
            return dq == rhs.dq && node == rhs.node && index == rhs.index;
        }

        bool operator==(const const_iterator &rhs) const {
            return dq == rhs.dq && node == rhs.node && index == rhs.index;
        }

        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }

        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    deque() : head(nullptr), tail(nullptr), size_(0) {}

    deque(const deque &other) : head(nullptr), tail(nullptr), size_(0) {
        Node* curr = other.head;
        while (curr) {
            for (int i = 0; i < curr->size; ++i) {
                push_back(*(curr->get(i)));
            }
            curr = curr->next;
        }
    }

    ~deque() {
        clear();
    }

    deque &operator=(const deque &other) {
        if (this == &other) return *this;
        clear();
        Node* curr = other.head;
        while (curr) {
            for (int i = 0; i < curr->size; ++i) {
                push_back(*(curr->get(i)));
            }
            curr = curr->next;
        }
        return *this;
    }

    T &at(const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return (*this)[pos];
    }

    const T &at(const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return (*this)[pos];
    }

    T &operator[](const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        Node* curr = head;
        size_t p = pos;
        while (curr && p >= curr->size) {
            p -= curr->size;
            curr = curr->next;
        }
        return *(curr->get(p));
    }

    const T &operator[](const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        Node* curr = head;
        size_t p = pos;
        while (curr && p >= curr->size) {
            p -= curr->size;
            curr = curr->next;
        }
        return *(curr->get(p));
    }

    const T &front() const {
        if (empty()) throw container_is_empty();
        return *(head->get(0));
    }

    const T &back() const {
        if (empty()) throw container_is_empty();
        return *(tail->get(tail->size - 1));
    }

    iterator begin() {
        return iterator(this, head, 0);
    }

    const_iterator cbegin() const {
        return const_iterator(this, head, 0);
    }

    iterator end() {
        return iterator(this, nullptr, 0);
    }

    const_iterator cend() const {
        return const_iterator(this, nullptr, 0);
    }

    bool empty() const {
        return size_ == 0;
    }

    size_t size() const {
        return size_;
    }

    void clear() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
        head = tail = nullptr;
        size_ = 0;
    }

    iterator insert(iterator pos, const T &value) {
        if (pos.dq != this) throw invalid_iterator();
        if (pos.node == nullptr) {
            push_back(value);
            return iterator(this, tail, tail->size - 1);
        }
        Node* cur = pos.node;
        cur->insert(pos.index, new T(value));
        size_++;
        
        iterator res = pos;
        
        if (cur->size > M) {
            Node* next_node = cur->split();
            next_node->prev = cur;
            next_node->next = cur->next;
            if (cur->next) cur->next->prev = next_node;
            else tail = next_node;
            cur->next = next_node;
            
            if (res.index >= cur->size) {
                res.node = next_node;
                res.index -= cur->size;
            }
        }
        return res;
    }

    iterator erase(iterator pos) {
        if (empty() || pos.node == nullptr || pos.dq != this) throw invalid_iterator();
        Node* cur = pos.node;
        T* val = cur->erase(pos.index);
        delete val;
        size_--;
        
        iterator res = pos;
        if (res.index == cur->size) {
            res.node = cur->next;
            res.index = 0;
        }
        
        if (cur->size < M / 2) {
            if (cur->next && cur->size + cur->next->size <= M) {
                Node* next_node = cur->next;
                if (res.node == next_node) {
                    res.node = cur;
                    res.index += cur->size;
                }
                cur->merge(next_node);
                cur->next = next_node->next;
                if (next_node->next) next_node->next->prev = cur;
                else tail = cur;
                delete next_node;
            } else if (cur->prev && cur->prev->size + cur->size <= M) {
                Node* prev_node = cur->prev;
                if (res.node == cur) {
                    res.node = prev_node;
                    res.index += prev_node->size;
                }
                prev_node->merge(cur);
                prev_node->next = cur->next;
                if (cur->next) cur->next->prev = prev_node;
                else tail = prev_node;
                delete cur;
            }
        }
        
        if (head && head->size == 0) {
            if (head == tail) {
                delete head;
                head = tail = nullptr;
                res.node = nullptr;
                res.index = 0;
            }
        }
        
        return res;
    }

    void push_back(const T &value) {
        if (!tail) {
            head = tail = new Node();
        } else if (tail->size == M) {
            Node* new_node = new Node();
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        tail->push_back(new T(value));
        size_++;
    }

    void pop_back() {
        if (empty()) throw container_is_empty();
        T* val = tail->pop_back();
        delete val;
        size_--;
        if (tail->size == 0) {
            Node* prev = tail->prev;
            delete tail;
            tail = prev;
            if (tail) tail->next = nullptr;
            else head = nullptr;
        }
    }

    void push_front(const T &value) {
        if (!head) {
            head = tail = new Node();
        } else if (head->size == M) {
            Node* new_node = new Node();
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        head->push_front(new T(value));
        size_++;
    }

    void pop_front() {
        if (empty()) throw container_is_empty();
        T* val = head->pop_front();
        delete val;
        size_--;
        if (head->size == 0) {
            Node* next = head->next;
            delete head;
            head = next;
            if (head) head->prev = nullptr;
            else tail = nullptr;
        }
    }
};

} // namespace sjtu

#endif