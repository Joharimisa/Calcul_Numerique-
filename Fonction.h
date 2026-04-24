#include <iostream>
#include <cmath>
using namespace std;


class Fonction
{
   

public:
    Fonction();
    ~Fonction();
    void analyserPoint(double point);
    void domaineDefinition();
    bool existe(double solutions[], int taille, double x, double tolerance);
    double trouverRacine(double point_initial, double tolerance, int max_iterations);
    bool estDerivable(double point);
    bool estContinue(double point);
    double derivee(double x);
    double evaluer(double x);
private:
    double x;

};
