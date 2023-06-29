#include "GateTypes.hpp"

unsigned int n_inputs = 0, n_outputs = 0, n_wires = 0, n_gates = 0;

void initialize_pointers(wire** ptr, unsigned int size) {
    for (unsigned i = 0; i < size; i++) {
        ptr[i] = NULL;
    }
}

wire **get_chunk(std::string key, std::vector<std::string> tokens, std::ifstream& file) {

    std::string line;
    std::string token;
    size_t i;

    wire** wires;
    wires = new wire*[MAX_WIRES];
    initialize_pointers(wires, MAX_WIRES);

    while (true) {

        if (tokens.empty() || tokens[0] != key) {
            std::stringstream ss(line);
            while (ss >> token) {
                tokens.push_back(token);
            }
        }

        for (size_t i = 0; i < tokens.size(); i++) {
            tokens[i].erase(std::remove(tokens[i].begin(), tokens[i].end(), ','), tokens[i].end());
        }

        if (tokens[0] == key)
            i = 1;
        else
            i = 0;

        for (; i < tokens.size(); i++) {
            if (tokens[i] == "VDD" || tokens[i] == "GND") {
                continue;
            }
            wire* tmp = new wire(tokens[i], L);
            if (key == "input") {
                wires[n_inputs] = tmp;
                n_inputs++;
            }
            else if (key == "output") {
                wires[n_outputs] = tmp;
                n_outputs++;
            }
            else {
                wires[n_wires] = tmp;
                n_wires++;
            }
        }
        if (tokens.back()[tokens.back().size() - 1] == ';') {
            tokens[tokens.size() - 1].erase(remove(tokens[tokens.size() - 1].begin(), tokens[tokens.size() - 1].end(), ';'));

            if (key == "input") {
                wires[n_inputs - 1]->set_name(tokens[tokens.size() - 1]);
            }
            else if (key == "output") {
                wires[n_outputs - 1]->set_name(tokens[tokens.size() - 1]);
            }
            else {
                wires[n_wires - 1]->set_name(tokens[tokens.size() - 1]);
            }

            break;
        }
        else {
            std::getline(file, line);
            tokens.clear();
        }
    }

    return wires;
}

