#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <string>
#include <unordered_map>

enum AngleMode { RAD, DEG };
enum OutputMode { DEC, HEX, BIN, OCT };
enum ComplexFormat { RECT, POLAR };

class Environment {
public:
    Environment();

    // Variables
    void setVariable(const std::string& name, double value);
    bool getVariable(const std::string& name, double& value) const;
    bool isConstant(const std::string& name) const;

    // Angle mode
    AngleMode getAngleMode() const { return angleMode; }
    void setAngleMode(AngleMode mode) { angleMode = mode; }
    void toggleAngleMode();

    // Output base
    OutputMode getOutputMode() const { return outputMode; }
    void setOutputMode(OutputMode mode) { outputMode = mode; }

    // Complex mode
    bool getComplexMode() const { return complexMode; }
    void setComplexMode(bool mode) { complexMode = mode; }

    // Complex output format
    ComplexFormat getComplexFormat() const { return complexFormat; }
    void setComplexFormat(ComplexFormat fmt) { complexFormat = fmt; }

private:
    std::unordered_map<std::string, double> variables;
    std::unordered_map<std::string, double> constants;
    AngleMode angleMode;
    OutputMode outputMode;
    bool complexMode;
    ComplexFormat complexFormat;
};

#endif