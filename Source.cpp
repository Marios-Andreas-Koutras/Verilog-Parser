#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <stack>

struct edge {
    std::string name;
    short unsigned int state;

    gate* from;
    gate* to;
};

#include "GATE_TYPES.hpp"


static std::vector<struct edge> get_chunk(std::string key, std::vector<std::string> tokens, std::ifstream& file) {

    std::string line;
    std::string token;
    size_t i;

    std::vector<struct edge> edges;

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
            struct edge temp;
            temp.name = tokens[i];
            temp.state = 0;

            edges.push_back(temp);
        }
        if (tokens.back()[tokens.back().size() - 1] == ';') {
            edges[edges.size() - 1].name.erase(remove(edges[edges.size() - 1].name.begin(), edges[edges.size() - 1].name.end(), ';'));
            //std::cout << nodes[nodes.size() - 1].name << std::endl;
            break;
        }
        else {
            std::getline(file, line);
            tokens.clear();
        }
    }

    return edges;
}


static void initialize_ptrs(std::vector<struct edge>* inputs, std::vector<struct edge>* outputs, std::vector<struct edge>* wires) {

    short unsigned i;

    for (i = 0; i < inputs->size(); i++) {
        inputs->at(i).from = NULL;
        inputs->at(i).to = NULL;
        inputs->at(i).state = 0;
    }

    for (i = 0; i < outputs->size(); i++) {
        outputs->at(i).from = NULL;
        outputs->at(i).to = NULL;
        outputs->at(i).state = 0;
    }

    for (i = 0; i < wires->size(); i++) {
        wires->at(i).from = NULL;
        wires->at(i).to = NULL;
        wires->at(i).state = 0;
    }
}

std::vector<std::string> extractSubstringsInParentheses(const std::string& str) {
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

    return substrings;
}

std::vector<struct edge> get_edges(std::vector<struct edge> input,
    std::vector<struct edge> output,
    std::vector<struct edge> wire,
    std::vector<std::string> edge_names) {

    std::vector<struct edge> a;

    for (auto i = 0; i < edge_names.size(); i++) {
        for (auto j = 0; j < input.size(); j++) {
            if (input[j].name == edge_names[i]) {
                a.push_back(input[j]);
            }
        }
        for (auto j = 0; j < output.size(); j++) {
            if (output[j].name == edge_names[i]) {
                a.push_back(output[j]);
            }
        }
        for (auto j = 0; j < wire.size(); j++) {
            if (wire[j].name == edge_names[i]) {
                a.push_back(wire[j]);
            }
        }
    }
    return a;
}


int main() {
    //std::ifstream file("./input_files/s27_mapped.txt");
    std::ifstream file("./input_files/s27_mapped.txt");
    std::string line;

    std::vector<std::string> tokens;

    std::vector<struct edge> inputs;
    std::vector<struct edge> outputs;
    std::vector<struct edge> wires;
    std::vector<gate> gates;

    if (file.is_open()) {
        while (std::getline(file, line)) {

            if (line[0] == '/' || line.empty()) {
                continue;
            }
            if (line.rfind("module", 0) == 0) {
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

            else if (tokens[0] == "wire") {
                wires = get_chunk(std::string("wire"), tokens, file);
            }

            else {
                std::stringstream ss(line);
                //std::cout << line << std::endl;
                //break;

                while (ss >> token) {
                    tokens.push_back(token);
                }

                //std::cout << line << std::endl;

                if (tokens[0] == "DFF_X1") {

                    std::vector<std::string> _tokens = extractSubstringsInParentheses(line);
                    std::vector<struct edge> curr_edges;

                    /*
                    for (short unsigned i = 0; i < _tokens.size(); i++) {
                        std::cout << _tokens[i] << std::endl;
                    }*/

                    curr_edges = get_edges(inputs, outputs, wires, _tokens);

                    for (short unsigned i = 0; i < curr_edges.size(); i++) {
                        std::cout << curr_edges[i].name << std::endl;
                    }
                    std::cout << curr_edges.size() << std::endl;

                    gate g(tokens[0], tokens[1], curr_edges);
                    gates.push_back(g);
                }

                break;
            }

            tokens.clear();
        }

        file.close();
    }
    else {
        std::cerr << "Failed to open file" << std::endl;
    }
    /*
    for (int i = 0; i < inputs.size(); i++) {
        std::cout << inputs.at(i).name << std::endl;
    }

    for (int i = 0; i < outputs.size(); i++) {
        std::cout << outputs.at(i).name << std::endl;
    }
    

    for (int i = 0; i < wires.size(); i++) {
        std::cout << wires.at(i).name << std::endl;
    }*/

    std::cout << gates[0].get_name() << std::endl;
    gates[0].iterate_inputs();


    return 0;
}