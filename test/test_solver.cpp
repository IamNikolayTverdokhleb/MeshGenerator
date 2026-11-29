// Runs the 1D FEM solver.
// Reads ../inputFile.txt (bar geometry) and ../borderConditions.txt,
// writes ../Solution.txt, then tries to plot it.
#include "solverObject.h"

int main() {
    solverObject solver;
    solver.setSystem();
    solver.assembleSystem();
    solver.solveSystem();
    solver.visualizeSolution();
    return 0;
}
