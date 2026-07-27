#pragma once

#include <string>
#include <vector>

#include "Rule.h"

/* Daniel Shiffman               */
/* Programming from A to Z       */
/* Spring 2006                   */
/* http://www.shiffman.net       */
/* daniel.shiffman@nyu.edu       */

/* LSystem Class                 */

// An LSystem has a starting sentence
// An a ruleset
// Each generation recursively replaces characteres in the sentence
// Based on the rulset
class LSystem {
public:
    std::string sentence;    // The sentence (a String)
    std::vector<Rule> ruleset; // The ruleset (an array of Rule objects)
    int generation;          // Keeping track of the generation #

    // Construct an LSystem with a startin sentence and a ruleset
    LSystem(const std::string& axiom, const std::vector<Rule>& r) {
        sentence = axiom;
        ruleset = r;
        generation = 0;
    }

    // Generate the next generation
    void generate() {
        // An empty string that we will fill
        std::string nextgen;
        // For every character in the sentence
        for (size_t i = 0; i < sentence.length(); i++) {
            // What is the character
            char curr = sentence[i];
            // We will replace it with itself unless it matches one of our rules
            std::string replace(1, curr);
            // Check every rule
            for (size_t j = 0; j < ruleset.size(); j++) {
                char a = ruleset[j].getA();
                // if we match the Rule, get the replacement String out of the Rule
                if (a == curr) {
                    replace = ruleset[j].getB();
                    break;
                }
            }
            // Append replacement String
            nextgen += replace;
        }
        // Replace sentence
        sentence = nextgen;
        // Increment generation
        generation++;
    }

    std::string getSentence() {
        return sentence;
    }

    int getGeneration() {
        return generation;
    }
};
