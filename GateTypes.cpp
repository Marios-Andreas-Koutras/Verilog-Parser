#include "GateTypes.hpp"

#define first_input (this->inputs[0]->get_state())
#define second_input (this->inputs[1]->get_state())
#define third_input (this->inputs[2]->get_state())
#define fourth_input (this->inputs[3]->get_state())

#define CK (this->inputs[1]->get_state())

std::string gate::get_name() {
	return this->name;
}

gate::gate(std::string type, std::string name, std::vector<wire*> inputs, wire* output) {
	this->type = type;
	this->name = name;

	this->inputs = inputs;
	this->output = output;

	this->Q = NULL;
	this->QN = NULL;
}
gate::gate(std::string type, std::string name, std::vector<wire*> inputs, wire* Q, wire* QN) {
	this->type = type;
	this->name = name;

	this->inputs = inputs;
	this->output = NULL;

	this->Q = Q;
	this->QN = QN;
}

void gate::set_gate_output() {

	if (this->type == "DFF_X1") {
		if (CK == L) {//Clock High to Low - Outputs remain the same
			return;
		}
		else {
			if (Q) {
				Q->set_state(first_input);
			}
			if (QN) {
				QN->set_state(NOT(first_input));
			}
		}
		return;
	}

	else if (this->type == "INV_X1") {
		if (first_input == L) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
	}

	else if (this->type == "NAND3_X1") {
		if (first_input == H && second_input == H && third_input == H) {
			output->set_state(L);
		}
		else {
			output->set_state(H);
		}
		return;
	}

	else if (this->type == "OR2_X1") {
		if (first_input == L && second_input == L) {
			output->set_state(L);
		}
		else{
			output->set_state(H);
		}
		return;
	}

	else if (this->type == "NAND2_X1") {
		if (first_input == H && second_input == H) {
			output->set_state(L);
		}
		else {
			output->set_state(H);
		}
		return;
	}

	else if (this->type == "NOR2_X1") {
		if (first_input == L && second_input == L) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
	}
	else if (this->type == "NOR3_X1") {
		if (first_input == L && second_input == L && third_input == L) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
	}
	else if (this->type == "NOR4_X1") {
		if (first_input == L && second_input == L && third_input == L && fourth_input == L) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
	}

	else if (this->type == "AND2_X1") {
		if (first_input == H && second_input == H) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
	}
}

void gate::set_inputs(std::vector<wire *>inputs) {
	this->inputs = inputs;
}
void gate::set_output(wire* output) {
	this->output = output;
}

std::string gate::get_type() {
	return this->type;
}

std::vector<wire*> gate::get_inputs() {
	return this->inputs;
}

std::vector<wire*> gate::get_output() {
	std::vector<wire*> t;
	if (this->type != "DFF_X1") {
		t.push_back(this->output);
	}
	else {
		t.push_back(this->Q);
		t.push_back(this->QN);
	}

	return t;
}






wire::wire(std::string name, short unsigned int state) {
	this->name = name;
	this->state = state;

	this->set = false;

	this->from = NULL;
}

void wire::set_from(gate* from) {
	this->from = from;
}

void wire::set_to(gate* to) {
	this->to.push_back(to);
}

gate* wire::get_from() {
	return this->from;
}

std::vector<gate *> wire::get_to() {
	return this->to;
}

void wire::set_name(std::string name) {
	this->name = name;
}

void wire::was_set(bool x) {
	this->set = x;
}
bool wire::is_set() {
	return this->set;
}

std::string wire::get_name() {
	return this->name;
}

short unsigned wire::get_state() {
	return this->state;
}

void wire::set_state(short unsigned state) {
	this->state = state;
	this->was_set(true);
}
