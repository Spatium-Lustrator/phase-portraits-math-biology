#include "solver.hpp"

/* Solver */

Solver::Solver(std::string value_directory_charts_data) : directory_charts_data(value_directory_charts_data) {};

void Solver::set_file_name_to_save_charts_data(std::string file_name) { file_name_to_save_charts_data=file_name; };

std::string Solver::get_file_name_to_save_charts_data() { return file_name_to_save_charts_data; };

/* RK2 */

SolverRK2::SolverRK2(std::string value_directory_charts_data) : Solver(value_directory_charts_data) {};

SystemState SolverRK2::step(SystemState (*f)(SystemState state), SystemState current_state, double h) {
  
    SystemState k1, k2;
    SystemState new_state;


};