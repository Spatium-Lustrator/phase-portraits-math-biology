#include "solver.hpp"

#include <math.h>

/* Solution */

Solution::Solution(SystemState *value_states, int value_count_of_states) : states(value_states), count_of_states(value_count_of_states) {};

/* Solver */

Solver::Solver(std::string value_directory_charts_data) : directory_charts_data(value_directory_charts_data) {};

void Solver::set_file_name_to_save_charts_data(std::string file_name) { file_name_to_save_charts_data=file_name; };

std::string Solver::get_file_name_to_save_charts_data() { return file_name_to_save_charts_data; };

/* SolverDiscrete */

SolverDiscrete::SolverDiscrete(std::string value_directory_charts_data) : Solver(value_directory_charts_data) {};

SystemState SolverDiscrete::step(Model &model, SystemState *required_states, double current_t, double h) {

    return model.f(current_t, required_states[0]);

};

Solution SolverDiscrete::solve(Model &model, double t_start, double t_end, double h) {

    int count_of_points = abs(t_end - t_start) / abs(h) + 1;
    int n;

    double current_t  = t_start;

    SystemState *states = new SystemState[count_of_points];

    std::ofstream out_file(directory_charts_data + "/" + file_name_to_save_charts_data);


    states[0] = model.get_starting_condition();

    for (n=0; n<count_of_points-1; n++) { 
        
        states[n+1] = step(model, states+n, current_t, h);    
        current_t += h;

    }

    for (n=0; n<count_of_points; n++) { out_file << t_start+h*n << " " << states[n]; }

    return Solution(states, count_of_points);

};

/* SolverMultistep */

SolverMultistep::SolverMultistep(std::string value_directory_charts_data) : Solver(value_directory_charts_data) {};

/* RK2 */

SolverRK2::SolverRK2(std::string value_directory_charts_data) : Solver(value_directory_charts_data) {};

SystemState SolverRK2::step(Model &model, SystemState *required_states, double current_t, double h) {
  
    SystemState k1, k2;
    SystemState current_state = required_states[0];

    k1 = h*model.f(current_t, current_state);
    k2 = h*model.f(current_t + 0.5, current_state + 0.5*k1);

    return (current_state + k2);

};

Solution SolverRK2::solve(Model &model, double t_start, double t_end, double h) {

    int count_of_points = abs(t_end - t_start) / abs(h) + 1;
    int n;

    double current_t  = t_start;

    SystemState *states = new SystemState[count_of_points];

    std::ofstream out_file(directory_charts_data + "/" + file_name_to_save_charts_data);


    states[0] = model.get_starting_condition();

    for (n=0; n<count_of_points-1; n++) {

        states[n+1] = step(model, states+n, current_t, h);

        current_t += h;

    }

    for (n=0; n<count_of_points; n++) { out_file << t_start+h*n << " " << states[n]; }

    return Solution(states, count_of_points);

};

/* SolverAdamsBushforte */

SolverAdamsBushforte::SolverAdamsBushforte(std::string value_directory_charts_data) : SolverMultistep(value_directory_charts_data) {};

void SolverAdamsBushforte::find_first_steps(Model &model, SystemState *states, double t_start, double h) {

    int n;

    SolverRK2 solver_rk2(directory_charts_data);

    states[0] = model.get_starting_condition();
    for (n=0; n<3; n++) states[n+1] = solver_rk2.step(model, states+n, t_start + h*n, h);

};

SystemState SolverAdamsBushforte::step(Model &model, SystemState *required_states, double current_t, double h) {

    SystemState f_current, f_prev, f_prev_prev, f_prev_prev_prev;
    SystemState new_state;

    f_current = model.f(current_t, required_states[0]);
    f_prev = model.f(current_t-h, (required_states-1)[0]);
    f_prev_prev = model.f(current_t-h*2, (required_states-2)[0]);
    f_prev_prev_prev = model.f(current_t-h*3, (required_states-3)[0]);

    new_state = required_states[0] + (h/24)*(55*f_current - 59*f_prev + 37*f_prev_prev - 9*f_prev_prev_prev);

    return new_state;


};

Solution SolverAdamsBushforte::solve(Model &model, double t_start, double t_end, double h) {

    int count_of_points = abs(t_end - t_start) / abs(h) + 1;
    int n;

    double current_t  = t_start;

    SystemState *states = new SystemState[count_of_points];

    std::ofstream out_file(directory_charts_data + "/" + file_name_to_save_charts_data);


    find_first_steps(model, states, t_start, h);

    for (n=3; n<count_of_points-1; n++) {

        states[n+1] = step(model, states+n, current_t, h);

        current_t += h;

    }

    for (n=0; n<count_of_points; n++) { out_file << t_start+h*n << " " << states[n]; }

    return Solution(states, count_of_points);


}

/* SolverAdamsMoultone */

SolverAdamsMoultone::SolverAdamsMoultone(std::string value_directory_charts_data) : SolverMultistep(value_directory_charts_data) {};

void SolverAdamsMoultone::find_first_steps(Model &model, SystemState *states, double t_start, double h) {

    int n;

    SolverRK2 solver_rk2(directory_charts_data);

    states[0] = model.get_starting_condition();
    states[1] = solver_rk2.step(model, states, t_start, h);

};

SystemState SolverAdamsMoultone::step(Model &model, SystemState *required_states, double current_t, double h) {

    SystemState f_current, f_prev, f_next;
    SystemState p;
    SystemState new_state;

    SolverRK2 solver_rk2(directory_charts_data);

    p = solver_rk2.step(model, required_states, current_t, h);

    f_current = model.f(current_t, required_states[0]);
    f_prev = model.f(current_t - h, (required_states-1)[0]);
    f_next = model.f(current_t+h, p);

    new_state = required_states[0] + (h/12)*(5*f_next + 8*f_current - f_prev);

    return new_state;

};

Solution SolverAdamsMoultone::solve(Model &model, double t_start, double t_end, double h) {

    int count_of_points = abs(t_end - t_start) / abs(h) + 1;
    int n;

    double current_t  = t_start;

    SystemState *states = new SystemState[count_of_points];

    std::ofstream out_file(directory_charts_data + "/" + file_name_to_save_charts_data);


    find_first_steps(model, states, t_start, h);

    for (n=1; n<count_of_points-1; n++) {

        states[n+1] = step(model, states+n, current_t, h);

        current_t += h;

    }

    for (n=0; n<count_of_points; n++) { out_file << t_start+h*n << " " << states[n]; }

    return Solution(states, count_of_points);

};