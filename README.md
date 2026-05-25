# Street Directionality Problem (SDP) - ILP Model

**Author:** Aftab Ahmed Choudhry  
**Course:** Combinatorial Problem Solving (CPS) - MIRI  
**Technology:** Integer Linear Programming (IBM ILOG CPLEX)  

## Overview
This project contains a C++ Integer Linear Programming (ILP) formulation to solve the Street Directionality Problem. The model utilizes CPLEX via the Concert Technology API to maximize the number of one-way street conversions while strictly respecting a maximum shortest-path travel time threshold constraint. 

## Prerequisites
To compile and execute this model on a Linux environment (Ubuntu), you must have the following installed:
* **GCC / G++ Compiler** (supporting C++17)
* **GNU Make**
* **IBM ILOG CPLEX Optimization Studio** (The `Makefile` is currently configured for version `22.1.2` installed in `/opt/ibm/ILOG/CPLEX_Studio2212`. If the university server uses a different version or path, the `CPLEXDIR` and `CONCERTDIR` variables in the `Makefile` must be updated accordingly).

## Directory Structure
* `./report.pdf` - Formal mathematical formulation and analysis of the ILP model.
* `./README.md` - This file.
* `./src/program.cc` - The main C++ source code containing the CPLEX model.
* `./src/Makefile` - Compilation script containing the necessary CPLEX linking flags.

## Compilation Instructions
1. Open a terminal and navigate to the `src` directory:
```
cd src
```
2. Compile the program using the provided Makefile:
```
make
```
This will link the CPLEX libraries and generate an executable named `program`.

3. To clean the compiled binaries and object files, run:
```
make clean
```

## Execution Instructions
The program reads the instance data from standard input (`stdin`) and outputs the solution to standard output (`stdout`).

To run a single instance, pass the input file via standard input redirection:
```
./program < ../instances/sdp.0.inp
```

## Batch Run
To execute all test cases automatically, run the provided bash script from inside the `src` directory:
$ ./run_all.sh

Note: This script assumes there is an `instances` folder located one level above the `src` directory (i.e., `../instances/`) containing all the `.inp` test files. It compiles the code, processes each instance with a 60-second timeout, and saves the successful results into a `../out/` directory. Instances that fail or time out are automatically discarded.

### Output Format
If a solution is found, the program will output:
1. The size of the graph `n`.
2. The distance matrix.
3. The threshold percentage `p`.
4. A list of coordinates `i j`, representing the newly converted one-way streets.
5. A single integer at the end representing the optimal objective value (total number of converted streets).

If no valid configuration exists under the specified threshold, it will output `"No solution found."`