std::vector<std::string> extract_substr_from_parentheses(const std::string& str) {
    std::vector<std::string> substrings;
    std::stack<int> parenthesesStack;

    for (int i = 0; i < str.length(); i++) {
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

std::vector<wire*> wire_names_to_ptrs(std::vector<std::string> wire_names, wire** wires, wire** inputs, wire** outputs) {
    
    short unsigned i, j;
    std::vector<wire*> wire_ptrs;

    for (i = 0; i < wire_names.size(); i++) {
        for (j = 0; j < n_wires; j++) {
            if (wire_names[i] == wires[j]->get_name()) {
                wire_ptrs.push_back(wires[j]);
            }
        }

        for (j = 0; j < n_inputs; j++) {
            if (wire_names[i] == inputs[j]->get_name()) {
                wire_ptrs.push_back(inputs[j]);
            }
        }

        for (j = 0; j < n_outputs; j++) {
            if (wire_names[i] == outputs[j]->get_name()) {
                wire_ptrs.push_back(outputs[j]);
            }
        }
    }

    return wire_ptrs;
}

static void print_info(wire** wires, wire** inputs, wire** outputs, gate** gates) {
    std::cout << "\nWIRE INFO" << std::endl;
    for (short unsigned i = 0; i < n_wires; i++) {
        std::cout << "Wire " << wires[i]->get_name() << ": from " << wires[i]->get_from() << " to ";
        std::vector<gate*>to = wires[i]->get_to();
        for (short unsigned j = 0; j < to.size(); j++) {
            std::cout << to[j]->get_name() << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "\nINPUT INFO" << std::endl;
    for (short unsigned i = 0; i < n_inputs; i++) {
        std::cout << "Input " << inputs[i]->get_name() << ": from " << inputs[i]->get_from() << " to ";
        std::vector<gate*>to = inputs[i]->get_to();
        if (to.size() == 0) {
            std::cout << "-";
        }
        else {
            for (short unsigned j = 0; j < to.size(); j++) {
                std::cout << to[j]->get_name() << " ";
            }
        }
        std::cout << std::endl;
    }

    std::cout << "\nOUTPUT INFO" << std::endl;
    for (short unsigned i = 0; i < n_outputs; i++) {
        std::cout << "Output " << outputs[i]->get_name() << ": from " << outputs[i]->get_from() << " to ";
        std::vector<gate*>to = outputs[i]->get_to();
        for (short unsigned j = 0; j < to.size(); j++) {
            std::cout << to[j]->get_name() << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "\nGATE INFO" << std::endl;
    for (short unsigned i = 0; i < n_gates; i++) {
        std::cout << "Gate: " << gates[i]->get_name() << " Inputs: ";
        std::vector<wire*> inputs = gates[i]->get_inputs();
        if (inputs.size() == 0) {
            std::cout << "-";
        }
        else {
            for (short unsigned j = 0; j < inputs.size(); j++) {
                std::cout << inputs[j]->get_name() << " ";
            }
        }
        std::vector<wire*> out = gates[i]->get_output();
        std::cout << "| Output: ";

        if (gates[i]->get_type() == "DFF_X1") {
            if (out[0]) {
                std::cout << "Q : " << out[0]->get_name() << "|";
            }
            else {
                std::cout << "Q : - |";
            }
            if (out[1]) {
                std::cout << " QN: " << out[1]->get_name();
            }
            else {
                std::cout << " QN: - ";
            }
            
        }
        else {
            std::cout << out[0]->get_name();
        }

        std::cout << std::endl;
    }

}

void clean(wire **inputs, wire** outputs, wire** wires, gate** gates) {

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
}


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

void reset_state(wire** wires, wire** outputs) {
    for (short unsigned i = 0; i < n_wires; i++) {
        wires[i]->set_state(0);
    }
    for (short unsigned i = 0; i < n_outputs; i++) {
        outputs[i]->set_state(0);
    }
}

void simulate(wire** inputs, wire**wires,  wire** outputs) {
    
    int n_combinations = 1 << n_inputs;
    int i, j, k;
    int** input_combinations;

    input_combinations = new int* [n_combinations];
    for (i = 0; i < n_combinations; i++) {
        input_combinations[i] = new int[n_inputs];
    }

    for (int i = 0; i < n_combinations; ++i) {
        for (int j = 0; j < n_inputs; ++j) {
            input_combinations[i][j] = (i >> j) & 1;
        }
    }

    /*
    for (i = 0; i < n_combinations; i++) {

        if (i == 0) {
            for (j = 0; j < n_inputs; j++) {
                std::cout << inputs[j]->get_name() << " ";
            }
            for (j = 0; j < n_outputs; j++) {
                if (j == 0) {
                    putchar('|');
                }
                std::cout << outputs[j]->get_name() << " ";
            }
        }putchar('\n');


        short unsigned k = 0;
        for (j = n_inputs - 1; j >= 0; j--) {
            inputs[k]->set_state(input_combinations[i][j]);
            k++;
        }

        std::vector<wire*> curr_wire_level;
        std::vector<gate*> curr_gate_level;

        reset_state(wires, outputs);
        //Initialize wires as the inputs;
        for (j = 0; j < n_inputs; j++) {
            curr_wire_level.push_back(inputs[j]);
            std::cout << inputs[j]->get_state() << "  ";
        }

        std::vector<wire*>temp_outputs;
        bool second_chance = false;
        while (1) {
            for (j = 0; j < curr_wire_level.size(); j++) {
                //Get the gates that the current inputs point to
                if (!curr_wire_level[j]) {
                    continue;
                }
                std::vector<gate*> tmp = curr_wire_level[j]->get_to();

                //Collect all unique gates to the current level
                for (k = 0; k < tmp.size(); k++) {
                    if (contains(curr_gate_level, tmp[k]) == false) {
                        curr_gate_level.push_back(tmp[k]);
                    }
                }
            }

            for (j = 0; j < curr_gate_level.size(); j++) {
                curr_gate_level[j]->set_gate_output();
            }

            for (j = 0; j < curr_wire_level.size(); j++) {
                if (!curr_wire_level[j]) {
                    continue;
                }
                if (contains(outputs, n_outputs, curr_wire_level[j])) {
                    temp_outputs.push_back(curr_wire_level[j]);
                    if (j == 0) {
                        putchar('|');
                    }
                    std::cout << curr_wire_level[j]->get_state();
                    break;
                }
            }

            if (temp_outputs.size() == n_outputs) {
                temp_outputs.clear();
                break;
            }

            curr_wire_level.clear();
            for (j = 0; j < curr_gate_level.size(); j++) {
                std::vector<wire*> tmp = curr_gate_level[j]->get_output();

                for (k = 0; k < tmp.size(); k++) {
                    if (contains(curr_wire_level, tmp[k]) == false) {
                        curr_wire_level.push_back(tmp[k]);
                    }
                }
            }
            curr_gate_level.clear();
        }
    }*/
    
    
    inputs[0]->set_state(1);
    inputs[1]->set_state(1);
    inputs[2]->set_state(0);
    inputs[3]->set_state(1);
    inputs[4]->set_state(1);

    std::vector<wire*> curr_wire_level;
    std::vector<gate*> curr_gate_level;

    //Initialize wires as the inputs;
    for (i = 0; i < n_inputs; i++) {
        curr_wire_level.push_back(inputs[i]);
    }

    while (1) {
        for (i = 0; i < curr_wire_level.size(); i++) {

            //Get the gates that the current inputs point to
            if (!curr_wire_level[i]) {
                continue;
            }
            std::vector<gate*> tmp = curr_wire_level[i]->get_to();

            //Collect all unique gates to the current level
            for (j = 0; j < tmp.size(); j++) {
                if (contains(curr_gate_level, tmp[j]) == false) {
                    curr_gate_level.push_back(tmp[j]);
                }
            }
        }

        for (i = 0; i < curr_gate_level.size(); i++) {
            curr_gate_level[i]->set_gate_output();
        }

        for (i = 0; i < curr_wire_level.size(); i++) {
            if (!curr_wire_level[i]) {
                continue;
            }
            if (curr_wire_level[i]->get_name() == "G17") {
                std::cout << curr_wire_level[i]->get_state() << std::endl;
                break;
            }
        }

        curr_wire_level.clear();
        for (i = 0; i < curr_gate_level.size(); i++) {
            std::vector<wire*> tmp = curr_gate_level[i]->get_output();

            for (j = 0; j < tmp.size(); j++) {
                if (contains(curr_wire_level, tmp[j]) == false) {
                    curr_wire_level.push_back(tmp[j]);
                }
            }
        }
        curr_gate_level.clear();
        std::cout << ""; 

    }

    for (i = 0; i < n_combinations; i++) {
        delete[] input_combinations[i];
    }
    delete[] input_combinations;
}

int main(){
    std::ifstream file("./input_files/s27_mapped.txt");

    std::string line;
    std::vector<std::string> tokens;

    wire** wires = NULL;
    wire** inputs = NULL;
    wire** outputs = NULL;
    gate** gates = NULL;

    gates = new gate*[MAX_GATES];
    for (short unsigned i = 0; i < MAX_GATES; i++) {
        gates[i] = NULL;
    }

    if (file.is_open()) {
        while (std::getline(file, line)) {

            if (line[0] == '/' || line.empty()) {
                continue;
            }
            if (line.rfind("module", 0) == 0) {
                continue;
            }
            if (line.rfind("endmodule", 0) == 0) {
                continue;
            }
            std::stringstream ss(line);
            std::string token;
            while (ss >> token) {
                tokens.push_back(token);
            }

            if (tokens[0] == "input") { // Read inputs
                inputs = get_chunk(std::string("input"), tokens, file);
            }
            else if (tokens[0] == "output") { // Read outputs
                outputs = get_chunk(std::string("output"), tokens, file);
            }
            else if (tokens[0] == "wire") { // Read wires
                wires = get_chunk(std::string("wire"), tokens, file);
            }
            else {
                std::stringstream ss(line);
                /*
                    Get the wires that exist within parentheses and store them to _tokens
                */
                std::vector<std::string> _tokens = extract_substr_from_parentheses(line);

                std::vector<wire*> temp_inputs, temp_outputs;

                if (tokens[0] != "DFF_X1") {
                    temp_inputs = wire_names_to_ptrs(std::vector<std::string>(_tokens.begin(), _tokens.end() - 1), wires, inputs, outputs);
                    temp_outputs = wire_names_to_ptrs(std::vector<std::string>(_tokens.end() - 1, _tokens.end()), wires, inputs, outputs);
                }
                else {
                    if (_tokens.size() == 4) {
                        temp_inputs = wire_names_to_ptrs(std::vector<std::string>(_tokens.begin(), _tokens.end() - 2), wires, inputs, outputs);
                        temp_outputs = wire_names_to_ptrs(std::vector<std::string>(_tokens.end() - 2, _tokens.end()), wires, inputs, outputs);
                    }
                    else {
                        bool found_Q = false;
                        for (short unsigned i = 0; i < tokens.size(); i++) {
                            if (tokens[i].find(".Q(") != std::string::npos) {
                                found_Q = true;
                                break;
                            }
                        }

                        temp_inputs = wire_names_to_ptrs(std::vector<std::string>(_tokens.begin(), _tokens.end() - 1), wires, inputs, outputs);
                        if (found_Q) {
                            temp_outputs = wire_names_to_ptrs(std::vector<std::string>(_tokens.end() - 1, _tokens.end()), wires, inputs, outputs);
                            temp_outputs.push_back(NULL);
                        }
                        else {
                            temp_outputs.push_back(NULL);
                            temp_outputs.push_back(wire_names_to_ptrs(std::vector<std::string>(_tokens.end() - 1, _tokens.end()), wires, inputs, outputs)[0]);
                        }
                    }
                }
                
                gate* g = NULL;
                if (tokens[0] != "DFF_X1") {
                    g = new gate(tokens[0], tokens[1], temp_inputs, temp_outputs[0]);
                }
                else {
                    g = new gate(tokens[0], tokens[1], temp_inputs, temp_outputs[0], temp_outputs[1]);
                }
                
                gates[n_gates] = g;
                n_gates++;

                    
                for (short unsigned i = 0; i < temp_inputs.size(); i++) {
                    //std::cout << "Assigning " << g->get_name() << " to " << temp_inputs[i]->get_name() << std::endl;
                    temp_inputs[i]->set_to(g);
                }
                for (short unsigned i = 0; i < temp_outputs.size(); i++) {
                    //std::cout << "Assigning " << g->get_name() << " from " << temp_outputs[i]->get_name() << std::endl;
                    if (temp_outputs[i]) {
                        temp_outputs[i]->set_from(g);
                    }
                }
                putchar('\n');
            }
            tokens.clear();
        }

        file.close();
    }
    else {
        std::cerr << "Failed to open file" << std::endl;
        return EXIT_FAILURE;
    }

    print_info(wires, inputs, outputs, gates);

    putchar('\n'); putchar('\n');
    simulate(inputs, wires, outputs);

    clean(inputs, outputs, wires, gates);
    return EXIT_SUCCESS;
}
