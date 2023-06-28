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
		if (first_input == L && second_input == H) {
			if (this->Q) {
				Q->set_state(L);
			}
			if (this->QN) {
				QN->set_state(H);
			}
		}
		else if (first_input == H && second_input == H) {
			if (this->Q) {
				Q->set_state(H);
			}
			if (this->QN) {
				QN->set_state(L);
			}
		}
		else if (second_input == L) {
			if (this->Q) {
				Q->set_state(first_input);
			}
			if (this->QN) {
				if (first_input == H) {
					QN->set_state(L);
				}
				else {
					QN->set_state(H);
				}
			}
		}
	}

	else if (this->type == "INV_X1") {
		if (first_input == L) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
	}

	else if (this->type == "NAND3_X1") {
		if (first_input == H && second_input == H && third_input == H) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
	}

	else if (this->type == "OR2_X1") {
		if (first_input == L && second_input == L) {
			output->set_state(L);
		}
		else{
			output->set_state(H);
		}
	}

	else if (this->type == "NAND2_X1") {
		if (first_input == H && second_input == H) {
			output->set_state(L);
		}
		else {
			output->set_state(H);
		}
	}

	else if (this->type == "NOR2_X1") {
		if (first_input == L && second_input == L) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
	}

	else if (this->type == "AND2_X1") {
		if (first_input == H && second_input == H) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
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
