// Runs the 2D mesh generator on a quadrilateral.
// Usage: test_meshgenerator [input file]   (default: ../inputFile.txt)
// The input has 4 corner points, n1, n2 and the element type.
// Writes ../Mesh.txt, then tries to plot it.
#include "meshGenerator.h"

int main(int argc, char *argv[]) {
    const std::string inputFile = argc > 1 ? argv[1] : "../inputFile.txt";
    meshGenerator generator(inputFile);
    generator.readFile();
    generator.twoDimensionalMesh();
    return 0;
}
