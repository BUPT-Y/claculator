#include "calculator.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <random>
#include <iomanip>
#include <ctime>
#include <complex>

// 辅助函数：格式化实数（支持十进制、十六进制、二进制、八进制）
static std::string format_number(double val, OutputMode mode) {
    const double eps = 1e-12;
    if (std::abs(val - std::round(val)) < eps) {
        long long ival = static_cast<long long>(std::llround(val));
        switch (mode) {
        case HEX: {
            std::ostringstream oss;
            oss << "0x" << std::hex << ival;
            return oss.str();
        }
        case BIN: {
            if (ival == 0) return "0b0";
            std::string s;
            unsigned long long u = static_cast<unsigned long long>(ival);
            while (u) {
                s = (u & 1 ? "1" : "0") + s;
                u >>= 1;
            }
            return "0b" + s;
        }
        case OCT: {
            std::ostringstream oss;
            oss << std::oct << "0" << ival;
            return oss.str();
        }
        case DEC:
        default:
            break;
        }
    }
    std::ostringstream oss;
    oss << val;
    return oss.str();
}

// 角度转换辅助函数
static double deg2rad(double deg) {
    return deg * std::acos(-1.0) / 180.0;
}

static double rad2deg(double rad) {
    return rad * 180.0 / std::acos(-1.0);
}

// 格式化复数（根据当前模式）
std::string Calculator::format_complex(const Complex& z) const {
    const double eps = 1e-12;
    if (!env.getComplexMode()) {
        // 实数模式：如果虚部为零，显示为实数；否则出错（正常情况下不应发生）
        if (std::abs(z.imag()) < eps) {
            double real = z.real();
            return format_number(real, env.getOutputMode());
        }
        else {
            // 回退到直角坐标显示
            std::ostringstream oss;
            oss << z;
            return oss.str();
        }
    }
    else {
        // 复数模式
        if (env.getComplexFormat() == RECT) {
            std::ostringstream oss;
            oss << z;
            return oss.str();
        }
        else { // 极坐标
            double r = std::abs(z);
            double theta = std::arg(z);
            if (env.getAngleMode() == DEG) {
                theta = rad2deg(theta);
            }
            std::ostringstream oss;
            oss << r << "<" << theta;
            return oss.str();
        }
    }
}

Calculator::Calculator() : seeded(false), lastResult(0, 0) {
    // 初始化函数映射（复数版本）
    functions["sin"] = [](const Complex& x) { return std::sin(x); };
    functions["cos"] = [](const Complex& x) { return std::cos(x); };
    functions["tan"] = [](const Complex& x) { return std::tan(x); };
    functions["asin"] = [](const Complex& x) { return std::asin(x); };
    functions["acos"] = [](const Complex& x) { return std::acos(x); };
    functions["atan"] = [](const Complex& x) { return std::atan(x); };
    functions["sinh"] = [](const Complex& x) { return std::sinh(x); };
    functions["cosh"] = [](const Complex& x) { return std::cosh(x); };
    functions["tanh"] = [](const Complex& x) { return std::tanh(x); };
    functions["asinh"] = [](const Complex& x) { return std::asinh(x); };
    functions["acosh"] = [](const Complex& x) { return std::acosh(x); };
    functions["atanh"] = [](const Complex& x) { return std::atanh(x); };
    functions["log"] = [](const Complex& x) { return std::log(x); };
    functions["ln"] = [](const Complex& x) { return std::log(x); };
    functions["log10"] = [](const Complex& x) { return std::log10(x); };
    functions["sqrt"] = [](const Complex& x) { return std::sqrt(x); };
    functions["abs"] = [](const Complex& x) { return std::abs(x); }; // 返回实数
    functions["exp"] = [](const Complex& x) { return std::exp(x); };

    // 仅实数的函数
    functions["floor"] = [](const Complex& x) {
        if (std::abs(x.imag()) > 1e-12) throw std::runtime_error("floor of complex number undefined");
        return Complex(std::floor(x.real()), 0);
        };
    functions["ceil"] = [](const Complex& x) {
        if (std::abs(x.imag()) > 1e-12) throw std::runtime_error("ceil of complex number undefined");
        return Complex(std::ceil(x.real()), 0);
        };
    functions["round"] = [](const Complex& x) {
        if (std::abs(x.imag()) > 1e-12) throw std::runtime_error("round of complex number undefined");
        return Complex(std::round(x.real()), 0);
        };
    // rand() 在 apply_function 中特殊处理
}

