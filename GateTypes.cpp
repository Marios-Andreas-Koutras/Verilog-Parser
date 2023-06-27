#include "GateTypes.hpp"

#define first_input (this->inputs[0]->get_state())
#define second_input (this->inputs[1]->get_state())
#define third_input (this->inputs[2]->get_state())
#define fourth_input (this->inputs[3]->get_state())

std::string gate::get_name() {
	return this->name;
}

gate::gate(std::string type, std::string name, std::vector<wire*> inputs, wire* output) {
	this->type = type;
	this->name = name;
	this->inputs = inputs;
	this->output = output;
}
/*
short unsigned int gate::get_gate_output() {
	
}*/

void gate::set_inputs(std::vector<wire *>inputs) {
	this->inputs = inputs;
}
void gate::set_output(wire* output) {
	this->output = output;
}

std::vector<wire*> gate::get_inputs() {
	return this->inputs;
}

wire* gate::get_output() {
	return this->output;
}






wire::wire(std::string name, short unsigned int state) {
	this->name = name;
	this->state = state;

	this->from = NULL;
}

void wire::set_from(gate* from) {
	this->from = from;
}

void wire::set_to(gate* to) {
	this->to.push_back(to);
}

std::string wire::get_from() {
	if (this->from) {
		return this->from->get_name();
	}
	else {
		return "-";
	}
}

std::vector<gate *> wire::get_to() {
	return this->to;
}

void wire::set_name(std::string name) {
	this->name = name;
}

std::string wire::get_name() {
	return this->name;
}

short unsigned wire::get_state() {
	return this->state;
}

void wire::set_state(short unsigned state) {
	this->state = state;
}
