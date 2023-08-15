#ifndef UTILITY_HPP
#define UTILITY_HPP

#include "GateTypes.hpp"

//Clear terminal
void clear_screen();

//Returns true probability% of times
//Returns false (100 - probability)% of times
bool SET_appearance(const int probability);

//Gates that lead to a PO and another gate are SER excluded
std::vector<gate*> find_SET_excluded_gates(gate** gates, wire** outputs, wire** wires);

//Sets everything to NULL
void initialize_pointers(wire** ptr, unsigned int size);

/*
 * Extract substrings in parentheses from a larger string
 * excluding the outer parentheses.
 * 
 * Example: If str == "DFF_X1 DFF_0 ( .D(G10), .CK(CK), .QN(n10) );"
 *          then this will return a vector of the strings "G10", "CK", "n10"
 * 
 * Used in main while reading a file
 */
std::vector<std::string> extract_substr_from_parentheses(const std::string& str);

//Deallocate heap memory
void clean(wire** inputs, wire** outputs, wire** wires, gate** gates, unsigned short** a, unsigned short** b);


//Overloaded function contains()
/*
 * Template function that returns true if vec contains elem
 * Declared as a template since it's used for both wire and gate vectors
 */
template<typename T>
bool contains(const std::vector<T> vec, const T elem) {
    return std::find(vec.begin(), vec.end(), elem) != vec.end();
}
/*
 * Template function that returns true if matrix arr contains
 * element. Similar logic with the above function
 */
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
