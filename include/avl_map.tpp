// Blake Turman
#ifndef AVL_MAP_TPP
#define AVL_MAP_TPP

#ifndef AVL_MAP_HPP
#error "avl_map.tpp should only be included in avl_map.hpp"
#endif


template <typename Key, typename Value>
inline bool avl_map<Key, Value>::insert(const Key& key, const Value& value) {
    bool success = false;

    if (is_empty()) {
        h_ptr = new tree_node<Key, Value>(key, value);
        success = true;
    }
    else {
        success = insert_helper(h_ptr, key, value);
    }

    return success;
}

template <typename Key, typename Value>
inline bool avl_map<Key, Value>::erase(const Key& key) {

    bool success =  erase_helper(h_ptr, key);

    return success;
}

template <typename Key, typename Value>
inline void avl_map<Key, Value>::destroy_tree_helper(tree_node<Key, Value>* node) {

    if (node != nullptr) {

        //// post-order traversal
        // delete subtrees
        destroy_tree_helper(node->get_left());
        destroy_tree_helper(node->get_right());

        // delete node
        delete node;
    }
}

template <typename Key, typename Value>
inline tree_node<Key,Value>* avl_map<Key, Value>::copy_tree_helper(const tree_node<Key, Value>* node) {

    tree_node<Key, Value>* new_node = nullptr;

    if (node != nullptr) {

        //// pre-order traversal
        // copy node
        new_node = new tree_node<Key, Value>(node->get_key(), node->get_value());
        new_node->set_height(node->get_height());

        // copy subtrees 
        new_node->set_left(copy_tree_helper(node->get_left()));
        new_node->set_right(copy_tree_helper(node->get_right()));
    }

    return new_node;
}

template <typename Key, typename Value>
inline bool avl_map<Key, Value>::insert_helper(tree_node<Key, Value>*& node, const Key& key, const Value& value) {

    bool success = false;

    if (node == nullptr) {
        node = new tree_node<Key, Value>(key, value);
        success = true;
    }
    else {

        if (key < node->get_key()) {
            success = insert_helper(node->get_left(), key, value);
        }
        else if (key > node->get_key()) {
            success = insert_helper(node->get_right(), key, value);

        }
        // else ignore duplicate

    }

    if (success) { // if success run rebalance operations
        node->set_height(calculate_height(node));

        fix_imbalance(node);
    }

    return success;
}

template <typename Key, typename Value>
bool avl_map<Key, Value>::erase_helper(tree_node<Key, Value>*& node, const Key& key) {
    
    bool success = false;

    if (node != nullptr) {
    
        if (key < node->get_key()) {
            success = erase_helper(node->get_left(), key);
        }
        else if (key > node->get_key()) {
            success = erase_helper(node->get_right(), key);
        }
        else { // found
            if (node->get_left() == nullptr || node->get_right() == nullptr) { // has one child
                tree_node<Key, Value>* temp = node;

                // determine which child exists
                if (node->get_left() != nullptr) {
                    node = node->get_left();
                }
                else {
                    node = node->get_right();
                }

                temp->set_left(nullptr);
                temp->set_right(nullptr);

                success = true;
                delete temp;

            }
            else { // has two children
                tree_node<Key, Value>* temp = node->get_left();

                // find node to erase
                for (; temp->get_right() != nullptr; temp = temp->get_right());

                *node = *temp; // copy values directly
                success = erase_helper(node->get_left(), node->get_key()); // descend to erase end node

            }

        }

        if (success  && node != nullptr) {
            node->set_height(calculate_height(node));
            fix_imbalance(node);
        }
    }

    return success;
}

template <typename Key, typename Value>
inline int avl_map<Key, Value>::calculate_height(const tree_node<Key, Value>* node) {

    int left_height = -1,
        right_height = -1;

    // if left or right exist get their heights
    if (node->get_left() != nullptr) {
        left_height = node->get_left()->get_height();
    }
    if (node->get_right() != nullptr) {
        right_height = node->get_right()->get_height();
    }

    // height of this node is 1 + the largest of the children heights
    return 1 + ((left_height >= right_height) ? left_height : right_height);

}

template <typename Key, typename Value>
inline int avl_map<Key, Value>::calculate_balance(const tree_node<Key, Value>* node) {
    int left_height = -1,
        right_height = -1;

    // if left or right exist get their heights
    if (node->get_left() != nullptr) {
        left_height = node->get_left()->get_height();
    }
    if (node->get_right() != nullptr) {
        right_height = node->get_right()->get_height();
    }

    // balance factor calculated as LH - RH
    return left_height - right_height;
}

template <typename Key, typename Value>
inline void avl_map<Key, Value>::fix_imbalance(tree_node<Key, Value>*& node) {
    int balance_factor = calculate_balance(node);

    if (balance_factor > 1 && calculate_balance(node->get_left()) >= 0) { // LL case
        rotate_right(node);
    }
    else if (balance_factor < -1 && calculate_balance(node->get_right()) <= 0) { // RR case
        rotate_left(node);
    }
    else if (balance_factor > 1 && calculate_balance(node->get_left()) < 0) { // LR case
        double_rotate_left_right(node);
    }
    else if (balance_factor < -1 && calculate_balance(node->get_right()) > 0) { // RL case
        double_rotate_right_left(node);
    }

}

template <typename Key, typename Value>
inline void avl_map<Key, Value>::rotate_right(tree_node<Key, Value>*& node) {
    tree_node<Key, Value>* child = node->get_left(),
        *grandchild = child->get_right();

    child->set_right(node);
    node->set_left(grandchild);

    node->set_height(calculate_height(node));
    child->set_height(calculate_height(child));

    node = child;
}

template <typename Key, typename Value>
inline void avl_map<Key, Value>::rotate_left(tree_node<Key, Value>*& node) {
    tree_node<Key, Value>* child = node->get_right(),
        *grandchild = child->get_left();

    child->set_left(node);
    node->set_right(grandchild);

    node->set_height(calculate_height(node));
    child->set_height(calculate_height(child));

    node = child;
}

template <typename Key, typename Value>
inline void avl_map<Key, Value>::double_rotate_left_right(tree_node<Key, Value>*& node) {
    tree_node<Key, Value>* child = node->get_left(),
        *grandchild = child->get_right();

    child->set_right(grandchild->get_left());
    node->set_left(grandchild->get_right());
    grandchild->set_left(child);
    grandchild->set_right(node);

    child->set_height(calculate_height(child));
    node->set_height(calculate_height(node));
    grandchild->set_height(calculate_height(grandchild));

    node = grandchild;
}

template <typename Key, typename Value>
inline void avl_map<Key, Value>::double_rotate_right_left(tree_node<Key, Value>*& node) {
    tree_node<Key, Value>* child = node->get_right(),
        *grandchild = child->get_left();

    child->set_left(grandchild->get_right());
    node->set_right(grandchild->get_left());
    grandchild->set_right(child);
    grandchild->set_left(node);

    child->set_height(calculate_height(child));
    node->set_height(calculate_height(node));
    grandchild->set_height(calculate_height(grandchild));

    node = grandchild;
}


#endif