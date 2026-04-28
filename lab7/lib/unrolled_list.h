#pragma once
#include <memory>
#include <cstddef>
#include <utility>
#include <iterator>
#include <new>
#include <type_traits>
#include <algorithm>
#include <initializer_list>


template <typename T, size_t NodeMaxSize = 10, typename Allocator = std::allocator<T>>
class unrolled_list {
private:
    struct Node {
        Node* prev = nullptr;
        Node* next = nullptr;

        std::aligned_storage_t<sizeof(T), alignof(T)> data[NodeMaxSize];
        size_t count = 0;
        Node() = default;

        T* ptr(size_t i) {
            return reinterpret_cast<T*>(&data[i]);
        }

        const T* ptr(size_t i) const {
            return reinterpret_cast<const T*>(&data[i]);
        }
    };


    using NodeAllocator = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;
    NodeAllocator node_alloc;
    Allocator alloc;
    Node* head = nullptr;
    Node* tail = nullptr;
    size_t total_size = 0;

    void clear_nodes() noexcept {
        Node* cur = head;
        while (cur) {
            for (size_t i = 0; i < cur->count; ++i) {
                cur->ptr(i)->~T();
            }

            Node* next = cur->next;
            std::allocator_traits<NodeAllocator>::destroy(node_alloc, cur);
            std::allocator_traits<NodeAllocator>::deallocate(node_alloc, cur, 1);
            cur = next;
        }
        head = nullptr;
        tail = nullptr;
        total_size = 0;
    }

public:
    using value_type = T;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using allocator_type = Allocator;

    using iterator_category = std::bidirectional_iterator_tag;


    class iterator {
    public:
        using value_type = T;
        using reference = T&;
        using pointer = T*;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::bidirectional_iterator_tag;

        iterator() : node(nullptr), index(0) {
        }

        iterator(Node* n, size_type idx) : node(n), index(idx) {
        }

        reference operator*() const {
            return *node->ptr(index);
        }

        pointer operator->() const {
            return node->ptr(index);
        }

