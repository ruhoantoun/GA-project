// GA1: Real-coded GA (code goc + thong so danh gia)
#include <bits/stdc++.h>
using namespace std;

double f(double x) {
    return x * x - 5 * x + 6;
}

// =========================
// Tham so GA
// =========================
const int    POP_SIZE = 100;
const int    MAX_GEN  = 500;
const double PC       = 0.8;
const double PM       = 0.1;
const double EPS      = 1e-6;
const double X_MIN    = -100.0;
const double X_MAX    =  100.0;
const double SIGMA    = 1.0;

mt19937 rng((unsigned) time(nullptr));

double randDouble(double a, double b) {
    uniform_real_distribution<double> dist(a, b);
    return dist(rng);
}

// dem so lan evaluate
long long fitness_eval_total = 0;

struct Individual {
    double x;
    double fitness;

    void evaluate() {
        double fx = fabs(f(x));
        fitness = 1.0 / (1.0 + fx);
        fitness_eval_total++;
    }
};

Individual tournamentSelect(const vector<Individual> &pop) {
    int a = rand() % pop.size();
    int b = rand() % pop.size();
    return (pop[a].fitness > pop[b].fitness) ? pop[a] : pop[b];
}

Individual crossover(const Individual &p1, const Individual &p2) {
    Individual child;
    double alpha = randDouble(0.0, 1.0);
    child.x = alpha * p1.x + (1.0 - alpha) * p2.x;
    return child;
}

void mutate(Individual &ind) {
    if (randDouble(0.0, 1.0) < PM) {
        normal_distribution<double> dist(0.0, SIGMA);
        ind.x += dist(rng);
        if (ind.x < X_MIN) ind.x = X_MIN;
        if (ind.x > X_MAX) ind.x = X_MAX;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using namespace std::chrono;
    auto t_start = high_resolution_clock::now();

    vector<Individual> pop(POP_SIZE);
    for (int i = 0; i < POP_SIZE; ++i) {
        pop[i].x = randDouble(X_MIN, X_MAX);
        pop[i].evaluate();
    }

    Individual best = pop[0];
    for (auto &ind : pop)
        if (ind.fitness > best.fitness) best = ind;

    int gen_converged   = -1;
    double last_best_fit = best.fitness;
    int stall_gen       = 0;
    int max_stall_gen   = 0;

    for (int gen = 0; gen < MAX_GEN; ++gen) {

        // cap nhat best trong quan the
        for (auto &i : pop)
            if (i.fitness > best.fitness) best = i;

        cout << "The he: " << gen
             << "   x tot nhat: " << best.x
             << "   f(x): " << f(best.x)
             << "   fitness: " << best.fitness << "\n";

        if (fabs(f(best.x)) < EPS && gen_converged == -1) {
            gen_converged = gen;
            cout << "\nTim thay nghiem gan dung tai the he " << gen << "\n";
            // co the break neu muon, o day de nguyen de lay thong ke day du
             break;
        }

        // cap nhat stall
        if (best.fitness > last_best_fit + 1e-12) {
            last_best_fit = best.fitness;
            stall_gen = 0;
        } else {
            stall_gen++;
            max_stall_gen = max(max_stall_gen, stall_gen);
        }

        vector<Individual> newPop;
        // elitism: giu lai best
        newPop.push_back(best);

        while ((int)newPop.size() < POP_SIZE) {
            Individual p1 = tournamentSelect(pop);
            Individual p2 = tournamentSelect(pop);

            Individual c1 = p1;
            Individual c2 = p2;

            if (randDouble(0.0, 1.0) < PC) {
                c1 = crossover(p1, p2);
                c2 = crossover(p2, p1);
            }

            mutate(c1);
            mutate(c2);
            c1.evaluate();
            c2.evaluate();

            newPop.push_back(c1);
            if ((int)newPop.size() < POP_SIZE)
                newPop.push_back(c2);
        }

        pop = newPop;
    }

    auto t_end = high_resolution_clock::now();
    auto dur_ms = duration_cast<milliseconds>(t_end - t_start).count();

    cout << "\n===== KET QUA =====\n";
    cout << "Nghiem x gan dung: " << best.x << "\n";
    cout << "f(x) = " << f(best.x) << "\n";
    cout << "fitness = " << best.fitness << "\n";
    cout << "Thoi gian chay (ms): " << dur_ms << "\n";
    cout << "Tong so lan danh gia fitness: " << fitness_eval_total << "\n";
    cout << "The he hoi tu (neu co, -1 neu khong): " << gen_converged << "\n";
    cout << "Max so the he lien tiep khong cai thien (max stall): " << max_stall_gen << "\n";

    return 0;
}
