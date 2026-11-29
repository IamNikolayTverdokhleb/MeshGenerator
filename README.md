# MeshGenerator

A small C++ program that builds a finite-element mesh and solves a
**1D steady-state boundary-value problem** on a bar:

```
-(K(x) · u'(x))' = F(x)
```

with linear elements, using [Eigen](https://eigen.tuxfamily.org) for the
linear algebra. Boundary conditions can be applied either with the
**penalty method** or with **Lagrange multipliers**.

## Project layout

```
.
├── CMakeLists.txt
├── README.md
├── src/
│   ├── meshGenerator.h/.cpp    # reads geometry, builds line / 2D meshes
│   ├── solverObject.h/.cpp     # assembles and solves the FEM system
│   └── scripts/                # gnuplot scripts that plot the results
└── test/
    ├── test_meshgenerator.cpp  # program: builds a 2D mesh
    └── test_solver.cpp         # program: solves the 1D problem
```

CMake builds the code in `src/` into a static library
(`meshgen_core`) and links two programs against it: `test_meshgenerator`
and `test_solver`.

| Component       | What it does |
|-----------------|--------------|
| `meshGenerator` | Reads `inputFile.txt`. `lineMesh()` splits a segment into N elements; `twoDimensionalMesh()` builds grid points on a quadrilateral; `fileOutput()` writes node/element info to `MeshInfo.txt`. |
| `solverObject`  | Gets the line mesh, assembles the global stiffness matrix and load vector, applies the boundary conditions from `borderConditions.txt`, solves the system and writes `Solution.txt`. |

`K(x, y)` and `F(x, y)` are set in `solverObject::calculateK` /
`solverObject::calculateF` (currently `K = 1`, `F = 0`).

## Requirements

- A C++17 compiler (Clang, GCC or MSVC)
- CMake ≥ 3.16
- Eigen ≥ 3.3, header-only. Install it with your package manager
  (`sudo port install eigen3` with MacPorts, `brew install eigen`,
  `sudo apt install libeigen3-dev`), or let CMake download it
  automatically (the default when it isn't found).
- Optional, for plots: [gnuplot](http://www.gnuplot.info)
  (`sudo port install gnuplot`, `brew install gnuplot`,
  `sudo apt install gnuplot`).

## Build

```bash
cmake -S . -B build
cmake --build build
```

Useful options:

| Option | Default | Meaning |
|--------|---------|---------|
| `-DCMAKE_BUILD_TYPE=Debug` | `Release` | Build type |
| `-DMESHGEN_FETCH_EIGEN=OFF` | `ON` | Fail instead of downloading Eigen when it isn't installed |
| `-DEigen3_DIR=<path>` | — | Point CMake at a specific Eigen install |

## Run

Both programs read and write files **one directory above the current
working directory** (paths like `../inputFile.txt`). With the build
directory above, put the input files in the project root and run from
`build/`:

```bash
cd build
./test_solver          # 1D solver: needs a 2-point inputFile.txt + borderConditions.txt
./test_meshgenerator   # 2D mesh:   needs a 4-point inputFile.txt
```

`test_meshgenerator` also takes the input file as an argument, so you can
run it on the example in `test_data/` without copying anything:

```bash
cd build
./test_meshgenerator ../test_data/inputFile_quad.txt
```

`test_data/` holds example inputs: `inputFile.txt` and
`borderConditions.txt` for the solver, and `inputFile_quad.txt` for the
mesh generator.

### Input files (project root)

**`inputFile.txt`** – geometry and mesh parameters:

```
2           <- number of corner points: 2 = bar (segment), 4 = quadrilateral
0 0 0       <- one point per line: x y z
1 0 0
10          <- number of elements along the first side
1           <- element type: 1 = linear, 2 = quadratic
```

For a quadrilateral (used by `test_meshgenerator`), give four corners in
order around the shape and **two** element counts:

```
4           <- 4 corner points
0 0 0       <- corner 0
2 0 0       <- corner 1
2 1 0       <- corner 2
0 1 0       <- corner 3
4           <- n1: elements along sides 0→1 and 2→3
2           <- n2: elements along sides 1→2 and 3→0
1           <- element type (ignored for 2D)
```

This produces a (n1+1)×(n2+1) grid of points in `Mesh.txt`: first the
boundary points going around the shape, then the inner points.

**`borderConditions.txt`** – method and boundary conditions:

```
0           <- method: 0 = penalty, 1 = Lagrange multipliers
0 1 0 0     <- node  alpha  beta  gamma
10 1 0 1
```

Each line describes `alpha · u + beta · K · u' = gamma` at node `node`
(0-based). `beta = 0` means a Dirichlet condition `u = gamma / alpha`.

> Don't leave an empty line at the end of `borderConditions.txt`: the
> current reader turns it into an extra (invalid) condition.

### Output files (project root)

| File | Contents |
|------|----------|
| `Solution.txt` | Two columns: position along the bar and `u` |
| `MeshInfo.txt` | Elements and node coordinates (from `fileOutput()`) |
| `Mesh.txt`     | 2D mesh points (from `twoDimensionalMesh()`) |

### Plotting

When they finish, the programs run a gnuplot script from `src/scripts/`
and open the resulting `.pdf` file with `open` (macOS):

| Script | Plots | Writes |
|--------|-------|--------|
| `visualizePenaltySolution`  | `Solution.txt` (penalty method)  | `PenaltySolution.pdf` |
| `visualizeLagrangeSolution` | `Solution.txt` (Lagrange method) | `LagrangeSolution.pdf` |
| `visualizeMesh`             | `Mesh.txt`, as points            | `Mesh.pdf` |
| `visualizeMesh3D`           | `Mesh.txt`, as a 3D wireframe (not called by the code) | `Mesh.pdf` |

The scripts read and write files in the folder `datadir`, which defaults
to `..`, the project root when run from `build/`. To run one by hand
from the project root:

```bash
gnuplot -e "datadir='.'" src/scripts/visualizeMesh
```

Without gnuplot only the plotting step fails; the `.txt` results are
still written.

## Known limitations

- Only linear elements are supported by the solver.
- `K` and `F` are evaluated at the left node of each element, which is
  exact only for constant coefficients.
- The system is solved as a dense matrix, which is fine for small meshes.
- With the Lagrange method, a trailing empty line in
  `borderConditions.txt` produces NaN results (see the note above).
