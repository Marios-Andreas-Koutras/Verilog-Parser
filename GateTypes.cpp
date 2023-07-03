#include "GateTypes.hpp"

/*
 * gate class method implementations
 * See GateTypes.hpp for documentation
*/

//Gate constructor
gate::gate(std::string type, std::string name, std::vector<wire*> inputs, wire* output) {
	this->type = type;
	this->name = name;

	this->inputs = inputs;
	this->output = output;

	// This is the constructor for a regular gate
	// Such gate has no Q or QN
	this->Q = NULL;
	this->QN = NULL;
}

//DFF_X1 constructor
gate::gate(std::string type, std::string name, std::vector<wire*> inputs, wire* Q, wire* QN) {
	this->type = type;
	this->name = name;

	this->inputs = inputs;
	this->output = NULL; //Output is NULL in D Flip Flops

	// Set Q and QN are valid for DFF_X1
	this->Q = Q;
	this->QN = QN;
}

std::string gate::get_name() const {
	return this->name;
}

/*
 * All gate implementations comply with the documentation of
 * https://www.cs.upc.edu/~jpetit/CellRouting/nangate/Front_End/Doc/Databook/CornerList.html
*/
void gate::set_gate_output() {

	/*
	 * DFF_X1 operates with a positive clock according to:
	 * https://www.multisim.com/help/components/d-flip-flops/
	 */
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

	

	else if (this->type == "OR2_X1") {
		if (first_input == L && second_input == L) {
			output->set_state(L);
		}
		else {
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

	else if (this->type == "NAND3_X1") {
		if (first_input == H && second_input == H && third_input == H) {
			output->set_state(L);
		}
		else {
			output->set_state(H);
		}
		return;
	}
	else if (this->type == "NAND4_X1") {
		if (first_input == H && second_input == H && third_input == H && fourth_input == H) {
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
	else if (this->type == "AND3_X1") {
		if (first_input == H && second_input == H && third_input == H) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
	}
	else if (this->type == "AND4_X1") {
		if (first_input == H && second_input == H && third_input == H && fourth_input == H) {
			output->set_state(H);
		}
		else {
			output->set_state(L);
		}
		return;
		}

	std::cout << "Gate not found: "<< this->get_type() << std::endl;
}

void gate::set_inputs(std::vector<wire*>inputs) {
	this->inputs = inputs;
}
void gate::set_output(wire* output) {
	this->output = output;
}

std::string gate::get_type() const {
	return this->type;
}

std::vector<wire*> gate::get_inputs() const {
	return this->inputs;
}

std::vector<wire*> gate::get_output() const {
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


/*
 * wire class method implementations
 * See GateTypes.hpp for documentation
*/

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

gate* wire::get_from() const {
	return this->from;
}

std::vector<gate*> wire::get_to() const {
	return this->to;
}

void wire::set_name(std::string name) {
	this->name = name;
}


std::string wire::get_name() const {
	return this->name;
}

short unsigned wire::get_state() const {
	return this->state;
}

void wire::set_state(short unsigned state) {
	this->state = state;
}