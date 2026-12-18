struct SystemState {
    
    double u;
    double v;

    SystemState();

    SystemState(double value_u, double value_v);

    SystemState operator*(double value);

    SystemState operator+(SystemState &other);

};

class Model {

protected:

    SystemState starting_condition;

public:

    SystemState get_starting_condition();

    void set_starting_condition(SystemState new_value_starting_condition);

    virtual SystemState f(SystemState state) = 0;

};

class ModelLotkeVolterraBasic: protected Model {

protected:

    double gamma;

public:

    double get_gamma();

    void set_gamma(double new_value_gamma);

    SystemState f(SystemState state) override;

};

class ModelLotkeVolterraCompetition: protected Model {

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

    SystemState f(SystemState state) override;

};

class GauseCompetition: protected Model {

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

    SystemState f(SystemState state) override;

};