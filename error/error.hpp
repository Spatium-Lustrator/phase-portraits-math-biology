#include <string>
#include <fstream>
#include <typeinfo>

class Error: std::exception {

protected:

    std::string message;

public:

    Error();

};

class ErrorModel: public Error {

protected:

    const char *name_model;

public:

    ErrorModel();

    ErrorModel(const char *value_name_model);

};

class ErrorModelInvalidParameter: public ErrorModel {

protected:

    const char *name_parameter;

    double value_passed;

    double correct_bottom_edge;

public:

    ErrorModelInvalidParameter();

    ErrorModelInvalidParameter(const char *value_name_model, const char *value_name_parameter, double value_value_passed, double value_correct_bottom_edge);

    const char* what() const noexcept override;

};

class ErrorSolver: protected Error {

protected:

    // const char *

};

class ErrorPresenter: protected Error {

};

class ErrorSimulation: protected Error {

};

class ErrorSimulationTooManyObjects: protected ErrorSimulation {

};