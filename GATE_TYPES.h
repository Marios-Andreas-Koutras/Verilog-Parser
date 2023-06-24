#pragma once

class gate {
private:
    std::string name;
    std::string type;

    struct edge *inputs[4];
    
public:
    
    gate(std::string name, std::string type, struct edge inputs[]) {
        for (short unsigned i = 0; i < 4; i++) {
            this->inputs[i] = NULL;
        }
        this->name = name;
        this->type = type;
    }

    std::string get_name() {
        return this->name;
    }
};

