#include <string>
#include <fstream>

class Error: std::exception {

protected:

    std::string message;

public:

    Error();

    const char* what() const noexcept override;

};

class ErrorModel: public Error {

protected:

    const char *name_model;

public:

    ErrorModel();

    ErrorModel(const char *value_name_model);

    const char* what() const noexcept override;

};

class ErrorModelInvalidParameter: public ErrorModel {

protected:

    const char *name_parameter;

    double value_passed;

    double correct_bottom_edge;

public:

    ErrorModelInvalidParameter();

    ErrorModelInvalidParameter(const char *value_name_model, const char *value_name_parameter, double value_value_passed, double value_correct_bottom_edge);

    // const char* what() const noexcept override;

};

// class ErrorSolver: protected Error {

// protected:

//     // const char *

// };

// class ErrorPresenter: public Error {

// public:

//     // const char* what() const noexcept override;

// };

class ErrorPresenterNoParameter: public Error {

public:

    ErrorPresenterNoParameter();

};

// class ErrorSimulation: protected Error {

// };

// class ErrorSimulationTooManyObjects: protected ErrorSimulation {

// };