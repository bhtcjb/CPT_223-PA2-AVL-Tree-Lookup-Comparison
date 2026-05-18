// Blake Turman
#ifndef AVL_MAP_HPP
#define AVL_MAP_HPP

#include "tree_node.hpp"

#include <iterator>
#include <stack>

template <typename Key, typename Value>
class avl_map {

    public:
        // constructor
        avl_map() : h_ptr(nullptr) {
        }

        // destructor
        ~avl_map() { 
            destroy_tree(); 
        }

        // copy constructor
        avl_map(const avl_map& other) : h_ptr(nullptr) { 
            copy_tree(other.h_ptr); 
        }

        // copy assignment
        avl_map& operator=(const avl_map& rhs) { 
            if (this != &rhs) {
                destroy_tree();
                copy_tree(rhs.h_ptr); 
            }
            return *this;
        }

        // move constructor
        avl_map(avl_map&& other) noexcept : h_ptr(other.h_ptr) { 
            other.h_ptr = nullptr; 
        }

        // move assignment
        avl_map& operator=(avl_map&& rhs) noexcept { 
            if (this != &rhs) {
                destroy_tree();
                h_ptr = rhs.h_ptr;
                rhs.h_ptr = nullptr;
            }
            return *this;
        }

        // map iterator, utilizes stack to track next position
        class iterator {
            public:
                // default constructor
                iterator() : next_nodes() {
                }

                // constructor including find logic
                iterator(const avl_map& map, const Key& target) {
                    tree_node<Key, Value>* curr = map.h_ptr;
                    bool found = false;

                    while (!found && curr != nullptr) {
                        if (curr->get_key() == target) {
                            next_nodes.push(curr);
                            found = true;
                        }
                        else if (target < curr->get_key()) {
                            next_nodes.push(curr);
                            curr = curr->get_left();
                        } 
                        else {
                            curr = curr->get_right();
                        }
                    }

                }

                // destructor
                ~iterator() {
                }

                // copy constructor
                iterator(const iterator& other) : next_nodes(other.next_nodes) {
                }

                // copy assignment
                iterator& operator=(const iterator& rhs) {
                    if (this != &rhs) {
                        next_nodes = rhs.next_nodes;
                    }
                    
                    return *this;
                } 

                // move constructor
                iterator(iterator&& other) noexcept : next_nodes(std::move(other.next_nodes)) {
                }

                // move assignement
                iterator& operator=(iterator&& rhs) noexcept {
                    if (this != &rhs) {
                        next_nodes = std::move(rhs.next_nodes);
                    }

                    return *this;
                }

                // prefix increment
                iterator& operator++() {
                    to_next();

                    return *this;
                }

                // postfix increment
                iterator operator++(int) {
                    iterator original = *this;

                    to_next();

                    return original;
                }

                // dereference
                const Key& operator*() const {
                    return get_key();
                }

                // increments object by one
                void to_next() {
                    tree_node<Key, Value>* curr = next_nodes.top();
                    next_nodes.pop();

                    if (curr->get_right() != nullptr) {
                        push_left_nodes(curr->get_right());
                    }

                }

                // getters
                // precond: iterator not past end
                const Key& get_key() const {
                    return next_nodes.top()->get_key();
                }

                // precond: iterator not past end
                const Value& get_value() const {
                    return next_nodes.top()->get_value();
                }

                // returns true if iterator reaches end of tree
                bool at_end() {
                    return next_nodes.empty();
                }

            private:
                std::stack<tree_node<Key, Value>*> next_nodes;

                // adds all left nodes to stack
                void push_left_nodes(tree_node<Key, Value>* node_ptr) {
                    tree_node<Key, Value>* curr = node_ptr;

                    for (; curr != nullptr; curr = curr->get_left()) {
                        next_nodes.push(curr);
                    }
                }
        };

        // returns true if tree is empty
        bool is_empty() { 
            return h_ptr == nullptr; 
        }

        // returns height of tree from root
        int get_height() {
            int height = -1;
            if (!is_empty()) {
                height = h_ptr->get_height();
            }
            return height;
        }

        // returns balance factor from root
        int get_balance() {
            int balance_factor = 0;
            if (!is_empty()) {
                balance_factor = calculate_balance(h_ptr);
            }
            return balance_factor;
        }

        // inserts new key and value into AVL tree
        // returns true if successfully inserted
        bool insert(const Key& key, const Value& value);

        // removes node with specified key from AVL tree
        // returns true if node is found and successfully removed
        bool erase(const Key& key);

        // returns iterator at position of found key
        // or empty at-end iterator if not found
        iterator find(const Key& key) {

            iterator found(*this, key);

            if (!found.at_end() && *found != key) {
                found = iterator();
            }

            return found;
        }


    private:

        tree_node<Key, Value>* h_ptr;

        // deep deletion, destroys entire tree
        void destroy_tree() { 
            destroy_tree_helper(h_ptr); 
            h_ptr = nullptr;
        }

        // recursive helper for destroy_tree()
        void destroy_tree_helper(tree_node<Key, Value>* node);

        // deep copy, copies entire tree
        void copy_tree(const tree_node<Key, Value>* head) {
            h_ptr = copy_tree_helper(head);
        }

        // recursive helper for copy_tree()
        tree_node<Key,Value>* copy_tree_helper(const tree_node<Key, Value>* node);

        // recursive helper for insert()
        bool insert_helper(tree_node<Key, Value>*& node, const Key& key, const Value& value);

        // recursive helper for erase()
        bool erase_helper(tree_node<Key, Value>*& node, const Key& key);

        // calculates height at specific node
        // precond: node is not null
        int calculate_height(const tree_node<Key, Value>* node);

        // calculates balance factor at specific node
        // precond: node is not null
        int calculate_balance(const tree_node<Key, Value>* node);

        // performs proper operations to maintain AVL balance
        void fix_imbalance(tree_node<Key, Value>*& node);

        // right rotate for LL case
        void rotate_right(tree_node<Key, Value>*& node);

        // left rotate for RR case
        void rotate_left(tree_node<Key, Value>*& node);

        // efficient double rotate operation for LR case
        void double_rotate_left_right(tree_node<Key, Value>*& node);

        // efficient double rotate operation for RL case
        void double_rotate_right_left(tree_node<Key, Value>*& node);

        
};



#include "avl_map.tpp"

#endif