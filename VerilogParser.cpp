#include "utility.hpp"

size_t n_inputs = 0, n_outputs = 0, n_wires = 0, n_gates = 0;

/*
 * Responsible for properly reading a "chunk" of data followed by a "key". The key could be either
 * "input", "output" or "wire".
 */
wire** get_chunk(const std::string key, std::vector<std::string> tokens, std::ifstream& file) {

    std::string line;
    std::string token;
    size_t i;

    //Create the pointer matrix of wires
    //which depending on the key will either be the inputs,
    //outputs or wires.
    wire** wires;
    wires = new wire * [MAX_WIRES];
    initialize_pointers(wires, MAX_WIRES); //Set everything to NULL

    while (true) {

        if (tokens.empty() || tokens[0] != key) {
            //Split line into tokens
            std::stringstream ss(line);
            while (ss >> token) {
                tokens.push_back(token);
            }
        }
        //Remove commas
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
            //Create the new wire*. Initialize its state to L
            //Add it to the inputs, outputs or wires depending on the key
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
        //Remove the semicolon from the last token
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

            //Since we found a semicolon the chunk has ended.
            //break and return the pointer
            break;
        }
        else {
            //Still more to read. Loop.
            std::getline(file, line);
            tokens.clear();
        }
    }

    return wires;
}

/*
 * Knowing the wire names return a vector of wire pointers of these wires.
 * For example, knowing the wire names X and Y would return a vector of size 2
 * with pointers to the object X and object Y.
 */
