#include <ilcplex/ilocplex.h>
#include <iostream>
#include <vector>

ILOSTLBEGIN

using namespace std;

int n, p, maximum_possible_value;
vector<vector<int>> t;
vector<vector<int>> shortest_dist;
vector<vector<int>> maximum_dist;

IloNumVarArray crossings;

IloNumVar cell(int i, int j) { 
    return crossings[(i * n) + j]; 
}

void calculate_floyd_warshall() {
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            int ik = shortest_dist[i][k];
            if (ik == -1) continue;
            for (int j = 0; j < n; ++j) {
                int ij = shortest_dist[i][j];
                int kj = shortest_dist[k][j];
                if (kj != -1) {
                    if (ij == -1 || ij > (ik + kj)) {
                        shortest_dist[i][j] = ik + kj;
                    }
                }
            }
        }
    }
}

void calculate_max_dist_time() {
    maximum_possible_value = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int ij = shortest_dist[i][j];
            if (ij != -1) {
                int mij = ij + ((ij * p)/100);
                maximum_dist[i][j] = mij;
                if (mij > maximum_possible_value) {
                    maximum_possible_value = mij; 
                }
            }
        }
    }
}

int main(int argc, char* argv[]) {
    try {        
        // Read and write the number of streets
        if (!(cin >> n)) return 0;
        cout << n << endl;

        // Assign the matrices
        t.assign(n, vector<int>(n));
        shortest_dist.assign(n, vector<int>(n));
        maximum_dist.assign(n, vector<int>(n, -1));

        // Read and write the matrix t
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cin >> t[i][j];
                cout << t[i][j] << (j == n - 1 ? "" : " ");
            }
            cout << endl;
        }

        // Read and write the percentage
        cin >> p;
        cout << p << endl;

        // Precalculating the shortest path between all pairs using Floyd–Warshall algorithm
        shortest_dist = t;
        calculate_floyd_warshall();

        // Precalculating the maximum distance time allowed according to the percentage
        calculate_max_dist_time();

        IloEnv env;
        IloModel model(env);

        // Primary Variables
        crossings = IloNumVarArray(env, n * n, 0, 1, ILOBOOL);

        IloExpr obj_func(env);

        // Constraints
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == j) { // Fix self crossing value to 0
                    model.add(cell(i, j) == 0);
                }
                else if (i < j) { // Only check upper half of the matrix
                    int tij = t[i][j];
                    int tji = t[j][i];

                    if (tij == -1 && tji == -1) { // Fix the values for streets that have no connection
                        model.add(cell(i, j) == 0);
                        model.add(cell(j, i) == 0);
                    }
                    else if (tij != -1 && tji == -1) { // Fix the values for one direction streets
                        model.add(cell(i, j) == 1);
                        model.add(cell(j, i) == 0);
                    }
                    else if (tij == -1 && tji != -1) { // Fix the values for one direction streets
                        model.add(cell(i, j) == 0);
                        model.add(cell(j, i) == 1);
                    }
                    else if (tij != -1 && tji != -1) { // Two-way streets
                        model.add(cell(i, j) + cell(j, i) >= 1);
                        
                        // Force the is_converted to be 1 if and only if it is one-way
                        IloNumVar is_converted(env, 0, 1, ILOBOOL);
                        model.add(is_converted == 2 - (cell(i, j) + cell(j, i)));
                        obj_func += is_converted;
                    }
                }  
            }
        }

        model.add(IloMaximize(env, obj_func));
        obj_func.end();

        // Routing Constraints
        int BigM = maximum_possible_value * 3;
        
        vector<vector<IloNumVar>> T(n, vector<IloNumVar>(n));
        vector<vector<vector<IloNumVar>>> x(n, vector<vector<IloNumVar>>(n, vector<IloNumVar>(n)));

        for (int s = 0; s < n; ++s) {
            
            // Domain binding for Arrival Times
            for (int j = 0; j < n; ++j) {
                if (s == j) {
                    T[s][j] = IloNumVar(env, 0, 0, ILOFLOAT); // Origin time = 0
                } else if (maximum_dist[s][j] != -1) {
                    // Maximum distance threshold explicitly acts as the upper domain bound
                    T[s][j] = IloNumVar(env, 0, maximum_dist[s][j], ILOFLOAT); 
                }
            }

            for (int j = 0; j < n; ++j) {
                if (s != j && maximum_dist[s][j] != -1) {
                    
                    IloExpr incoming_tree_edges(env);
                    
                    for (int i = 0; i < n; ++i) {
                        if (i != j && t[i][j] != -1 && (i == s || maximum_dist[s][i] != -1)) {
                            
                            x[s][i][j] = IloNumVar(env, 0, 1, ILOBOOL);
                            incoming_tree_edges += x[s][i][j];

                            // A path can only use an edge if the city street is kept open
                            model.add(x[s][i][j] <= cell(i, j));

                            // MTZ Subtour Elimination & Time Calculation
                            model.add(T[s][j] >= T[s][i] + t[i][j] - BigM * (1 - x[s][i][j]));
                        }
                    }
                    // Every node must have exactly 1 incoming path to form a valid tree
                    model.add(incoming_tree_edges == 1);
                    incoming_tree_edges.end();
                }
            }
        }

        // Solve and Output
        IloCplex cplex(model);
        cplex.setOut(env.getNullStream());
        
        auto res = cplex.solve();
        
        if (res == IloTrue) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (i != j && t[i][j] != -1 && t[j][i] != -1) {
                        if (IloRound(cplex.getValue(cell(i, j))) == 1 && IloRound(cplex.getValue(cell(j, i))) == 0) {
                            cout << i << " " << j << endl;
                        }
                    }
                }
            }
            cout << IloRound(cplex.getObjValue()) << endl;
        } else {
            cout << "No solution found." << endl;
        }

        env.end();
    }
    catch (IloException& e) {
        cerr << "CPLEX exception: " << e << endl;
        return 1;
    }
    return 0;
}