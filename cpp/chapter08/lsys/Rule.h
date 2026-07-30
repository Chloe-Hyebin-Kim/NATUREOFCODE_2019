#pragma once

#include <string>

/* Daniel Shiffman               */
/* http://www.shiffman.net       */

/* A Class to describe an
 LSystem Rule                  */

class Rule {
public:
    char a;
    std::string b;

    Rule(char a_, const std::string& b_) : a(a_), b(b_) {}

    char getA() {
        return a;
    }

    std::string getB() {
        return b;
    }
};
