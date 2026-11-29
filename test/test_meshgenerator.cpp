// Runs the 2D mesh generator on a quadrilateral.
// Reads ../inputFile.txt (4 corner points, n1, n2, type),
// writes ../Mesh.txt, then tries to plot it.
#include "meshGenerator.h"

int main() {
    meshGenerator generator("../inputFile.txt");
    generator.readFile();
    generator.twoDimensionalMesh();
    return 0;
}
