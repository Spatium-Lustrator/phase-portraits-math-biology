#include "model.hpp"

/* SystemState */

SystemState::SystemState() : u(0.0), v(0.0) {};

SystemState::SystemState(double value_u, double value_v) : u(value_u), v(value_v) {};

SystemState operator+(const SystemState &state_first, const SystemState &state_second) {

    return SystemState(state_first.u + state_second.u, state_first.v + state_second.v);

};

SystemState operator-(const SystemState &state_first, const SystemState &state_second) {

    return SystemState(state_first.u - state_second.u, state_first.v - state_second.v);

};

SystemState operator*(double value, const SystemState &state) {

    return SystemState(state.u*value, state.v*value);

};

std::ostream& operator<<(std::ostream &out, SystemState &s) {

    out << s.u << " " << s.v << std::endl;

    return out;

};

/* Model */

SystemState Model::get_starting_condition() { return starting_condition; };

void Model::set_starting_condition(SystemState new_value_starting_condition) { starting_condition = new_value_starting_condition; };

/* ModelLotkeVolterraBasic */

ModelLotkeVolterraBasic::ModelLotkeVolterraBasic() : gamma(0.0) {};

double ModelLotkeVolterraBasic::get_gamma() { return gamma; };

void ModelLotkeVolterraBasic::set_gamma(double new_value_gamma) { gamma = new_value_gamma; };

SystemState ModelLotkeVolterraBasic::f(double t, SystemState state) {

    double u_new = state.u*(1 - state.v);
    double v_new = gamma*(state.v)*(state.u - 1);

    SystemState new_state(u_new, v_new);

    return new_state;

};

/* ModelLotkeVolterraCompetition */

double ModelLotkeVolterraCompetition::get_alpha() { return alpha; };

double ModelLotkeVolterraCompetition::get_beta() { return beta; };

double ModelLotkeVolterraCompetition::get_gamma() { return gamma; };


void ModelLotkeVolterraCompetition::set_alpha(double new_value_alpha) { alpha = new_value_alpha; };

void ModelLotkeVolterraCompetition::set_beta(double new_value_beta) { beta = new_value_beta; };

void ModelLotkeVolterraCompetition::set_gamma(double new_value_gamma) { gamma = new_value_gamma; };


SystemState ModelLotkeVolterraCompetition::f(double t, SystemState state) {

    double u_new = state.u*(1 - alpha*(state.u) - state.v);
    double v_new = (state.v)*(-gamma - beta*state.v + state.u);

    SystemState new_state(u_new, v_new);

    return new_state;

};

/* ModelGauseCompetition */

double ModelGauseCompetition::get_alpha() { return alpha; };

double ModelGauseCompetition::get_beta() { return beta; };

double ModelGauseCompetition::get_gamma() { return gamma; };


void ModelGauseCompetition::set_alpha(double new_value_alpha) { alpha = new_value_alpha; };

void ModelGauseCompetition::set_beta(double new_value_beta) { beta = new_value_beta; };

void ModelGauseCompetition::set_gamma(double new_value_gamma) { gamma = new_value_gamma; };


SystemState ModelGauseCompetition::f(double t, SystemState state) {

    double u_new = state.u*(1 - alpha*(state.u) - state.v);
    double v_new = (state.v)*(gamma - beta*state.v - state.u);

    SystemState new_state(u_new, v_new);

    return new_state;

};

