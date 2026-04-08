#include <iostream>
#include <string>
#include "lang.h"

void run_cheat(Program* code);
void run_anticheat(Program* prog1, Program* prog2, const std::string& input);

int main(int argc, char** argv) {
    Program* p1 = scanProgram(std::cin);
    Program* p2 = scanProgram(std::cin);
    if (p2->body.empty()) {
        run_cheat(p1);
    } else {
        std::string input;
        int c;
        while ((c = std::cin.get()) != EOF) {
            input += c;
        }
        run_anticheat(p1, p2, input);
    }
    return 0;
}
