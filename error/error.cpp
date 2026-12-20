#include "error.hpp"

/* Error */

Error::Error() : message("Some exception idk") {};

// Error::Error() {};

const char* Error::what() const noexcept { return message.c_str(); };

/* ErrorModel */

ErrorModel::ErrorModel() : name_model("Unknown") {};

ErrorModel::ErrorModel(const char *value_name_model) : name_model(value_name_model) {};

const char* ErrorModel::what() const noexcept {

    return message.c_str();

}

/* ErrorModelInvalidParameter */

ErrorModelInvalidParameter::ErrorModelInvalidParameter() : name_parameter("Unknown") {};

ErrorModelInvalidParameter::ErrorModelInvalidParameter(const char *value_name_model, const char *value_name_parameter, double value_value_passed, double value_correct_bottom_edge) : ErrorModel(value_name_model), name_parameter(value_name_parameter), value_passed(value_value_passed), correct_bottom_edge(value_correct_bottom_edge) {

    message = "Error with passed parameter in class " + std::string(name_model) + ". Parameter name: " + name_parameter  + ", passed value: " + std::to_string(value_passed) + ", but it must be > " + std::to_string(correct_bottom_edge);

};

// const char* ErrorModelInvalidParameter::what() const noexcept {

//     return message.c_str();

// };

/* ErrorPresenterNoParameter */

ErrorPresenterNoParameter::ErrorPresenterNoParameter() {

    message = "Pleeeeeaaaaase make sure you filled all required textboxes for this model";

}