std::vector<wire*> wire_names_to_ptrs(const std::vector<std::string> wire_names, wire** wires, wire** inputs, wire** outputs) {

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

/*
 * Immediately called after loading the file.
 * Visualizes the circuit
 */
static void print_info(wire** wires, wire** inputs, wire** outputs, gate** gates) {
    std::cout << "WIRE INFO" << std::endl;
    for (short unsigned i = 0; i < n_wires; i++) {
        if (wires[i]->get_from()) {
            std::cout << std::setw(6) << "Wire " << std::setw(5) << wires[i]->get_name() << ": from " << std::setw(6) << wires[i]->get_from()->get_name() << " to ";
        }
        else {
            std::cout << std::setw(6) << "Wire " << std::setw(4) << wires[i]->get_name() << ": from -" << " to ";
        }

        std::vector<gate*>to = wires[i]->get_to();
        for (short unsigned j = 0; j < to.size(); j++) {
            std::cout << std::setw(6) << to[j]->get_name() << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "\nINPUT INFO" << std::endl;
    for (short unsigned i = 0; i < n_inputs; i++) {
        if (inputs[i]->get_from()) {
            std::cout << "Input " << std::setw(6) << inputs[i]->get_name() << ": from " << inputs[i]->get_from()->get_name() << " to ";
        }
        else {
            std::cout << "Input " << std::setw(6) << inputs[i]->get_name() << ": from -" << " to ";
        }
        std::vector<gate*>to = inputs[i]->get_to();
        if (to.size() == 0) {
            std::cout << "-";
        }
        else {
            for (short unsigned j = 0; j < to.size(); j++) {
                std::cout << std::setw(6) << to[j]->get_name() << " ";
            }
        }
        std::cout << std::endl;
    }

    std::cout << "\nOUTPUT INFO" << std::endl;
    for (short unsigned i = 0; i < n_outputs; i++) {
        if (outputs[i]->get_from()) {
            std::cout << "Output " << std::setw(6) << outputs[i]->get_name() << ": from " << std::setw(6) << outputs[i]->get_from()->get_name() << " to ";
        }
        else {
            std::cout << "Output " << std::setw(6) << outputs[i]->get_name() << ": from -" << " to ";
        }
        std::vector<gate*>to = outputs[i]->get_to();
        for (short unsigned j = 0; j < to.size(); j++) {
            std::cout << std::setw(6) << to[j]->get_name() << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "\nGATE INFO" << std::endl;
    for (short unsigned i = 0; i < n_gates; i++) {
        std::cout << "Gate: " << std::setw(6) << gates[i]->get_name() << " Inputs: ";
        std::vector<wire*> inputs = gates[i]->get_inputs();
        if (inputs.size() == 0) {
            std::cout << "-";
        }
        else {
            for (short unsigned j = 0; j < inputs.size(); j++) {
                std::cout << std::setw(5) << inputs[j]->get_name() << " ";
            }
        }
        std::vector<wire*> out = gates[i]->get_output();
        std::cout << "| Output: ";

        if (gates[i]->get_type() == "DFF_X1") {
            if (out[0]) {
                std::cout << "Q : " << std::setw(6) << out[0]->get_name() << "|";
            }
            else {
                std::cout << "Q :      -|";
            }
            if (out[1]) {
                std::cout << " QN: " << std::setw(6) << out[1]->get_name();
            }
            else {
                std::cout << " QN:     -";
            }

        }
        else {
            std::cout << out[0]->get_name();
        }
        std::cout << std::endl;
    }
}

//Set the state of every wire to 0(L)
void reset_state(wire** inputs, wire** wires, wire** outputs) {
    for (short unsigned i = 0; i < n_wires; i++) {
        wires[i]->set_state(L);
    }
    for (short unsigned i = 0; i < n_outputs; i++) {
        outputs[i]->set_state(L);
    }
    for (short unsigned i = 0; i < n_inputs; i++) {
        inputs[i]->set_state(L);

    }
}

/*
 * Check vector of integers v and return true of every value of v is greater than or equal to n.
 * For example with n=2 this would return true of every vector element is >=2.
 * This is used to ensure we have looped through the circuit and set every primary output
 * at least n times.
 */
const bool more_than_n_passes(const std::vector<short unsigned> v, const short unsigned n) {
    for (short unsigned k = 0; k < v.size(); k++) {
        if (v[k] < n) {
            return false;
        }
    }
    return true;
}

/*
 * Function to simulate the circuit.
 */
unsigned short** simulate(wire** inputs, wire** wires, wire** outputs) {

    //Number of possible inputs
    long unsigned int n_combinations = pow(2, n_inputs);

    //Loop variables
    long unsigned int i, j, k;

    //Limit counter
    short unsigned limit = 0;

    //Matrix that will store all possible inputs from 000 to 111
    short unsigned int** input_combinations;

    //Matrix that will store the POs for every simulation
    short unsigned** primary_outputs;

    //Allocate memory from heap
    input_combinations = new short unsigned* [n_combinations];
    primary_outputs = new short unsigned* [n_combinations];
    for (i = 0; i < n_combinations; i++) {
        input_combinations[i] = new short unsigned[n_inputs];
        primary_outputs[i] = new short unsigned[n_outputs];
    }

    //Initialize input vectors
    for (i = 0; i < n_combinations; i++) {
        for (j = 0; j < n_inputs; j++) {
            input_combinations[i][j] = (i >> j) & 1;
        }
    }

    //CIRCUIT SIMULATION STARTS HERE
    for (i = 0; i < n_combinations; i++) {
        limit = 0;
        //If this is the start of the simulation print the 
        //names of the input gates
#ifdef VERBOSE
        if (i == 0) {
            for (j = 0; j < n_inputs; j++) {
                std::cout << std::setw(6) << inputs[j]->get_name();
            }
            for (j = 0; j < (size_t)n_outputs; j++) {
                if (j == 0) {
                    putchar('|');
                }
                std::cout << std::setw(6) << outputs[j]->get_name();
            }
        }putchar('\n');
#endif

        //After every loop reset every wire to L
        reset_state(inputs, wires, outputs);
        k = 0;
        //Set the state of the inputs according
        //to the current vector if inputs
        //Each line of input_combinations is an input vector
        for (j = n_inputs - 1; j >= 0; j--) {
            inputs[k]->set_state(input_combinations[i][j]);
            k++;
            if (k == n_inputs)
                break;
        }

        /*
        * The circuit is broken down as levels
        * For example the wires of the first level are the inputs
        * The first level of gates are the gates where the inputs are connected
        * The second level of wires are the outputs of the first level of gates
        */
        std::vector<wire*> curr_wire_level;
        std::vector<gate*> curr_gate_level;

        //Initialize wire levels at every iteration
        //Also print the current input vector
        for (j = 0; j < n_inputs; j++) {
            curr_wire_level.push_back(inputs[j]);
#ifdef VERBOSE
            std::cout << std::setw(6) << inputs[j]->get_state();
#endif
        }

        /*
        * How many times has each PO been set?
        * passes is used as a way to determine whether we have reached
        * the steady state or not
        */
        std::vector<short unsigned> passes(n_outputs, 0);

        //Vector of all visited POs
        std::vector<wire*> visited_primary_output;

        //Loops through the circuit and sets
        //every gate in its path
        while (1) {
            for (j = 0; j < curr_wire_level.size(); j++) {
                //Get the gates that the current inputs point to
                if (!curr_wire_level[j]) {
                    continue;
                }
                std::vector<gate*> tmp = curr_wire_level[j]->get_to();

                //Get all unique gates of the current level
                for (k = 0; k < tmp.size(); k++) {
                    //If the current level of gates doesn't contain
                    //the current gate then add it
                    //Keep only unique gates
                    if (contains(curr_gate_level, tmp[k]) == false) {
                        curr_gate_level.push_back(tmp[k]);
                    }
                }
            }

            /*
            * Using the curr_wire_level we have found the next level
            * of gates. Now we can initialize them all.
            */
            for (j = 0; j < curr_gate_level.size(); j++) {
                curr_gate_level[j]->set_gate_output();
            }

            for (j = 0; j < curr_wire_level.size(); j++) {
                if (!curr_wire_level[j]) {
                    continue;
                }
                //If the current level of wires contains a PO
                if (contains(outputs, n_outputs, curr_wire_level[j])) {

                    //Every time a primary output is set store it in the visited_primary_output vector
                    //and increase its number of passes. Number of passes is the times the wire has been set
                    if (contains(visited_primary_output, curr_wire_level[j]) == false) {
                        visited_primary_output.push_back(curr_wire_level[j]);
                    }
                    for (k = 0; k < visited_primary_output.size(); k++) {
                        if (visited_primary_output[k] == curr_wire_level[j]) {
                            passes[k]++;
                            break;
                        }
                    }
                }
            }
            /*
             * This if is used to break the loop. If the visited_primary_output has a size equal to
             * the number of outputs then we have set every primary output. If more_than_n_passes() returns
             * true then we have seat every primary output at least N_PASSES times.
             * N_PASSES is defined in config.hpp
             */
            if (visited_primary_output.size() == n_outputs) {
                limit++;
            }
            if ((visited_primary_output.size() == n_outputs && more_than_n_passes(passes, N_PASSES)) || limit >= LIMIT) {
                for (k = 0; k < n_outputs; k++) {
#ifdef VERBOSE
                    if (k == 0) {
                        putchar('|');
                    }
#endif
                    primary_outputs[i][k] = outputs[k]->get_state();
#ifdef VERBOSE
                    std::cout << std::setw(6) << outputs[k]->get_state();
#endif 
                }
                break;
            }

            /*
             * If the loop continues then find the next level of wires
             * and clear the current level of gates. Then continue until
             * the above if is satisfied.
             */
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
    }

    //Clean up
    for (i = 0; i < n_combinations; i++) {
        delete[] input_combinations[i];
    }
    delete[] input_combinations;

#ifdef VERBOSE
    putchar('\n');
#endif
    return primary_outputs;
}

unsigned short** simulate_with_SETs(wire** inputs, wire** wires, wire** outputs, gate** gates) {

    size_t n_combinations = pow(2, n_inputs);
    size_t i, j, k;
    short unsigned limit = 0;
    unsigned short** input_combinations;
    unsigned short** primary_outputs;

    input_combinations = new unsigned short* [n_combinations];
    primary_outputs = new unsigned short* [n_combinations];
    for (i = 0; i < n_combinations; i++) {
        input_combinations[i] = new short unsigned[n_inputs];
        primary_outputs[i] = new short unsigned[n_outputs];
    }

    for (i = 0; i < (size_t)n_combinations; ++i) {
        for (j = 0; j < (size_t)n_inputs; ++j) {
            input_combinations[i][j] = (i >> j) & 1;
        }
    }

    std::vector<gate*> excluded_gates = find_SET_excluded_gates(gates, outputs, wires);

    for (i = 0; i < n_combinations; i++) {
        limit = 0;
#ifdef VERBOSE
        if (i == 0) {
            for (j = 0; j < (size_t)n_inputs; j++) {
                std::cout << std::setw(6) << inputs[j]->get_name();
            }
            for (j = 0; j < (size_t)n_outputs; j++) {
                if (j == 0) {
                    putchar('|');
                }
                std::cout << std::setw(6) << outputs[j]->get_name();
            }
        }putchar('\n');
#endif

        reset_state(inputs, wires, outputs);
        k = 0;
        for (j = n_inputs - 1; j >= 0; j--) {
            inputs[k]->set_state(input_combinations[i][j]);
            k++;
            if (j == 0)
                break;
        }

        std::vector<wire*> curr_wire_level;
        std::vector<gate*> curr_gate_level;

        //Initialize wires as the inputs;
        for (j = 0; j < (size_t)n_inputs; j++) {
            curr_wire_level.push_back(inputs[j]);
#ifdef VERBOSE
            std::cout << std::setw(6) << inputs[j]->get_state();
#endif
        }

        std::vector<wire*>temp_outputs;

        std::vector<short unsigned> passes(n_outputs, 0);
        std::vector<wire*> visited_primary_output;

        while (1) {
            for (j = 0; j < curr_wire_level.size(); j++) {
                //Get the gates that the current inputs point to
                if (!curr_wire_level[j]) {
                    continue;
                }
                std::vector<gate*> tmp = curr_wire_level[j]->get_to();

                //Get all unique gates of the current level
                for (k = 0; k < tmp.size(); k++) {
                    if (contains(curr_gate_level, tmp[k]) == false) {
                        curr_gate_level.push_back(tmp[k]);
                    }
                }
            }

            //Set all gates. Also introduce SETs.
            for (j = 0; j < curr_gate_level.size(); j++) {

                curr_gate_level[j]->set_gate_output();

                //If the circuit has not reached its steady state then do
                //not produce SETs.
                if (!more_than_n_passes(passes, N_PASSES - 2) && limit < LIMIT - 2) {
                    continue;
                }
                /*
                 * Else if the current gate is vulnerable to sets and the probability function has returned true
                 * then produce a SET. There is a SET_PROBABILITY% chance of a set occuring.
                 * SET_PROBABILITY is defined in config.hpp. Higher SET_PROBABILITY means higher SER.
                 */
                if (!contains(excluded_gates, curr_gate_level[j]) && SET_appearance(SET_PROBABILITY)) {
                    std::vector<wire*> tmp = curr_gate_level[j]->get_output();
                    if (tmp.size() == 2) {
                        if (tmp[0])
                            tmp[0]->set_state(NOT(tmp[0]->get_state()));
                        if (tmp[1])
                            tmp[1]->set_state(NOT(tmp[1]->get_state()));
                    }
                    if (tmp.size() == 1) {
                        if (tmp[0])
                            tmp[0]->set_state(NOT(tmp[0]->get_state()));
                    }
                }
            }

            for (j = 0; j < curr_wire_level.size(); j++) {
                if (!curr_wire_level[j]) {
                    continue;
                }
                if (contains(outputs, n_outputs, curr_wire_level[j])) {
                    temp_outputs.push_back(curr_wire_level[j]);

                    //Every time a primary output is set store it in the visited_primary_output vector
                    //and increase its number of passes
                    if (contains(visited_primary_output, curr_wire_level[j]) == false) {
                        visited_primary_output.push_back(curr_wire_level[j]);
                    }
                    for (k = 0; k < visited_primary_output.size(); k++) {
                        if (visited_primary_output[k] == curr_wire_level[j]) {
                            passes[k]++;
                            break;
                        }
                    }
                }
            }
            if (visited_primary_output.size() == n_outputs) {
                limit++;
            }
            if ((visited_primary_output.size() == n_outputs && more_than_n_passes(passes, N_PASSES)) || (limit >= LIMIT)) {
                for (k = 0; k < n_outputs; k++) {
#ifdef VERBOSE
                    if (k == 0) {
                        putchar('|');
                    }
#endif
                    primary_outputs[i][k] = outputs[k]->get_state();
#ifdef VERBOSE
                    std::cout << std::setw(6) << outputs[k]->get_state();
#endif
                }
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
    }

    for (i = 0; i < n_combinations; i++) {
        delete[] input_combinations[i];
    }
    delete[] input_combinations;

#ifdef VERBOSE
    putchar('\n');
#endif
    return primary_outputs;
}

void calculate_SER(short unsigned** a, short unsigned** b, size_t height, size_t width, wire** outputs) {

    unsigned int bit_flips = 0;
    std::stack<double> ser_stack;
    for (size_t i = 0; i < width; i++) {
        for (size_t j = 0; j < height; j++) {
            if (a[j][i] != b[j][i]) {
                bit_flips++;
            }

            if (j == height - 1) {
                ser_stack.push(((double)bit_flips / height) * 100);
                std::cout << outputs[i]->get_name() << " SER: " << ser_stack.top() << '%' << std::endl;
                bit_flips = 0;
            }
        }
    }

    double sum = 0;
    int stack_size = ser_stack.size();
    while (!ser_stack.empty()) {
        sum += ser_stack.top();
        ser_stack.pop();
    }
    sum = sum / stack_size;
    std::cout << "Overall SER: " << sum << '%' << std::endl;
}


int main() {
    std::string path;
    std::cout << "Available files: 27, 298, 344, 400, 510, 1423\n";
    std::cout << "Enter corresponding file number: ";
    std::cin >> path;
    std::ifstream file("./input_files/s" + path + "_mapped.txt");

    clear_screen();
    std::cout << "Reading file..." << std::endl;
    clear_screen();

    std::string line;
    std::vector<std::string> tokens;

    wire** wires = NULL;
    wire** inputs = NULL;
    wire** outputs = NULL;
    gate** gates = NULL;

    gates = new gate * [MAX_GATES];
    for (short unsigned i = 0; i < MAX_GATES; i++) {
        gates[i] = NULL;
    }

    if (file.is_open()) {
        bool input_found = false;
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
                input_found = true;
                inputs = get_chunk(std::string("input"), tokens, file);
            }
            else if (tokens[0] == "output") { // Read outputs
                outputs = get_chunk(std::string("output"), tokens, file);
            }
            else if (tokens[0] == "wire") { // Read wires
                wires = get_chunk(std::string("wire"), tokens, file);
            }
            else if (!input_found) {
                ss.clear();
                line.clear();
                tokens.clear();
                continue;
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
                    temp_inputs[i]->set_to(g);
                }
                for (short unsigned i = 0; i < temp_outputs.size(); i++) {
                    if (temp_outputs[i]) {
                        temp_outputs[i]->set_from(g);
                    }
                }
            }
            tokens.clear();
        }

        file.close();
    }
    else {
        std::cerr << "Failed to open file" << std::endl;
        return EXIT_FAILURE;
    }

#ifdef VERBOSE
    print_info(wires, inputs, outputs, gates);
#endif

#ifdef VERBOSE
    std::cout << "\nTruth Table: " << std::endl;
#endif
    unsigned short** outputs_without_SETs = simulate(inputs, wires, outputs);
#ifdef VERBOSE
    putchar('\n'); putchar('\n');
    std::cout << "Truth Table after SET simulation: " << std::endl;
#endif
    unsigned short** outputs_with_SETs = simulate_with_SETs(inputs, wires, outputs, gates);

    calculate_SER(outputs_without_SETs, outputs_with_SETs, pow(2, n_inputs), n_outputs, outputs);

    clean(inputs, outputs, wires, gates, outputs_without_SETs, outputs_with_SETs);

    return EXIT_SUCCESS;
}
