#ifndef GATETYPES_HPP
#define GATETYPES_HPP

#include "config.hpp"

class gate {
private:
	//Gate name and type
	std::string name, type;

	//Store the gate inputs as a vector of wires
	std::vector<wire*> inputs;

	//Output is only used of type != "DFF_X1"
	//Otherwise NULL
	wire* output;

	//Q and QN are only used if type == "DFF_X1"
	//Otherwise NULL
	wire* Q;
	wire* QN;

public:
	//Gate constructor (Everything that is not a D Flip-Flop)
	gate(std::string type, std::string name, std::vector<wire*> inputs, wire* output);

	//Exclusive DFF_X1 Constructor
	gate(std::string type, std::string name, std::vector<wire*> inputs, wire* Q, wire* QN);

	//Get gate name
	std::string get_name() const;

	//Set the gate's output depending on the inputs vector
	//More info on GateTypes.cpp
	void set_gate_output();

	//Store the gate inputs as a vector of wires
	void set_inputs(std::vector<wire*>inputs);
	//Set gate output
	void set_output(wire* output);

	//Return a vector of the inputs of the gate
	std::vector<wire*> get_inputs() const;

	//Return a vector of the gate's outputs
	//DFF_X1 counts as a gate. If the gate is a DFF_X1
	//then return a vector of size 2 with Q and QN.
	//Otherwise return a vector of size 1 the gate's single output.
	std::vector<wire*> get_output() const;

	//Get the gate's type (ex. NAND3_X1 / DFF_X1 / INV_X1)
	std::string get_type() const;

};


class wire {
private:
	//Wire name
	std::string name;

	//1 or 0 - Low(L) or High(H): See config.hpp lines 22-23
	short unsigned int state;

	//A wire can have only one source but several
	//destinations. Store the source as a gate*
	//and the destinations as a vector of gate*
	gate* from;
	std::vector<gate*> to;
public:
	//Simple constructor - Initializes name and wire state (1 or 0)
	wire(std::string name, short unsigned int state);

	//Set the wire's source
	void set_from(gate* from);

	//Add "to" to the vector of destinations of the wire
	void set_to(gate* to);

	//Set wire name
	void set_name(std::string name);

	//Get the gate source of the wire
	gate* get_from() const;

	//Get the gates this wire is an input to
	std::vector<gate*> get_to() const;

	//Get wire name
	std::string get_name() const;
	//Get wire state (1 or 0)
	short unsigned get_state() const;

	//Set wire's state (1 or 0)
	void set_state(short unsigned state);
};

#endif