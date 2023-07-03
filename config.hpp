#ifndef CONFIG_HPP
#define CONFIG_HPP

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
#include <iomanip>

//Max number of gates and wires
#define MAX_WIRES 4000
#define MAX_GATES 4000

/*
 * Probability of a set occuring. Used
 * in SET_appearance(const int probability)
 * Increasing this means higher SER
 */
#define SET_PROBABILITY 20

 /*
  * How many times to iterate over the circuit
  * setting gate outputs. Smaller circuits usually reach
  * their steady state in no more than 3 passes
  *
  * Execution times are SIGNIFICANTLY smaller if N_PASSES
  * is reduced to a smaller number like 10. Small numbers
  * however might not be suitable for larger and more complex
  * circuits.
  */
#define N_PASSES 50

//Max number of simulation iteration
#define LIMIT 100

/*
 * If defined then the output will be printed in detail.
 * Really not recommended for larger circuits
 */
#define VERBOSE

/*
* 1 defined as H
* 0 defined as L
*/
#define H 1
#define L 0

//Complementary logic
#define NOT(x) (!(x))

/*
 * Custom defines to visualize the gate inputs better
 */
#define first_input (this->inputs[0]->get_state())
#define second_input (this->inputs[1]->get_state())
#define third_input (this->inputs[2]->get_state())
#define fourth_input (this->inputs[3]->get_state())

//Define second input as CK just to visualize it better
//while dealing with DFFs
#define CK (this->inputs[1]->get_state())

//Predefine classes since they have pointers to each other
class wire;
class gate;

#endif
