#include <fstream>
#include <solver/model.hpp>

struct Solution {

    SystemState *states;

    int count_of_states;

    Solution(SystemState *value_states, int value_count_of_states);

};

class Solver {

protected:

    std::string directory_charts_data;
    std::string file_name_to_save_charts_data;

    // virtual SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t, double h) = 0;

    virtual SystemState step(Model &model, SystemState *required_states, double current_t, double h) = 0;

public:

    Solver(std::string value_directory_charts_data);

    // ~Solver();

    std::string get_file_name_to_save_charts_data();

    void set_file_name_to_save_charts_data(std::string file_name);

    virtual Solution solve(Model &model, double t_start, double t_end, double h) = 0;

};

class SolverDiscrete: public Solver {

protected:

    SystemState step(Model &model, SystemState *required_states, double current_t, double h) override;

public:

    SolverDiscrete(std::string value_directory_charts_data);

    Solution solve(Model &model, double t_start, double t_end, double h) override;

};

class SolverMultistep: public Solver {

protected:

    // SystemState step(Model &model, SystemState current_state, double current_t, double h) override;

    virtual void find_first_steps(Model &model, SystemState *states, double t_start, double h) = 0;

public:

    SolverMultistep(std::string value_directory_charts_data);

};


class SolverRK2: public Solver {

protected:

    // SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t, double h) override;

    SystemState step(Model &model, SystemState *required_states, double current_t, double h) override;

public:

    SolverRK2(std::string value_directory_charts_data);

    SolverRK2();

    Solution solve(Model &model, double t_start, double t_end, double h) override;

    friend class SolverAdamsBushforte;
    friend class SolverAdamsMoultone;

};

class SolverAdamsBushforte: public SolverMultistep {

protected:

    //SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t,double h) override;

    void find_first_steps(Model &model, SystemState *states, double t_start, double h) override;
    
    SystemState step(Model &model, SystemState *required_states, double current_t, double h) override;


public:

    SolverAdamsBushforte(std::string value_directory_charts_data);

    Solution solve(Model &model, double t_start, double t_end, double h) override;

};

class SolverAdamsMoultone: public SolverMultistep {

protected:

    // SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t, double h) override;
    void find_first_steps(Model &model, SystemState *states, double t_start, double h) override;

    SystemState step(Model &model, SystemState *required_states, double current_t,double h) override;

public:

    SolverAdamsMoultone(std::string value_directory_charts_data);

    Solution solve(Model &model, double t_start, double t_end, double h) override;

};

// class SolverCubicSpline: public Solver {

// protected:

//     SystemState step(Model &model, SystemState current_state, double current_t, double h) override;


// public:

//     Solution solve(Model &model, double t_start, double t_end, double h) override;

// };