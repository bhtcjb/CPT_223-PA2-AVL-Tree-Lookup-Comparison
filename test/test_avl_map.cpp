// Blake Turman
#include "avl_map.hpp"
#include <cassert>
#include <iostream>

void test_basic() {
    std::cerr << "Test 1: Basic Operations: ";

    avl_map<int, char> map;

    assert(map.is_empty() == true);
    assert(map.get_height() == -1);
    assert(map.get_balance() == 0);

    assert(map.insert(50, 'a') == true);
    assert(map.get_height() == 0);
    assert(map.get_balance() == 0);
    assert(map.is_empty() == false);

    assert(map.insert(10, 'b') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 1);

    assert(map.insert(90, 'c') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 0);

    assert(map.insert(50, 'd') == false);
    assert(map.insert(90, 'e') == false);

    std::cerr << "PASSED" << std::endl;
}

void test_insert_LL() {
    std::cerr << "Test 2: insert() LL case: ";

    avl_map<int, char> map;

    assert(map.insert(30, 'a') == true);
    assert(map.get_height() == 0);
    assert(map.get_balance() == 0);

    assert(map.insert(20, 'b') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 1);

    assert(map.insert(40, 'c') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 0);

    assert(map.insert(25, 'd') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 1);

    assert(map.insert(10, 'e') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 1);

    // LL case
    assert(map.insert(5, 'f') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    std::cerr << "PASSED" << std::endl;
}

void test_insert_RR() {
    std::cerr << "Test 3: insert() RR case: ";

    avl_map<int, char> map;

    assert(map.insert(30, 'a') == true);
    assert(map.get_height() == 0);
    assert(map.get_balance() == 0);

    assert(map.insert(40, 'b') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == -1);

    assert(map.insert(20, 'c') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 0);

    assert(map.insert(50, 'd') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == -1);

    assert(map.insert(35, 'e') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == -1);

    // RR case
    assert(map.insert(55, 'f') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    std::cerr << "PASSED" << std::endl;
}

void test_insert_LR() {
    std::cerr << "Test 4: insert() LR case: ";

    avl_map<int, char> map;

    assert(map.insert(30, 'a') == true);
    assert(map.get_height() == 0);
    assert(map.get_balance() == 0);

    assert(map.insert(20, 'b') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 1);

    assert(map.insert(40, 'c') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 0);

    assert(map.insert(25, 'd') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 1);

    assert(map.insert(10, 'e') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 1);

    // LR case
    assert(map.insert(28, 'f') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    std::cerr << "PASSED" << std::endl;
}

void test_insert_RL() {
    std::cerr << "Test 5: insert() RL case: ";

    avl_map<int, char> map;

    assert(map.insert(30, 'a') == true);
    assert(map.get_height() == 0);
    assert(map.get_balance() == 0);

    assert(map.insert(40, 'b') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == -1);

    assert(map.insert(20, 'c') == true);
    assert(map.get_height() == 1);
    assert(map.get_balance() == 0);

    assert(map.insert(50, 'd') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == -1);

    assert(map.insert(35, 'e') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == -1);

    // RR case
    assert(map.insert(45, 'f') == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    std::cerr << "PASSED" << std::endl;
}

void test_erase() {
    std::cerr << "Test 6: erase(): ";

    avl_map<int, char> map;

    assert(map.insert(30, 'a') == true);
    assert(map.insert(40, 'b') == true);
    assert(map.insert(20, 'c') == true);
    assert(map.insert(50, 'd') == true);
    assert(map.insert(35, 'e') == true);

    // test not found
    assert(map.erase(100) == false);
    assert(map.get_height() == 2);
    assert(map.get_balance() == -1);

    // erase head node
    assert(map.erase(30) == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 1);

    assert(map.insert(45, 'f') == true);
    assert(map.insert(55, 'g') == true);

    // erase middle node
    assert(map.erase(50) == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    assert(map.insert(15, 'h') == true);

    // erase leaf node
    assert(map.erase(35) == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    // chained inserts and erasures
    assert(map.insert(35, 'i') == true);
    assert(map.insert(65, 'j') == true);
    assert(map.insert(5, 'k') == true);
    assert(map.insert(25, 'l') == true);
    assert(map.insert(60, 'l') == true);

    assert(map.erase(20) == true);
    assert(map.get_height() == 3);
    assert(map.get_balance() == 0);

    assert(map.erase(40) == true);
    assert(map.get_height() == 3);
    assert(map.get_balance() == -1);

    assert(map.erase(55) == true);
    assert(map.get_height() == 2);
    assert(map.get_balance() == 0);

    // erase til empty
    assert(map.erase(35) == true);
    assert(map.erase(60) == true);
    assert(map.erase(25) == true);
    assert(map.erase(15) == true);
    assert(map.erase(45) == true);
    assert(map.erase(5) == true);
    assert(map.get_height() == 0);
    assert(map.erase(65) == true);
    assert(map.is_empty() == true);
    assert(map.get_height() == -1);
    assert(map.get_balance() == 0);

    // erase on empty
    assert(map.erase(30) == false);

    std::cerr << "PASSED" << std::endl;
}

void test_find() {
    std::cerr << "Test 7: find(): ";

    avl_map<int, char> map;

    assert(map.insert(30, 'a') == true);
    assert(map.insert(40, 'b') == true);
    assert(map.insert(20, 'c') == true);
    assert(map.insert(50, 'd') == true);
    assert(map.insert(35, 'e') == true);

    // test basic find
    assert(*map.find(30) == 30);
    assert(*map.find(40) == 40);
    assert(*map.find(20) == 20);
    assert(*map.find(50) == 50);
    assert(*map.find(35) == 35);

    // test not found
    avl_map<int, char>::iterator iterator = map.find(0);
    assert(iterator.at_end() == true);
    iterator = map.find(100);
    assert(iterator.at_end() == true);

    // test iterations
    iterator = map.find(20);
    assert(iterator.get_value() == 'c');
    assert(iterator.get_key() == 20);
    ++iterator;
    assert(iterator.get_value() == 'a');
    assert(iterator.get_key() == 30);
    iterator++;
    assert(iterator.get_value() == 'e');
    assert(iterator.get_key() == 35);
    ++iterator;
    assert(iterator.get_value() == 'b');
    assert(iterator.get_key() == 40);
    iterator++;
    assert(iterator.get_value() == 'd');
    assert(iterator.get_key() == 50);
    ++iterator;
    assert(iterator.at_end() == true);


    std::cerr << "PASSED" << std::endl;
}

int main() {

    // g++-11 -std=c++17 -I./include ./test/test_avl_map.cpp -o test_avl_map && ./test_avl_map
    test_basic();
    test_insert_LL();
    test_insert_RR();
    test_insert_LR();
    test_insert_RL();
    test_erase();
    test_find();


    return 0;
}