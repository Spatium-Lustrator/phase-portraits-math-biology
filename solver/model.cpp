#include <cmath>

#include "model.hpp"
// #include "error/error.hpp"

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

/* ModelLotkiVolterraBasic */

ModelLotkiVolterraBasic::ModelLotkiVolterraBasic() : gamma(0.2) {};

ModelLotkiVolterraBasic::ModelLotkiVolterraBasic(double value_gamma) : gamma(value_gamma) {

    if (value_gamma <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraBasic", "gamma", value_gamma, 0);

}; 

double ModelLotkiVolterraBasic::get_gamma() { return gamma; };

void ModelLotkiVolterraBasic::set_gamma(double new_value_gamma) { 
    
    if (new_value_gamma <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraBasic", "gamma", new_value_gamma, 0);

    gamma = new_value_gamma; 

};

SystemState ModelLotkiVolterraBasic::f(double t, SystemState state) {

    double u_new = state.u*(1 - state.v);
    double v_new = gamma*(state.v)*(state.u - 1);

    SystemState new_state(u_new, v_new);

    return new_state;

};

/* ModelLotkiVolterraCompetition */

ModelLotkiVolterraCompetition::ModelLotkiVolterraCompetition(): alpha(0.2), beta(0.2), gamma(0.2) {};

ModelLotkiVolterraCompetition::ModelLotkiVolterraCompetition(double value_alpha, double value_beta, double value_gamma) : alpha(value_alpha), beta(value_beta), gamma(value_gamma) {

    if (value_alpha <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraCompetition", "alpha", value_alpha, 0);
    
    if (value_beta <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraCompetition", "beta", value_beta, 0);
    
    if (value_gamma <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraCompetition", "gamma", value_gamma, 0);

};

double ModelLotkiVolterraCompetition::get_alpha() { return alpha; };

double ModelLotkiVolterraCompetition::get_beta() { return beta; };

double ModelLotkiVolterraCompetition::get_gamma() { return gamma; };


void ModelLotkiVolterraCompetition::set_alpha(double new_value_alpha) { 
    
    if (new_value_alpha <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraCompetition", "alpha", new_value_alpha, 0);

    alpha = new_value_alpha; 

};

void ModelLotkiVolterraCompetition::set_beta(double new_value_beta) { 
    
    if (new_value_beta <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraCompetition", "beta", new_value_beta, 0);
    beta = new_value_beta; 

};

void ModelLotkiVolterraCompetition::set_gamma(double new_value_gamma) { 
    
    if (new_value_gamma <= 0) throw ErrorModelInvalidParameter("ModelLotkiVolterraCompetition", "gamma", new_value_gamma, 0);
    gamma = new_value_gamma; 

};


SystemState ModelLotkiVolterraCompetition::f(double t, SystemState state) {

    double u_new = state.u*(1 - alpha*(state.u) - state.v);
    double v_new = (state.v)*(-gamma - beta*state.v + state.u);

    SystemState new_state(u_new, v_new);

    return new_state;

};

/* ModelGauseCompetition */

ModelGauseCompetition::ModelGauseCompetition() : alpha(0.2), beta(0.2), gamma(0.2) {};

ModelGauseCompetition::ModelGauseCompetition(double value_alpha, double value_beta, double value_gamma) : alpha(value_alpha), beta(value_beta), gamma(value_gamma) {

    if (value_alpha <= 0) throw ErrorModelInvalidParameter("ModelGauseCompetition", "alpha", value_alpha, 0);
    
    if (value_beta <= 0) throw ErrorModelInvalidParameter("ModelGauseCompetition", "beta", value_beta, 0);
    
    if (value_gamma <= 0) throw ErrorModelInvalidParameter("ModelGauseCompetition", "gamma", value_gamma, 0);

};

double ModelGauseCompetition::get_alpha() { return alpha; };

double ModelGauseCompetition::get_beta() { return beta; };

double ModelGauseCompetition::get_gamma() { return gamma; };


void ModelGauseCompetition::set_alpha(double new_value_alpha) { 
    
    if (new_value_alpha <= 0) throw ErrorModelInvalidParameter("ModelGauseCompetition", "alpha", new_value_alpha, 0);
    alpha = new_value_alpha; 

};

void ModelGauseCompetition::set_beta(double new_value_beta) { 
    
    if (new_value_beta <= 0) throw ErrorModelInvalidParameter("ModelGauseCompetition", "beta", new_value_beta, 0);
    beta = new_value_beta; 

};

void ModelGauseCompetition::set_gamma(double new_value_gamma) { 
    
    if (new_value_gamma <= 0) throw ErrorModelInvalidParameter("ModelGauseCompetition", "gamma", new_value_gamma, 0);
    gamma = new_value_gamma; 

};


SystemState ModelGauseCompetition::f(double t, SystemState state) {

    double u_new = state.u*(1 - alpha*(state.u) - state.v);
    double v_new = (state.v)*(gamma - beta*state.v - state.u);

    SystemState new_state(u_new, v_new);

    return new_state;

};

/* ModelFibonacci */

ModelFibonacci::ModelFibonacci() {};

SystemState ModelFibonacci::f(double t, SystemState state) {

    SystemState new_state(state.v, state.u + state.v);

    return new_state;

};

/* ModelNicholsonBailey */

// alpha > 0, r > 1 !!!!!

ModelNicholsonBailey::ModelNicholsonBailey() : alpha(0.2), r(1.2) {};

ModelNicholsonBailey::ModelNicholsonBailey(double value_alpha, double value_r) : alpha(value_alpha), r(value_r) {

    if (value_alpha <= 0) throw ErrorModelInvalidParameter("ModelNicholsonBailey", "alpha", value_alpha, 0);

    if (value_r <= 1) throw ErrorModelInvalidParameter("ModelNicholsonBailey", "r", value_r, 1);

};

void ModelNicholsonBailey::set_alpha(double new_value_alpha) { 
    
    if (new_value_alpha <= 0) throw ErrorModelInvalidParameter("ModelNicholsonBailey", "alpha", new_value_alpha, 0);
    alpha = new_value_alpha; };

void ModelNicholsonBailey::set_r(double new_value_r) {
    
    if (new_value_r <= 1) throw ErrorModelInvalidParameter("ModelNicholsonBailey", "r", new_value_r, 1);
    r = new_value_r; 

};


double ModelNicholsonBailey::get_alpha() { return alpha; };

double ModelNicholsonBailey::get_r() { return r; };

SystemState ModelNicholsonBailey::f(double t, SystemState state) {

    SystemState new_state(r*state.u*exp(-alpha*state.v), state.u*(1 - exp(-alpha*state.v)));

    return new_state;

};