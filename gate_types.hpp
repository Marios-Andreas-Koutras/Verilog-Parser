#pragma once

class gate {
private:
    std::string name;
    std::string type;

    struct edge* inputs[4];
    struct edge* output;

public:

    gate(std::string type, std::string name, std::vector<struct edge> edges) {
        short unsigned i;
        for (i = 0; i < 4; i++) {
            this->inputs[i] = NULL;
        }
        this->name = name;
        this->type = type;

        for (i = 0; i < edges.size() - 2; i++) {
            inputs[i] = &edges[i];
        }
        output = &edges[edges.size() - 1];
    }

    std::string get_name() {
        return this->name;
    }
    std::string get_type() {
        return this->name;
    }
    struct edge** get_inputs() {
        return inputs;
    }
    void iterate_inputs() {
        for (int i = 0; i < 4; i++) {
            if (inputs[i] != NULL) {
                // Do something with inputs[i]
                std::cout << inputs[i]->name << std::endl;
            }
        }
    }
};

