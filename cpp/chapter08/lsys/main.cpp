/* Daniel Shiffman               */
/* The Nature of Code            */
/* http://www.shiffman.net       */
/* daniel.shiffman@nyu.edu       */

#include <vector>

#include "noc/Sketch.h"
#include "LSystem.h"
#include "Rule.h"
#include "Turtle.h"

class LSysSketch : public Sketch {
public:
    LSystem* lsys = nullptr;
    Turtle* turtle = nullptr;

    void setup() override {
        size(600, 600);
        /*
        // Create an empty ruleset
        Rule[] ruleset = new Rule[2];
        // Fill with two rules (These are rules for the Sierpinksi Gasket Triangle)
        ruleset[0] = new Rule('F',"F--F--F--G");
        ruleset[1] = new Rule('G',"GG");
        // Create LSystem with axiom and ruleset
        lsys = new LSystem("F--F--F",ruleset);
        turtle = new Turtle(lsys.getSentence(),width*2,TWO_PI/3);
        */

        /*Rule[] ruleset = new Rule[1];
        //ruleset[0] = new Rule('F',"F[F]-F+F[--F]+F-F");
        ruleset[0] = new Rule['F',"FF+[+F-F-F]-[-F+F+F]");
        lsys = new LSystem("F-F-F-F",ruleset);
        turtle = new Turtle(lsys.getSentence(),width-1,PI/2);
        */

        std::vector<Rule> ruleset;
        ruleset.push_back(Rule('F', "FF+[+F-F-F]-[-F+F+F]"));
        lsys = new LSystem("F", ruleset);
        turtle = new Turtle(*this, lsys->getSentence(), width / 4.0f, radians(25));

        smooth();
    }

    void draw() override {
        background(255);
        fill(0);
        text("Click mouse to generate", 10, height - 20);

        translate(width / 2, height);
        rotate(-PI / 2);
        turtle->render();
        noLoop();
    }

    void mousePressed() override {
        lsys->generate();
        turtle->setToDo(lsys->getSentence());
        turtle->changeLen(0.5f);
        redraw();
    }
};

int main() {
    LSysSketch sketch;
    sketch.run(600, 600, "L-System");
    return 0;
}
