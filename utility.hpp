#ifndef UTILITY_HPP
#define UTILITY_HPP

#include "GateTypes.hpp"

//Clear terminal
void clear_screen();

bool SET_appearance(const int probability);

std::vector<gate*> find_SET_excluded_gates(gate** gates, wire** outputs, wire** wires);

void initialize_pointers(wire** ptr, unsigned int size);

std::vector<std::string> extract_substr_from_parentheses(const std::string& str);

void clean(wire** inputs, wire** outputs, wire** wires, gate** gates, unsigned short** a, unsigned short** b);

template<typename T>
bool contains(const std::vector<T> vec, const T elem) {
    return std::find(vec.begin(), vec.end(), elem) != vec.end();
}

template<typename T>
bool contains(const T* arr, size_t size, const T& element) {
    for (size_t i = 0; i < size; ++i) {
        if (arr[i] == element) {
            return true;
        }
    }
    return false;
}
#endif
