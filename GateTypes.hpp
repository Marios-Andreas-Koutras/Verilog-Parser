#ifndef GATETYPES_HPP
#define GATETYPES_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <stack>

#define MAX_WIRES 4000
#define MAX_GATES 4000

#define H 1
#define L 0

class wire;
class gate;

class gate {
private:
	std::string name, type;

	std::vector<wire*> inputs;
	wire* output;

public:

	gate(std::string type, std::string name, std::vector<wire*> inputs, wire* output);

	std::string get_name();
	//short unsigned get_gate_output();

	void set_inputs(std::vector<wire*>inputs);
	void set_output(wire* output);

	std::vector<wire*> get_inputs();
	wire* get_output();
};



class wire {
private:
	std::string name;
	short unsigned int state;

	gate* from;
	std::vector<gate*> to;
public:
	wire(std::string name, short unsigned int state);

	void set_from(gate* from);
	void set_to(gate* to);
	void set_name(std::string name);

	std::string get_from();
	std::vector<gate*> get_to();

	std::string get_name();
	short unsigned get_state();
	void set_state(short unsigned state);


};

#endif