#include "utility.hpp"

extern size_t n_outputs, n_gates, n_wires, n_inputs;

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #elif _WIN64
        system("cls");
    #elif __APPLE__ || __MACH__
        system("clear");
    #elif __linux__
        system("clear");
    #endif
}

bool SET_appearance(const int probability) {

    std::random_device rd;
    std::uniform_int_distribution<int> range(1, 100);

    int r = range(rd);
    if (r <= probability) {
        return true;
    }
    return false;
}

std::vector<gate*> find_SET_excluded_gates(gate** gates, wire** outputs, wire** wires) {

    short unsigned i;
    std::vector<gate*> excluded_gates;

    for (i = 0; i < n_outputs; i++) {
        std::vector<gate*> curr_out = outputs[i]->get_to();
        if (curr_out.size() >= 1) {
            excluded_gates.push_back(outputs[i]->get_from());
        }
    }

    return excluded_gates;
}

void initialize_pointers(wire** ptr, unsigned int size) {
    for (unsigned i = 0; i < size; i++) {
        ptr[i] = NULL;
    }
}

std::vector<std::string> extract_substr_from_parentheses(const std::string& str) {
    std::vector<std::string> substrings;
    std::stack<int> parenthesesStack;

    for (long unsigned int i = 0; i < str.length(); i++) {
        if (str[i] == '(') {
            parenthesesStack.push(i);
        }
        else if (str[i] == ')') {
            if (!parenthesesStack.empty()) {
                int start = parenthesesStack.top() + 1;
                int end = i - start;
                substrings.push_back(str.substr(start, end));
                parenthesesStack.pop();
            }
        }
    }

    substrings.pop_back();
    return substrings;
}


void clean(wire** inputs,
    wire** outputs,
    wire** wires,
    gate** gates,
    unsigned short** a,
    unsigned short** b) {

    short unsigned i;
    for (i = 0; i < n_inputs; i++) {
        delete inputs[i];
    }
    delete[] inputs;

    for (i = 0; i < n_outputs; i++) {
        delete outputs[i];
    }
    delete[] outputs;

    for (i = 0; i < n_wires; i++) {
        delete wires[i];
    }
    delete[] wires;

    for (i = 0; i < n_gates; i++) {
        delete gates[i];
    }
    delete[] gates;

    for (i = 0; i < pow(2, n_inputs); i++) {
        delete[] a[i];
        delete[] b[i];
    }
    delete[] a;
    delete[] b;
}

