#ifndef GATETYPES_HPP
#define GATETYPES_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <stack>
#include <chrono>
#include <thread>
#include <random>
#include <cstdint>

#define MAX_WIRES 4000
#define MAX_GATES 4000

#define SET_PROBABILITY 10
#define N_PASSES 100

#define H 1
#define L 0

#define NOT(x) (!(x))

class wire;
class gate;

class gate {
private:
	std::string name, type;

	std::vector<wire*> inputs;
	wire* output;

	wire* Q;
	wire* QN;

public:
	//Gate constructor
	gate(std::string type, std::string name, std::vector<wire*> inputs, wire* output);

	//DFF_X1 Constructor
	gate(std::string type, std::string name, std::vector<wire*> inputs, wire* Q, wire* QN);

	//Get gate name
	std::string get_name();

	//Set the gate's output depending on the inputs vector
	void set_gate_output();

	void set_inputs(std::vector<wire*>inputs);
	void set_output(wire* output);

	std::vector<wire*> get_inputs();
	std::vector<wire*> get_output();

	std::string get_type();

};


class wire {
private:
	std::string name;
	short unsigned int state;
	bool set;

	gate* from;
	std::vector<gate*> to;
public:
	wire(std::string name, short unsigned int state);

	void set_from(gate* from);
	void set_to(gate* to);
	void set_name(std::string name);
	void was_set(bool x);
	bool is_set();

	gate* get_from();
	std::vector<gate*> get_to();

	std::string get_name();
	short unsigned get_state();
	void set_state(short unsigned state);

};

#endif