        iterator& operator++() {
            if (node) {
                if (index + 1 < node->count) {
                    ++index;
                }
                else {
                    if (node->next) {
                        node = node->next;
                        index = 0;
                    }
                    else {
                        index++;
                    }
                }
            }
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        iterator& operator--() {
            if (node && node->next == nullptr && index == node->count) {
                index = node->count - 1;
            }
            else if (node) {
                if (index > 0) {
                    --index;
                }
                else {
                    node = node->prev;
                    if (node) {
                        index = node->count - 1;
                    }
                }
            }
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return node == other.node && index == other.index;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

    private:
        Node* node;
        size_type index;
        friend class unrolled_list;
    };


    class const_iterator {
    public:
        using value_type = T;
        using reference = const T&;
        using pointer = const T*;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::bidirectional_iterator_tag;

        const_iterator() : node(nullptr), index(0) {
        }


        const_iterator(const Node* n, size_type idx) : node(n), index(idx) {
        }


        explicit const_iterator(const iterator& it) : node(it.node), index(it.index) {
        }

        reference operator*() const {
            return *node->ptr(index);
        }

        pointer operator->() const {
            return node->ptr(index);
        }

        const_iterator& operator++() {
            if (node) {
                if (index + 1 < node->count) {
                    ++index;
                }
                else {
                    if (node->next) {
                        node = node->next;
                        index = 0;
                    }
                    else {
                        index++;
                    }
                }
            }
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        const_iterator& operator--() {
            if (node && node->next == nullptr && index == node->count) {
                index = node->count - 1;
            }
            else if (node) {
                if (index > 0) {
                    --index;
                }
                else {
                    node = node->prev;
                    if (node)
                        index = node->count - 1;
                }
            }
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const const_iterator& other) const {
            return node == other.node && index == other.index;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }

    private:
        const Node* node;
        size_type index;
        friend class unrolled_list;
    };


    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    reverse_iterator rbegin() {
        return reverse_iterator(end());
    }

    reverse_iterator rend() {
        return reverse_iterator(begin());
    }

    const_reverse_iterator rbegin() const {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator rend() const {
        return const_reverse_iterator(begin());
    }

    const_reverse_iterator crbegin() const {
        return const_reverse_iterator(cend());
    }

    const_reverse_iterator crend() const {
        return const_reverse_iterator(cbegin());
    }


    unrolled_list()
        : node_alloc(NodeAllocator()), alloc(Allocator()), head(nullptr), tail(nullptr), total_size(0) {
    }

    explicit unrolled_list(const Allocator& a)
        : node_alloc(NodeAllocator(a)), alloc(a), head(nullptr), tail(nullptr), total_size(0) {
    }

    template <typename InputIt>
    unrolled_list(InputIt first, InputIt last, const Allocator& a)
        : node_alloc(NodeAllocator(a)), alloc(a), head(nullptr), tail(nullptr), total_size(0) {
        try {
            while (first != last) {
                push_back(*first);
                ++first;
            }
        }
        catch (...) {
            clear_nodes();
            throw;
        }
    }


    unrolled_list(size_type n, const T& value, const Allocator& a = Allocator())
        : node_alloc(NodeAllocator(a)), alloc(a), head(nullptr), tail(nullptr), total_size(0) {
        for (size_type i = 0; i < n; ++i) {
            push_back(value);
        }
    }


    unrolled_list(std::initializer_list<T> init, const Allocator& a = Allocator())
        : unrolled_list(init.begin(), init.end(), a) {
    }


    unrolled_list(unrolled_list&& other, const Allocator& a)
        : node_alloc(NodeAllocator(a)), alloc(a), head(other.head), tail(other.tail), total_size(other.total_size) {
        other.head = other.tail = nullptr;
        other.total_size = 0;
    }

    ~unrolled_list() {
        clear_nodes();
    }

    unrolled_list(const unrolled_list& other)
        : node_alloc(other.alloc), alloc(other.alloc), head(nullptr), tail(nullptr), total_size(0) {
        for (const auto& elem : other) {
            push_back(elem);
        }
    }

    unrolled_list& operator=(const unrolled_list& other) {
        if (this != &other) {
            clear_nodes();
            node_alloc = other.alloc;
            alloc = other.alloc;
            for (const auto& elem : other) {
                push_back(elem);
            }
        }
        return *this;
    }

    unrolled_list(unrolled_list&&) = default;
    unrolled_list& operator=(unrolled_list&&) = default;

    unrolled_list& operator=(std::initializer_list<T> il) {
        clear();
        for (const auto& elem : il) {
            push_back(elem);
        }
        return *this;
    }


    iterator begin() {
        return iterator(head, 0);
    }

    iterator end() {
        if (!tail) return iterator(nullptr, 0);
        return iterator(tail, tail->count);
    }

    const_iterator begin() const {
        return const_iterator(head, 0);
    }

    const_iterator end() const {
        if (!tail) return const_iterator(nullptr, 0);
        return const_iterator(tail, tail->count);
    }

    const_iterator cbegin() const {
        return begin();
    }

    const_iterator cend() const {
        return end();
    }


    reference front() {
        return *head->ptr(0);
    }

    const_reference front() const {
        return *head->ptr(0);
    }

    reference back() {
        return *tail->ptr(tail->count - 1);
    }

    const_reference back() const {
        return *tail->ptr(tail->count - 1);
    }

    size_type size() const {
        return total_size;
    }

    size_type max_size() const {
        return size_type(-1);
    }

    bool empty() const {
        return total_size == 0;
    }

    allocator_type get_allocator() const {
        return alloc;
    }

    void clear() noexcept {
        clear_nodes();
    }


    void push_back(const T& value) {
        Node* current_head = head;
        Node* current_tail = tail;

        if (!tail || tail->count == NodeMaxSize) {
            Node* new_node;
            new_node = std::allocator_traits<NodeAllocator>::allocate(node_alloc, 1);

            try {
                std::allocator_traits<NodeAllocator>::construct(node_alloc, new_node);
            }
            catch (...) {
                std::allocator_traits<NodeAllocator>::destroy(node_alloc, new_node);
                std::allocator_traits<NodeAllocator>::deallocate(node_alloc, new_node, 1);
                throw;
            }

            new_node->count = 0;
            if (tail) {
                tail->next = new_node;
                new_node->prev = tail;
            }
            else {
                head = new_node;
            }
            tail = new_node;
        }

        try {
            new(tail->ptr(tail->count)) T(value);
        }
        catch (...) {
            head = current_head;
            tail = current_tail;
            throw;
        }

        tail->count++;
        total_size++;
    }


    void push_front(const T& value) {
        if (!head) {
            Node* new_node = std::allocator_traits<NodeAllocator>::allocate(node_alloc, 1);
            try {
                std::allocator_traits<NodeAllocator>::construct(node_alloc, new_node);
            } catch (...) {
                std::allocator_traits<NodeAllocator>::destroy(node_alloc, new_node);
                std::allocator_traits<NodeAllocator>::deallocate(node_alloc, new_node, 1);
            }

            Node* current_head = head;
            new_node->count = 0;
            head = new_node;
            tail = new_node;
            try {
                new(head->ptr(0)) T(value);
            } catch (...) {
                head = current_head;
                tail = current_head;
                throw;
            }
            head->count = 1;
        }
        else if (head->count < NodeMaxSize) {
            for (size_type i = head->count; i > 0; --i) {
                new(head->ptr(i)) T(std::move(*head->ptr(i - 1)));
                head->ptr(i - 1)->~T();
            }
            try {
                new(head->ptr(0)) T(value);
            } catch (...) {
                for (size_type i = 1; i < head->count; ++i) {
                    new(head->ptr(i - 1)) T(std::move(*head->ptr(i)));
                    head->ptr(i)->~T();
                }
                throw;
            }
            head->count++;
        }
        else {
            Node* new_node = std::allocator_traits<NodeAllocator>::allocate(node_alloc, 1);
            try {
                std::allocator_traits<NodeAllocator>::construct(node_alloc, new_node);
                new(new_node->ptr(0)) T(value);
            } catch (...) {
                std::allocator_traits<NodeAllocator>::destroy(node_alloc, new_node);
                std::allocator_traits<NodeAllocator>::deallocate(node_alloc, new_node, 1);
                throw;
            }
            new_node->count = 0;
            new_node->count = 1;
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        total_size++;
    }

    void pop_back() noexcept {
        if (!tail) return;

        tail->ptr(tail->count - 1)->~T();
        tail->count--;
        total_size--;
        if (tail->count == 0) {
            Node* node_to_delete = tail;
            if (tail->prev) {
                tail = tail->prev;
                tail->next = nullptr;
            }
            else {
                head = nullptr;
                tail = nullptr;
            }

            std::allocator_traits<NodeAllocator>::destroy(node_alloc, node_to_delete);
            std::allocator_traits<NodeAllocator>::deallocate(node_alloc, node_to_delete, 1);
        }
    }


    void pop_front() noexcept {
        if (!head) return;

        head->ptr(0)->~T();
        for (size_type i = 1; i < head->count; ++i) {
            head->ptr(i - 1)->~T();
            new(head->ptr(i - 1)) T(std::move(*head->ptr(i)));
        }
        head->count--;
        total_size--;
        if (head->count == 0) {
            Node* node_to_delete = head;
            if (head->next) {
                head = head->next;
                head->prev = nullptr;
            }
            else {
                head = nullptr;
                tail = nullptr;
            }
            std::allocator_traits<NodeAllocator>::destroy(node_alloc, node_to_delete);
            std::allocator_traits<NodeAllocator>::deallocate(node_alloc, node_to_delete, 1);
        }
    }


    iterator insert(const_iterator pos, const T& value) {
        iterator ipos(const_cast<typename unrolled_list::Node*>(pos.node), pos.index);
        return insert(ipos, value);
    }


    iterator insert(iterator pos, const T& value) {
        if (pos.node == nullptr) {
            push_back(value);
            return iterator(tail, tail->count - 1);
        }
        Node* cur = pos.node;
        size_type posIndex = pos.index;
        if (cur->count < NodeMaxSize) {
            for (size_type i = cur->count; i > posIndex; --i) {
                new(cur->ptr(i)) T(std::move(*cur->ptr(i - 1)));
                cur->ptr(i - 1)->~T();
            }
            try {
                new(cur->ptr(posIndex)) T(value);
            } catch (...) {
                for (size_type i = posIndex; i < cur->count; ++i) {
                    new(cur->ptr(i)) T(std::move(*cur->ptr(i + 1)));
                    cur->ptr(i + 1)->~T();
                }
                throw;
            }
            ++cur->count;
            total_size++;
            return iterator(cur, posIndex);
        }
        else {
            Node* newNode = std::allocator_traits<NodeAllocator>::allocate(node_alloc, 1);
            try {
                std::allocator_traits<NodeAllocator>::construct(node_alloc, newNode);
            } catch (...) {
                std::allocator_traits<NodeAllocator>::destroy(node_alloc, newNode);
                std::allocator_traits<NodeAllocator>::deallocate(node_alloc, newNode, 1);
            }

            size_type leftCount = (cur->count + 1) / 2;
            size_type rightCount = cur->count - leftCount;
            newNode->count = rightCount;
            for (size_type i = 0; i < rightCount; ++i) {
                new(newNode->ptr(i)) T(std::move(*cur->ptr(leftCount + i)));
                cur->ptr(leftCount + i)->~T();
            }
            cur->count = leftCount;
            newNode->next = cur->next;
            if (cur->next) {
                cur->next->prev = newNode;
            }
            cur->next = newNode;
            newNode->prev = cur;
            if (tail == cur) {
                tail = newNode;
            }
            if (posIndex <= cur->count) {
                for (size_type i = cur->count; i > posIndex; --i) {
                    new(cur->ptr(i)) T(std::move(*cur->ptr(i - 1)));
                    cur->ptr(i - 1)->~T();
                }
                new(cur->ptr(posIndex)) T(value);
                ++cur->count;
                total_size++;
                return iterator(cur, posIndex);
            }
            else {
                size_type newPosIndex = posIndex - cur->count;
                for (size_type i = newNode->count; i > newPosIndex; --i) {
                    new(newNode->ptr(i)) T(std::move(*newNode->ptr(i - 1)));
                    newNode->ptr(i - 1)->~T();
                }
                try {
                    new(newNode->ptr(newPosIndex)) T(value);
                } catch (...) {
                    for (size_type i = newPosIndex; i < newNode->count; ++i) {
                        new(newNode->ptr(i)) T(std::move(*newNode->ptr(i + 1)));
                        newNode->ptr(i + 1)->~T();
                    }
                    throw;
                }
                newNode->count++;
                total_size++;
                return iterator(newNode, newPosIndex);
            }
        }
    }


    iterator insert(const_iterator pos, size_type n, const T& value) {
        iterator it = (pos.node) ? iterator(const_cast<Node*>(pos.node), pos.index) : end();
        iterator last;
        for (size_type i = 0; i < n; ++i) {
            it = insert(it, value);
            last = it;
            ++it;
        }
        return last;
    }


    iterator erase(const_iterator pos) noexcept {
        return erase(iterator(const_cast<Node*>(pos.node), pos.index));
    }


    iterator erase(iterator pos) noexcept {
        if (!pos.node) return pos;

        Node* cur = pos.node;
        size_type posIndex = pos.index;
        cur->ptr(posIndex)->~T();
        for (size_type i = posIndex + 1; i < cur->count; ++i) {
            cur->ptr(i - 1)->~T();
            new(cur->ptr(i - 1)) T(std::move(*cur->ptr(i)));
        }
        cur->count--;
        total_size--;
        iterator ret(cur, posIndex);
        if (cur->count == 0) {
            Node* node_to_delete = cur;
            if (cur->prev) {
                cur->prev->next = cur->next;
                ret = iterator(cur->prev, cur->prev->count);
            }
            else {
                head = cur->next;
                ret = iterator(head, 0);
            }
            if (cur->next) {
                cur->next->prev = cur->prev;
            }
            else {
                tail = cur->prev;
            }
            std::allocator_traits<NodeAllocator>::destroy(node_alloc, node_to_delete);
            std::allocator_traits<NodeAllocator>::deallocate(node_alloc, node_to_delete, 1);
        }
        return ret;
    }


    iterator erase(const_iterator first, const_iterator last) noexcept {
        while (first != last)
            first = erase(first);
        return iterator(first.node, first.index);
    }
};


template <typename T, size_t N, typename Alloc>
bool operator==(const unrolled_list<T, N, Alloc>& lhs, const unrolled_list<T, N, Alloc>& rhs) {
    return lhs == rhs;
}

template <typename T, size_t N, typename Alloc>
bool operator!=(const unrolled_list<T, N, Alloc>& lhs, const unrolled_list<T, N, Alloc>& rhs) {
    return !(lhs == rhs);
}
