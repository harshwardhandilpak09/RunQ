
#include<bits/stdc++.h>
using namespace std;

//if we want,
//min fitness value : double p = (1.0 / (1 + fitnessVal[i])) / total;
//max fitness value : double p = (double)fitnessVal[i] / total;

int n = 7;

// Adjacency pairs
vector<pair<int,int>> edges = {
    {0,1}, {0,2},
    {1,3}, {1,6},
    {2,5}, {2,6},
    {3,4}, {4,5},
    {6,3}, {6,4}
};

// Color names
vector<string> colors = {
    "Red", "Green", "Blue", "Yellow"
};

vector<pair<double, int>> prob;

int fitness(const vector<int>& chromosome) {

    int conflict = 0;

    for(int i = 0; i < edges.size(); i++) {

        int u = edges[i].first;
        int v = edges[i].second;

        if(chromosome[u] == chromosome[v]) {
            conflict++;
        }
    }

    return conflict;
}

void selection(vector<vector<int>>& population,
               vector<int>& parent1,
               vector<int>& parent2) {

    prob.clear();

    vector<int> fitnessVal;
    double total = 0;

    for(int i = 0; i < population.size(); i++) {

        int f = fitness(population[i]);

        fitnessVal.push_back(f);

        total += 1.0 / (1 + f);
    }

    for(int i = 0; i < population.size(); i++) {

        double p = (1.0 / (1 + fitnessVal[i])) / total;

        prob.push_back({p, i});
    }

    sort(prob.begin(), prob.end());
    reverse(prob.begin(), prob.end());

    int first = prob[0].second;
    int second = prob[1].second;

    parent1 = population[first];
    parent2 = population[second];
}

void crossover(vector<int>& parent1,
               vector<int>& parent2,
               vector<int>& child1,
               vector<int>& child2) {

    int mid = n / 2;

    for(int i = 0; i < mid; i++) {
        child1.push_back(parent1[i]);
        child2.push_back(parent2[i]);
    }

    for(int i = mid; i < n; i++) {
        child1.push_back(parent2[i]);
        child2.push_back(parent1[i]);
    }
}

void mutation(vector<int>& child) {

    int pos = rand() % n;

    child[pos] = rand() % 4;
}

void replacement(vector<vector<int>>& population,
                 vector<int>& child) {

    prob.clear();

    vector<int> fitnessVal;
    double total = 0;

    // Recalculate fitness and total inverse fitness
    for(int i = 0; i < population.size(); i++) {

        int f = fitness(population[i]);

        fitnessVal.push_back(f);

        total += 1.0 / (1 + f);
    }

    // Recalculate probabilities
    for(int i = 0; i < population.size(); i++) {

        double p = (1.0 / (1 + fitnessVal[i])) / total;

        prob.push_back({p, i});
    }

    // Sort in ascending order: worst probability first
    sort(prob.begin(), prob.end());

    double childProb = (1.0 / (1 + fitness(child))) / total;

    // Compare child with worst chromosome
    for(int i = 0; i < prob.size(); i++) {

        int index = prob[i].second;
        double parentProb = prob[i].first;

        if(childProb > parentProb) {

            population[index] = child;
            break;
        }
    }
}

vector<int> getBest(vector<vector<int>>& population) {

    int bestIndex = 0;

    for(int i = 1; i < population.size(); i++) {

        if(fitness(population[i]) < fitness(population[bestIndex])) {
            bestIndex = i;
        }
    }

    return population[bestIndex];
}

void geneticAlgo() {

    // Initial population
    vector<vector<int>> population = {
        {0, 0, 1, 1, 2, 2, 3},
        {0, 1, 2, 0, 1, 2, 3},
        {1, 1, 2, 2, 3, 3, 0},
        {2, 0, 1, 3, 2, 1, 0},
        {3, 2, 1, 0, 3, 2, 1}
    };

    int Maxgen = 100;

    for(int i = 0; i < Maxgen; i++) {

        // Selection
        vector<int> parent1;
        vector<int> parent2;

        selection(population, parent1, parent2);

        // Crossover
        vector<int> child1;
        vector<int> child2;

        crossover(parent1, parent2, child1, child2);

        // Mutation
        mutation(child1);
        mutation(child2);

        // Replacement
        replacement(population, child1);
        replacement(population, child2);

        vector<int> best = getBest(population);

        if(fitness(best) == 0) {
            break;
        }
    }

    // Display best solution
    vector<int> best = getBest(population);

    cout << "\nBest Map Coloring:\n";

    char state = 'A';

    for(int i = 0; i < n; i++) {

        cout << "State " << state++
             << " = " << colors[best[i]] << endl;
    }

    cout << "\nFitness = " << fitness(best) << endl;

    if(fitness(best) == 0) {
        cout << "Valid Map Coloring Found!";
    }
    else {
        cout << "Conflicts still exist.";
    }
}

int main() {

    srand(time(0));

    geneticAlgo();

    return 0;
}