bool Calculator::processLine(const std::string& line, std::ostream& out) {
    std::string trimmed = line;
    size_t start = trimmed.find_first_not_of(" \t");
    if (start == std::string::npos) return false;
    trimmed = trimmed.substr(start);
    if (trimmed.empty()) return false;

    // 处理命令
    if (trimmed == "history") {
        for (size_t i = 0; i < history.size(); ++i) {
            const auto& entry = history.getEntry(i);
            out << i + 1 << ": " << entry.input;
            if (entry.hasResult) {
                out << " = " << format_complex(entry.resultValue);
            }
            out << std::endl;
        }
        return false;
    }
    if (trimmed == "mode") {
        out << "Angle mode: " << (env.getAngleMode() == RAD ? "rad" : "deg") << std::endl;
        return false;
    }
    if (trimmed == "mode rad") {
        env.setAngleMode(RAD);
        out << "Angle mode set to radians." << std::endl;
        return false;
    }
    if (trimmed == "mode deg") {
        env.setAngleMode(DEG);
        out << "Angle mode set to degrees." << std::endl;
        return false;
    }
    if (trimmed == "base") {
        out << "Output base: ";
        switch (env.getOutputMode()) {
        case DEC: out << "decimal"; break;
        case HEX: out << "hexadecimal"; break;
        case BIN: out << "binary"; break;
        case OCT: out << "octal"; break;
        }
        out << std::endl;
        return false;
    }
    if (trimmed.rfind("base ", 0) == 0) {
        std::string modeStr = trimmed.substr(5);
        if (modeStr == "dec") {
            env.setOutputMode(DEC);
            out << "Output set to decimal." << std::endl;
        }
        else if (modeStr == "hex") {
            env.setOutputMode(HEX);
            out << "Output set to hexadecimal." << std::endl;
        }
        else if (modeStr == "bin") {
            env.setOutputMode(BIN);
            out << "Output set to binary." << std::endl;
        }
        else if (modeStr == "oct") {
            env.setOutputMode(OCT);
            out << "Output set to octal." << std::endl;
        }
        else {
            out << "Unknown base. Use: dec, hex, bin, oct." << std::endl;
        }
        return false;
    }
    if (trimmed == "complex") {
        out << "Complex mode is " << (env.getComplexMode() ? "on" : "off") << std::endl;
        return false;
    }
    if (trimmed == "complex on") {
        env.setComplexMode(true);
        out << "Complex mode enabled." << std::endl;
        return false;
    }
    if (trimmed == "complex off") {
        env.setComplexMode(false);
        out << "Complex mode disabled." << std::endl;
        return false;
    }
    if (trimmed == "format") {
        out << "Complex output format: " << (env.getComplexFormat() == RECT ? "rect" : "polar") << std::endl;
        return false;
    }
    if (trimmed == "format rect") {
        env.setComplexFormat(RECT);
        out << "Complex output set to rectangular (a+bi)." << std::endl;
        return false;
    }
    if (trimmed == "format polar") {
        env.setComplexFormat(POLAR);
        out << "Complex output set to polar (r<theta)." << std::endl;
        return false;
    }
    if (trimmed.rfind("seed", 0) == 0) {
        std::istringstream iss(trimmed);
        std::string cmd;
        double s;
        iss >> cmd >> s;
        if (!iss.fail()) {
            std::srand(static_cast<unsigned>(s));
            seeded = true;
            out << "Random seed set." << std::endl;
        }
        else {
            out << "Usage: seed <number>" << std::endl;
        }
        return false;
    }
    if (trimmed[0] == '!' && trimmed.size() > 1) {
        int idx = std::stoi(trimmed.substr(1));
        std::string replay_line;
        if (history.replay(idx, replay_line)) {
            out << "Replaying: " << replay_line << std::endl;
            return processLine(replay_line, out);
        }
        else {
            out << "Invalid history index." << std::endl;
            return false;
        }
    }

    // 赋值语句: 标识符 = 表达式
    tokenizer = std::make_unique<Tokenizer>(trimmed);
    Token first = tokenizer->peek_token();
    if (first.type == Tokenizer::TOK_IDENTIFIER) {
        tokenizer->get_next_token();
        Token after = tokenizer->peek_token();
        if (after.type == Tokenizer::TOK_EQUAL) {
            // 禁止给 ans 赋值
            if (first.ident == "ans" || first.ident == "Ans") {
                throw std::runtime_error("Ans is read-only and cannot be assigned");
            }
            tokenizer->get_next_token(); // 消耗 '='
            Complex val = parse_expression();
            Token end = tokenizer->get_next_token();
            if (end.type != Tokenizer::TOK_END)
                throw std::runtime_error("Extra characters after assignment");

            // 实数模式下值必须为实数
            if (!env.getComplexMode() && std::abs(val.imag()) > 1e-12)
                throw std::runtime_error("Cannot assign complex number to variable in real mode");

            env.setVariable(first.ident, val.real()); // 存储为实数
            history.add(trimmed);
            return false;
        }
        else {
            // 不是赋值，重新解析
            tokenizer = std::make_unique<Tokenizer>(trimmed);
        }
    }

    // 表达式求值
    Complex result = parse_expression();
    Token last = tokenizer->get_next_token();
    if (last.type != Tokenizer::TOK_END)
        throw std::runtime_error("Extra characters after expression");

    // 实数模式下结果必须为实数
    if (!env.getComplexMode() && std::abs(result.imag()) > 1e-12)
        throw std::runtime_error("Result is complex, but complex mode is off");

    out << "= " << format_complex(result) << std::endl;
    history.add(trimmed, result);
    lastResult = result; // 更新 ans
    return true;
}

