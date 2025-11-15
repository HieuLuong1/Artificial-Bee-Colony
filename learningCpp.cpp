#include <bits/stdc++.h>
using namespace std;

int SN = 10; //so con ong  
int maxCycle = 50;
int limit = 10;
int D = 3;
double x_min = 0.0;
double x_max = 1.0;

double objective(const vector<double>& x) {
    double s = 0;
    for(double v : x) s += v*v;
    return s;
}

double fitness(double f) {
    if(f >= 0) return 1.0 / (1.0 + f);
    return (1 + fabs(f));
}

double randDouble(double a, double b) {
    return a + (b - a) * ((double)rand() / RAND_MAX);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    srand(time(0));

    int foodNumber = SN/2; 

    vector<vector<double>> X(SN, vector<double>(D));
    vector<double> Fitness(SN);
    vector<int> trial(SN, 0);

    for(int i=0;i<foodNumber;i++){
        for(int d=0; d<D; d++){
            X[i][d] = randDouble(x_min, x_max);
        }
        Fitness[i] = fitness(objective(X[i]));
    }

    vector<double> bestX = X[0];
    double bestFitness = Fitness[0];

    for(int cycle=0; cycle<maxCycle; cycle++){
        
        for(int i=0;i<foodNumber;i++){
            int k;
            do k = rand() % foodNumber;
            while(k == i);

            vector<double> v = X[i];
            int d = rand() % D;
            double phi = randDouble(-1,1);
            v[d] = X[i][d] + phi*(X[i][d] - X[k][d]);
            v[d] = max(x_min, min(x_max, v[d]));

            double vFit = fitness(objective(v));
            if(vFit > Fitness[i]){
                X[i] = v;
                Fitness[i] = vFit;
                trial[i] = 0;
            } else trial[i]++;
        }

        double sumFit = accumulate(Fitness.begin(), Fitness.end(), 0.0);

        for(int t=0; t<foodNumber; t++){
            double r = randDouble(0, sumFit);
            double s = 0;
            int i;
            for(i=0;i<foodNumber;i++){
                s += Fitness[i];
                if(s >= r) break;
            }

            int k;
            do k = rand() % foodNumber;
            while(k == i);

            vector<double> v = X[i];
            int d = rand() % D;
            double phi = randDouble(-1,1);
            v[d] = X[i][d] + phi*(X[i][d] - X[k][d]);
            v[d] = max(x_min, min(x_max, v[d]));

            double vFit = fitness(objective(v));
            if(vFit > Fitness[i]){
                X[i] = v;
                Fitness[i] = vFit;
                trial[i] = 0;
            } else trial[i]++;
        }

        for(int i=0;i<foodNumber;i++){
            if(trial[i] > limit){
                for(int d=0; d<D; d++){
                    X[i][d] = randDouble(x_min,x_max);
                }
                Fitness[i] = fitness(objective(X[i]));
                trial[i] = 0;
            }
        }

        for(int i=0;i<foodNumber;i++){
            if(Fitness[i] > bestFitness){
                bestFitness = Fitness[i];
                bestX = X[i];
            }
        }
    }

    cout << "Best: ";
    for(double v : bestX) cout << v << " ";
    cout << "  f = " << objective(bestX) << endl;
}

