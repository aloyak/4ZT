#pragma once

#include <string>

static int toint(const std::string& s) {
    size_t pos;
    int v = std::stoi(s, &pos);
    if (pos != s.size()) throw std::invalid_argument("trailing characters");
    return v;
}

class Parser {
public:

    bool HasArgument(const std::string& arg) {
        for (int i = 1; i < m_argc; ++i) {
            if (arg == m_argv[i]) {
                return true;
            }
        }
        return false;
    }

    std::string GetArgumentValue(const std::string& arg) {
        for (int i = 1; i < m_argc - 1; ++i) {
            if (arg == m_argv[i]) {
                return m_argv[i + 1];
            }
        }
        return "";
    }

    Parser(int argc, char** argv) {
        m_argc = argc;
        m_argv = argv;
    }

private:
    int m_argc;
    char** m_argv;

};