// 解析表达式：加减法
Calculator::Complex Calculator::parse_expression() {
    Complex left = parse_term();
    while (true) {
        Token tok = tokenizer->peek_token();
        if (tok.type == Tokenizer::TOK_OPERATOR && (tok.op == "+" || tok.op == "-")) {
            tokenizer->get_next_token();
            if (tok.op == "+")
                left += parse_term();
            else
                left -= parse_term();
        }
        else break;
    }
    return left;
}

// 解析项：乘除法
Calculator::Complex Calculator::parse_term() {
    Complex left = parse_factor();
    while (true) {
        Token tok = tokenizer->peek_token();
        if (tok.type == Tokenizer::TOK_OPERATOR && (tok.op == "*" || tok.op == "/")) {
            tokenizer->get_next_token();
            if (tok.op == "*")
                left *= parse_factor();
            else {
                Complex right = parse_factor();
                if (std::abs(right) == 0.0) throw std::runtime_error("Division by zero");
                left /= right;
            }
        }
        else break;
    }
    return left;
}

// 解析因子：幂和阶乘
Calculator::Complex Calculator::parse_factor() {
    Complex left = parse_power();
    while (true) {
        Token tok = tokenizer->peek_token();
        if (tok.type == Tokenizer::TOK_OPERATOR && tok.op == "!") {
            tokenizer->get_next_token();
            // 阶乘只允许非负实数整数
            if (std::abs(left.imag()) > 1e-12 || left.real() < 0 || std::floor(left.real()) != left.real())
                throw std::runtime_error("Factorial requires a non-negative real integer");
            double n = left.real();
            left = std::tgamma(n + 1); // 返回实数，但存储为复数
        }
        else break;
    }
    return left;
}

// 解析幂：^ (右结合)
Calculator::Complex Calculator::parse_power() {
    Complex left = parse_base();
    Token tok = tokenizer->peek_token();
    if (tok.type == Tokenizer::TOK_OPERATOR && tok.op == "^") {
        tokenizer->get_next_token();
        Complex right = parse_power(); // 右结合
        left = std::pow(left, right);
    }
    return left;
}

