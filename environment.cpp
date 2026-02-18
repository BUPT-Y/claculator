#include "environment.h"
#include <cmath>

Environment::Environment()
    : angleMode(RAD), outputMode(DEC), complexMode(false), complexFormat(RECT) {
    constants["pi"] = std::acos(-1.0);
    constants["e"] = std::exp(1.0);
}

void Environment::setVariable(const std::string& name, double value) {
    variables[name] = value;
}

bool Environment::getVariable(const std::string& name, double& value) const {
    auto it = variables.find(name);
    if (it != variables.end()) {
        value = it->second;
        return true;
    }
    auto cit = constants.find(name);
    if (cit != constants.end()) {
        value = cit->second;
        return true;
    }
    return false;
}

bool Environment::isConstant(const std::string& name) const {
    return constants.find(name) != constants.end();
}

void Environment::toggleAngleMode() {
    angleMode = (angleMode == RAD) ? DEG : RAD;
}