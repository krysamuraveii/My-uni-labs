#ifndef TABLE_HPP
#define TABLE_HPP

#include <iostream>
#include <functional>
#include <cstddef>

template <typename K, typename V>
class Table {
private:
	struct Node {
		K key;
		V value;
		Node* next;
		
		Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
		~Node() {}
	};
	
	Node** bucket_array;
	size_t bucket_count;
	size_t element_count;
	
	size_t hash(const K& key) const {
		if (bucket_count == 0) {
			std::cerr << "ERROR: hash called with bucket_count = 0!" << std::endl;
			return 0;
		}
		return std::hash<K>{}(key) % bucket_count;
	}
	
	void rehash(size_t new_bucket_count) {
		Node** old_array = bucket_array;
		size_t old_count = bucket_count;
		
		bucket_count = new_bucket_count ? new_bucket_count : 1;
		bucket_array = new Node*[bucket_count]();
		for (size_t i = 0; i < bucket_count; ++i) {
			bucket_array[i] = nullptr;
		}
		element_count = 0;
		
		for (size_t i = 0; i < old_count; ++i) {
			Node* chain_head = old_array[i];
			while (chain_head != nullptr) {
				Node* next_node = chain_head->next;
				
				size_t new_index = hash(chain_head->key);
				chain_head->next = bucket_array[new_index];
				bucket_array[new_index] = chain_head;
				++element_count;
				
				chain_head = next_node;
			}
		}
		
		delete[] old_array;
	}

public:
	class Iterator {
	private:
		Table<K,V>* table_ptr;
		size_t bucket_index;
		Node* node_ptr;
		
		void advance() {
			if (node_ptr != nullptr) {
				node_ptr = node_ptr->next;
			}
			while (node_ptr == nullptr && bucket_index + 1 < table_ptr->bucket_count) {
				++bucket_index;
				node_ptr = table_ptr->bucket_array[bucket_index];
			}
		}
		
	public:
		Iterator(Table<K,V>* tbl = nullptr, size_t bucket = 0, Node* node = nullptr) 
			: table_ptr(tbl), bucket_index(bucket), node_ptr(node) {
			if (node_ptr == nullptr && table_ptr != nullptr && bucket_index < table_ptr->bucket_count) {
				advance();
			}
		}
		
		Iterator& operator++() {
			if (table_ptr != nullptr) {
				advance();
			}
			return *this;
		}
		
		Iterator operator++(int) {
			Iterator tmp = *this;
			++(*this);
			return tmp;
		}
		
		V& operator*() {
			return node_ptr->value;
		}
		
		V* operator->() {
			return &(node_ptr->value);
		}
		
		bool operator==(const Iterator& other) const {
			return node_ptr == other.node_ptr && table_ptr == other.table_ptr;
		}
		
		bool operator!=(const Iterator& other) const {
			return !(*this == other);
		}
		
		const K& key() const {
			return node_ptr->key;
		}
	};

public:
	Table(size_t initial_capacity = 16)
		: bucket_array(nullptr),
		  bucket_count(initial_capacity ? initial_capacity : 16),
		  element_count(0) 
	{
		bucket_array = new Node*[bucket_count]();
		for (size_t i = 0; i < bucket_count; ++i) {
			bucket_array[i] = nullptr;
		}
	}
	
	~Table() {
		clear();
		delete[] bucket_array;
	}
	
	Table(const Table&) = delete;
	Table& operator=(const Table&) = delete;
	
	bool insert(const K& key, const V& value) {
		if (bucket_count == 0) {
			rehash(16);
		}
		
		double load_factor = bucket_count ? static_cast<double>(element_count) / bucket_count : 1.0;
		if (load_factor >= 0.75) {
			rehash(bucket_count * 2);
		}
		
		size_t index = hash(key);
		Node* current = bucket_array[index];
		
		while (current != nullptr) {
			if (current->key == key) {
				return false;
			}
			current = current->next;
		}
		
		Node* new_node = new Node(key, value);
		new_node->next = bucket_array[index];
		bucket_array[index] = new_node;
		++element_count;
		
		return true;
	}
	
	V find(const K& key) {
		if (bucket_count == 0) {
			return V();
		}
		
		size_t index = hash(key);
		if (index >= bucket_count) {
			return V();
		}
		
		Node* current = bucket_array[index];
		int steps = 0;
		
		while (current != nullptr) {
			if (current->key == key) {
				return current->value;
			}
			current = current->next;
			++steps;
			
			if (steps > 1000) {
				break;
			}
		}
		
		return V();
	}
	
	const V find(const K& key) const {
		if (bucket_count == 0) {
			return V();
		}
		
		size_t index = hash(key);
		if (index >= bucket_count) {
			return V();
		}
		
		Node* current = bucket_array[index];
		while (current != nullptr) {
			if (current->key == key) {
				return current->value;
			}
			current = current->next;
		}
		
		return V();
	}
	
	bool remove(const K& key) {
		if (bucket_count == 0) {
			return false;
		}
		
		size_t index = hash(key);
		if (index >= bucket_count) {
			return false;
		}
		
		Node* current = bucket_array[index];
		Node* previous = nullptr;
		
		while (current != nullptr) {
			if (current->key == key) {
				if (previous == nullptr) {
					bucket_array[index] = current->next;
				} else {
					previous->next = current->next;
				}
				
				delete current;
				--element_count;
				return true;
			}
			previous = current;
			current = current->next;
		}
		
		return false;
	}
	
	void clear() {
		for (size_t i = 0; i < bucket_count; ++i) {
			Node* current = bucket_array[i];
			while (current != nullptr) {
				Node* next_node = current->next;
				delete current;
				current = next_node;
			}
			bucket_array[i] = nullptr;
		}
		element_count = 0;
	}
	
	size_t size() const {
		return element_count;
	}
	
	size_t get_capacity() const {
		return bucket_count;
	}
	
	bool empty() const {
		return element_count == 0;
	}
	
	Iterator begin() {
		for (size_t i = 0; i < bucket_count; ++i) {
			if (bucket_array[i] != nullptr) {
				return Iterator(this, i, bucket_array[i]);
			}
		}
		return end();
	}
	
	Iterator end() {
		return Iterator(this, bucket_count, nullptr);
	}
	
	Iterator begin() const {
		for (size_t i = 0; i < bucket_count; ++i) {
			if (bucket_array[i] != nullptr) {
				return Iterator(const_cast<Table<K,V>*>(this), i, bucket_array[i]);
			}
		}
		return end();
	}
	
	Iterator end() const {
		return Iterator(const_cast<Table<K,V>*>(this), bucket_count, nullptr);
	}
};

#endif
