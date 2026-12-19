#include <fstream>

struct SystemState {
    
    double u;
    double v;

    SystemState();

    SystemState(double value_u, double value_v);

};

SystemState operator+(const SystemState &state_first, const SystemState &state_second);

SystemState operator-(const SystemState &state_first, const SystemState &state_second);

SystemState operator*(double value, const SystemState &state);

std::ostream& operator<<(std::ostream &out, SystemState &s);

class Model {

protected:

    SystemState starting_condition;

public:

    SystemState get_starting_condition();

    void set_starting_condition(SystemState new_value_starting_condition);

    virtual SystemState f(double t, SystemState state) = 0;

};

class ModelLotkeVolterraBasic: public Model {

protected:

    double gamma;

public:

    ModelLotkeVolterraBasic();

    double get_gamma();

    void set_gamma(double new_value_gamma);

    SystemState f(double t, SystemState state) override;

};

class ModelLotkeVolterraCompetition: public Model {

protected:

    double alpha;
    double beta;
    double gamma;

public:

    double get_alpha();
    double get_beta();
    double get_gamma();

    void set_alpha(double new_value_alpha);
    void set_beta(double new_value_beta);
    void set_gamma(double new_value_gamma);

    SystemState f(double t, SystemState state) override;

};

class ModelGauseCompetition: public Model {

protected:

    double alpha;
    double beta;
    double gamma;

public:

    double get_alpha();
    double get_beta();
    double get_gamma();

    void set_alpha(double new_value_alpha);
    void set_beta(double new_value_beta);
    void set_gamma(double new_value_gamma);

    SystemState f(double t, SystemState state) override;

};

class ModelFibonacci {};

class ModelNicholsonBailey {};