// 解析基本单元：数字、标识符、函数、括号、一元正负号、极坐标形式
Calculator::Complex Calculator::parse_base() {
    Token tok = tokenizer->peek_token();

    // 处理极坐标形式: 数字 < 数字
    if (tok.type == Tokenizer::TOK_NUMBER) {
        tokenizer->get_next_token(); // 消耗数字
        Token after = tokenizer->peek_token();
        if (after.type == Tokenizer::TOK_OPERATOR && after.op == "<") {
            tokenizer->get_next_token(); // 消耗 '<'
            double angle = parse_expression().real(); // 角度应为实数
            if (!env.getComplexMode())
                throw std::runtime_error("Polar form requires complex mode");
            double r = tok.number;
            if (env.getAngleMode() == DEG)
                angle = deg2rad(angle);
            return Complex(r * std::cos(angle), r * std::sin(angle));
        }
        else {
            // 不是极坐标，就是普通数字
            return Complex(tok.number, 0);
        }
    }

    tok = tokenizer->get_next_token(); // 消耗当前 token

    if (tok.type == Tokenizer::TOK_NUMBER) {
        return Complex(tok.number, 0);
    }
    else if (tok.type == Tokenizer::TOK_IMAG_UNIT) {
        // 单独出现的 i
        return Complex(0, 1);
    }
    else if (tok.type == Tokenizer::TOK_LEFT_PAREN) {
        Complex val = parse_expression();
        tok = tokenizer->get_next_token();
        if (tok.type != Tokenizer::TOK_RIGHT_PAREN)
            throw std::runtime_error("Missing closing parenthesis");
        return val;
    }
    else if (tok.type == Tokenizer::TOK_IDENTIFIER) {
        // 检查是否为 ans/Ans 特殊变量
        if (tok.ident == "ans" || tok.ident == "Ans") {
            if (!env.getComplexMode() && std::abs(lastResult.imag()) > 1e-12)
                throw std::runtime_error("Last result is complex, but complex mode is off");
            return lastResult;
        }
        // 否则是普通变量或函数
        Token next = tokenizer->peek_token();
        if (next.type == Tokenizer::TOK_LEFT_PAREN) {
            tokenizer->get_next_token(); // 消耗 '('
            Complex arg;
            // 检查空参数列表，即紧接着 ')'
            if (tokenizer->peek_token().type == Tokenizer::TOK_RIGHT_PAREN) {
                tokenizer->get_next_token(); // 消耗 ')'
                arg = Complex(0, 0); // 空参数，对于 rand() 这种无参函数，传入 0 被忽略
            }
            else {
                arg = parse_expression();
                next = tokenizer->get_next_token();
                if (next.type != Tokenizer::TOK_RIGHT_PAREN)
                    throw std::runtime_error("Missing closing parenthesis in function call");
            }
            return apply_function(tok.ident, arg);
        }
        else {
            double val;
            if (!env.getVariable(tok.ident, val))
                throw std::runtime_error("Unknown identifier: " + tok.ident);
            return Complex(val, 0);
        }
    }
    else if (tok.type == Tokenizer::TOK_OPERATOR && tok.op == "-") {
        return -parse_base();
    }
    else if (tok.type == Tokenizer::TOK_OPERATOR && tok.op == "+") {
        return parse_base();
    }
    else {
        throw std::runtime_error("Syntax error: expected number, '(', identifier, or unary operator");
    }
}

// 应用函数到复数参数
Calculator::Complex Calculator::apply_function(const std::string& name, const Complex& arg) {
    // 特殊处理无参函数 rand()
    if (name == "rand") {
        if (!seeded) {
            std::srand(static_cast<unsigned>(std::time(nullptr)));
            seeded = true;
        }
        return Complex(static_cast<double>(std::rand()) / RAND_MAX, 0);
    }

    auto it = functions.find(name);
    if (it != functions.end()) {
        // 对于三角函数，如果参数为实数且角度模式为 DEG，则进行转换
        bool is_trig = (name == "sin" || name == "cos" || name == "tan" ||
            name == "asin" || name == "acos" || name == "atan");
        // 双曲函数不受角度模式影响
        Complex processed = arg;
        if (env.getAngleMode() == DEG && is_trig && std::abs(arg.imag()) < 1e-12) {
            if (name == "sin" || name == "cos" || name == "tan") {
                processed = Complex(deg2rad(arg.real()), 0);
            } // 反三角在结果中转换
        }
        Complex result = it->second(processed);
        if (env.getAngleMode() == DEG && is_trig && std::abs(arg.imag()) < 1e-12) {
            if (name == "asin" || name == "acos" || name == "atan") {
                result = Complex(rad2deg(result.real()), 0);
            }
        }
        return result;
    }
    else {
        throw std::runtime_error("Unknown function: " + name);
    }
}