#include <fstream>
#include <model.hpp>

class Solver {

protected:

    std::string directory_charts_data;
    std::string file_name_to_save_charts_data;

    // virtual SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t, double h) = 0;

    virtual SystemState step(Model &model, SystemState current_state, double current_t, double h) = 0;

public:

    Solver(std::string value_directory_charts_data);

    // ~Solver();

    std::string get_file_name_to_save_charts_data();

    void set_file_name_to_save_charts_data(std::string file_name);

    virtual void solve(Model &model, double t_start, double t_end, double h);

};

class SolverMultistep: Solver {

protected:

    void find_first_steps(Model model, double t_start, double h);

public:


};


class SolverRK2: protected Solver {

protected:

    // SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t, double h) override;

    SystemState step(Model &model, SystemState current_state, double current_t, double h) override;

public:

    SolverRK2(std::string value_directory_charts_data);

    void solve(Model &model, double t_start, double t_end, double h) override;

};

class SolverAdamsBushforte: protected SolverMultistep, protected SolverRK2 {

protected:

    //SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t,double h) override;

    SystemState step(Model &model, SystemState current_state, double current_t,double h) override;

public:

    void solve(Model &model, double t_start, double t_end, double h) override;

};

class SolverAdamsMoultone: protected SolverMultistep, protected SolverRK2{

protected:

    // SystemState step(SystemState (*f)(double t, SystemState state), SystemState current_state, double current_t, double h) override;
    SystemState step(Model &model, SystemState current_state, double current_t,double h) override;

public:

    void solve(Model &model, double t_start, double t_end, double h) override;

};

class SolverCubicSpline: protected Solver {


public:

    void solve(Model &model, double t_start, double t_end, double h) override;

};