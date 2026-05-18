// Blake Turman
#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP

#include <utility>

template <typename Key, typename Value>
class tree_node {

    public:
        // constuctor
        tree_node(const Key& key, const Value& value) :
         l_ptr(nullptr), r_ptr(nullptr), key(key), data(value), height(0) {
         }

        // destructor
        ~tree_node() { 
        }

        // copy constructor
        tree_node(const tree_node& other) :
         l_ptr(nullptr), r_ptr(nullptr), key(other.key), data(other.data), height(0) {
         }

        // copy assignment
        tree_node& operator=(const tree_node& rhs) {
            if (this != &rhs) {
                key = rhs.key;
                data = rhs.data;
            }

            return *this;
        }

        // move constructor
        tree_node(tree_node&& other) noexcept :
         l_ptr(other.l_ptr), r_ptr(other.r_ptr), key(std::move(other.key)), 
         data(std::move(other.data)), height(other.height) {
            other.l_ptr = other.r_ptr = nullptr;
            other.height = 0;
        }

        // move assignment
        tree_node& operator=(tree_node&& rhs) noexcept {
            if (this != &rhs) {
                l_ptr = rhs.l_ptr;
                r_ptr = rhs.r_ptr;
                key = std::move(rhs.key);
                data = std::move(rhs.data);
                height = rhs.height;

                rhs.l_ptr = rhs.r_ptr = nullptr;
                rhs.height = 0;
            }

            return *this;
        }

        // getters
        tree_node*& get_left() { 
            return l_ptr; 
        }

        tree_node*& get_right() { 
            return r_ptr; 
        }

        const tree_node* get_left() const { 
            return l_ptr; 
        }

        const tree_node* get_right() const { 
            return r_ptr; 
        }

        const Key& get_key() const { 
            return key; 
        }

        const Value& get_value() const { 
            return data; 
        }

        int get_height() const { 
            return height; 
        }

        // setters
        void set_left(tree_node* left) { 
            l_ptr = left; 
        }

        void set_right(tree_node* right) { 
            r_ptr = right; 
        }

        void set_height(int height) { 
            this->height = height; 
        }

    private:
    
    tree_node<Key, Value>* l_ptr; // left node pointer
    tree_node<Key, Value>* r_ptr; // right node pointer
    Key key; 
    Value data;
    int height; // height of this node in tree
};

#endif