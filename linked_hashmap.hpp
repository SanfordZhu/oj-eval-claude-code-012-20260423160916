/**
 * implement a container like std::linked_hashmap
 */
#ifndef SJTU_LINKEDHASHMAP_HPP
#define SJTU_LINKEDHASHMAP_HPP

// only for std::equal_to<T> and std::hash<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {
    /**
     * In linked_hashmap, iteration ordering is differ from map,
     * which is the order in which keys were inserted into the map.
     * You should maintain a doubly-linked list running through all
     * of its entries to keep the correct iteration order.
     *
     * Note that insertion order is not affected if a key is re-inserted
     * into the map.
     */

template<
	class Key,
	class T,
	class Hash = std::hash<Key>,
	class Equal = std::equal_to<Key>
> class linked_hashmap {
public:
	typedef pair<const Key, T> value_type;

private:
	static const size_t DEFAULT_CAPACITY = 10007;
	static const double LOAD_FACTOR;

	struct Node {
		value_type *data;
		Node *prev, *next;
		Node *bucket_next;

		Node() : data(nullptr), prev(nullptr), next(nullptr), bucket_next(nullptr) {}
		Node(const value_type &v) : data(new value_type(v)), prev(nullptr), next(nullptr), bucket_next(nullptr) {}
		~Node() { delete data; }
	};

	Node **buckets;
	size_t capacity;
	size_t num_elements;
	Node *head, *tail;
	Hash hash_func;
	Equal equal_func;

	void init() {
		capacity = DEFAULT_CAPACITY;
		num_elements = 0;
		buckets = new Node*[capacity];
		for (size_t i = 0; i < capacity; ++i) {
			buckets[i] = nullptr;
		}
		head = new Node();
		tail = new Node();
		head->next = tail;
		tail->prev = head;
	}

	void destroy() {
		clear();
		delete[] buckets;
		delete head;
		delete tail;
	}

	void expand() {
		size_t new_capacity = capacity * 2;
		Node **new_buckets = new Node*[new_capacity];
		for (size_t i = 0; i < new_capacity; ++i) {
			new_buckets[i] = nullptr;
		}

		for (Node *p = head->next; p != tail; p = p->next) {
			size_t idx = hash_func(p->data->first) % new_capacity;
			p->bucket_next = new_buckets[idx];
			new_buckets[idx] = p;
		}

		delete[] buckets;
		buckets = new_buckets;
		capacity = new_capacity;
	}

public:
	class const_iterator;
	class iterator {
	private:
		Node *node;
		linked_hashmap *container;

	public:
		using difference_type = std::ptrdiff_t;
		using value_type = typename linked_hashmap::value_type;
		using pointer = value_type*;
		using reference = value_type&;
		using iterator_category = std::output_iterator_tag;

		iterator() : node(nullptr), container(nullptr) {}

		iterator(Node *n, linked_hashmap *c) : node(n), container(c) {}

		iterator(const iterator &other) : node(other.node), container(other.container) {}

		iterator operator++(int) {
			if (node == nullptr || node->next == nullptr) {
				throw invalid_iterator();
			}
			iterator tmp = *this;
			node = node->next;
			return tmp;
		}

		iterator & operator++() {
			if (node == nullptr || node->next == nullptr) {
				throw invalid_iterator();
			}
			node = node->next;
			return *this;
		}

		iterator operator--(int) {
			if (node == nullptr || node->prev == nullptr || node->prev->prev == nullptr) {
				throw invalid_iterator();
			}
			iterator tmp = *this;
			node = node->prev;
			return tmp;
		}

		iterator & operator--() {
			if (node == nullptr || node->prev == nullptr || node->prev->prev == nullptr) {
				throw invalid_iterator();
			}
			node = node->prev;
			return *this;
		}

		value_type & operator*() const {
			if (node == nullptr || node->data == nullptr) {
				throw invalid_iterator();
			}
			return *(node->data);
		}

		bool operator==(const iterator &rhs) const {
			return node == rhs.node;
		}

		bool operator==(const const_iterator &rhs) const {
			return node == rhs.node;
		}

		bool operator!=(const iterator &rhs) const {
			return node != rhs.node;
		}

		bool operator!=(const const_iterator &rhs) const {
			return node != rhs.node;
		}

		value_type* operator->() const noexcept {
			return node->data;
		}

		friend class linked_hashmap;
		friend class const_iterator;
	};

	class const_iterator {
	private:
		const Node *node;
		const linked_hashmap *container;

	public:
		using difference_type = std::ptrdiff_t;
		using value_type = typename linked_hashmap::value_type;
		using pointer = const value_type*;
		using reference = const value_type&;
		using iterator_category = std::output_iterator_tag;

		const_iterator() : node(nullptr), container(nullptr) {}

		const_iterator(const Node *n, const linked_hashmap *c) : node(n), container(c) {}

		const_iterator(const const_iterator &other) : node(other.node), container(other.container) {}

		const_iterator(const iterator &other) : node(other.node), container(other.container) {}

		const_iterator operator++(int) {
			if (node == nullptr || node->next == nullptr) {
				throw invalid_iterator();
			}
			const_iterator tmp = *this;
			node = node->next;
			return tmp;
		}

		const_iterator & operator++() {
			if (node == nullptr || node->next == nullptr) {
				throw invalid_iterator();
			}
			node = node->next;
			return *this;
		}

		const_iterator operator--(int) {
			if (node == nullptr || node->prev == nullptr || node->prev->prev == nullptr) {
				throw invalid_iterator();
			}
			const_iterator tmp = *this;
			node = node->prev;
			return tmp;
		}

		const_iterator & operator--() {
			if (node == nullptr || node->prev == nullptr || node->prev->prev == nullptr) {
				throw invalid_iterator();
			}
			node = node->prev;
			return *this;
		}

		const value_type & operator*() const {
			if (node == nullptr || node->data == nullptr) {
				throw invalid_iterator();
			}
			return *(node->data);
		}

		bool operator==(const iterator &rhs) const {
			return node == rhs.node;
		}

		bool operator==(const const_iterator &rhs) const {
			return node == rhs.node;
		}

		bool operator!=(const iterator &rhs) const {
			return node != rhs.node;
		}

		bool operator!=(const const_iterator &rhs) const {
			return node != rhs.node;
		}

		const value_type* operator->() const noexcept {
			return node->data;
		}

		friend class linked_hashmap;
	};

	linked_hashmap() {
		init();
	}

	linked_hashmap(const linked_hashmap &other) {
		init();
		for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
			insert(*it);
		}
	}

	linked_hashmap & operator=(const linked_hashmap &other) {
		if (this != &other) {
			clear();
			for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
				insert(*it);
			}
		}
		return *this;
	}

	~linked_hashmap() {
		destroy();
	}

	T & at(const Key &key) {
		size_t idx = hash_func(key) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, key)) {
				return p->data->second;
			}
		}
		throw index_out_of_bound();
	}

	const T & at(const Key &key) const {
		size_t idx = hash_func(key) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, key)) {
				return p->data->second;
			}
		}
		throw index_out_of_bound();
	}

	T & operator[](const Key &key) {
		size_t idx = hash_func(key) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, key)) {
				return p->data->second;
			}
		}
		value_type new_val(key, T());
		pair<iterator, bool> result = insert(new_val);
		return result.first->second;
	}

	const T & operator[](const Key &key) const {
		return at(key);
	}

	iterator begin() {
		return iterator(head->next, this);
	}

	const_iterator cbegin() const {
		return const_iterator(head->next, this);
	}

	iterator end() {
		return iterator(tail, this);
	}

	const_iterator cend() const {
		return const_iterator(tail, this);
	}

	bool empty() const {
		return num_elements == 0;
	}

	size_t size() const {
		return num_elements;
	}

	void clear() {
		for (Node *p = head->next; p != tail; ) {
			Node *tmp = p;
			p = p->next;
			delete tmp;
		}
		head->next = tail;
		tail->prev = head;
		for (size_t i = 0; i < capacity; ++i) {
			buckets[i] = nullptr;
		}
		num_elements = 0;
	}

	pair<iterator, bool> insert(const value_type &value) {
		size_t idx = hash_func(value.first) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, value.first)) {
				return pair<iterator, bool>(iterator(p, this), false);
			}
		}

		if (num_elements >= capacity * LOAD_FACTOR) {
			expand();
			idx = hash_func(value.first) % capacity;
		}

		Node *new_node = new Node(value);
		new_node->bucket_next = buckets[idx];
		buckets[idx] = new_node;

		new_node->prev = tail->prev;
		new_node->next = tail;
		tail->prev->next = new_node;
		tail->prev = new_node;

		num_elements++;
		return pair<iterator, bool>(iterator(new_node, this), true);
	}

	void erase(iterator pos) {
		if (pos.node == nullptr || pos.node == tail || pos.node->data == nullptr) {
			throw invalid_iterator();
		}
		if (pos.container != this) {
			throw invalid_iterator();
		}

		Node *p = pos.node;

		size_t idx = hash_func(p->data->first) % capacity;
		Node **prev_ptr = &buckets[idx];
		while (*prev_ptr != nullptr && *prev_ptr != p) {
			prev_ptr = &((*prev_ptr)->bucket_next);
		}
		if (*prev_ptr == p) {
			*prev_ptr = p->bucket_next;
		}

		p->prev->next = p->next;
		p->next->prev = p->prev;

		delete p;
		num_elements--;
	}

	size_t count(const Key &key) const {
		size_t idx = hash_func(key) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, key)) {
				return 1;
			}
		}
		return 0;
	}

	iterator find(const Key &key) {
		size_t idx = hash_func(key) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, key)) {
				return iterator(p, this);
			}
		}
		return end();
	}

	const_iterator find(const Key &key) const {
		size_t idx = hash_func(key) % capacity;
		for (Node *p = buckets[idx]; p != nullptr; p = p->bucket_next) {
			if (equal_func(p->data->first, key)) {
				return const_iterator(p, this);
			}
		}
		return cend();
	}
};

template<class Key, class T, class Hash, class Equal>
const double linked_hashmap<Key, T, Hash, Equal>::LOAD_FACTOR = 0.75;

}

#endif
