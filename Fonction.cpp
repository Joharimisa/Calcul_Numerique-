#include "Fonction.h"
using namespace std;

    Fonction::Fonction()
    {

    }
    Fonction::~Fonction()
    {

    }

    //=======================================
    //DEFINITION DE LA FONCTION
    //=======================================
    double :: Fonction:: evaluer(double x)
    {
         return (x - 1);
    }

    // ==========================
    // DERIVEE NUMERIQUE
    // ==========================
    double:: Fonction::derivee(double x)
    {
        double pas;

        pas = 1e-6;

        return ((evaluer(x + pas) - evaluer(x - pas)) / (2 * pas));
    }

    // ==========================
    // CONTINUITE
    // ==========================
    bool::Fonction:: estContinue(double point)
    {
        double pas;
        double epsilon;
        double valeur;
        double gauche;
        double droite;

        pas = 1e-6;
        epsilon = 1e-4;

        valeur = evaluer(point);
        gauche = evaluer(point - pas);
        droite = evaluer(point + pas);

        if (fabs(valeur - gauche) < epsilon && fabs(valeur - droite) < epsilon)
        {
            return (true);
        }

        return (false);
    }

    // ==========================
    // DERIVABILITE
    // ==========================
    bool::Fonction:: estDerivable(double point)
    {
        double pas;
        double epsilon;
        double derivee_gauche;
        double derivee_droite;

        pas = 1e-6;
        epsilon = 1e-4;

        derivee_gauche = (evaluer(point) - evaluer(point - pas)) / pas;
        derivee_droite = (evaluer(point + pas) - evaluer(point)) / pas;

        if (fabs(derivee_gauche - derivee_droite) < epsilon)
        {
            return (true);
        }

        return (false);
    }

    // ==========================
    // NEWTON
    // ==========================
    double ::Fonction::trouverRacine(double point_initial, double tolerance, int max_iterations)
    {
        double x;
        double suivant;
        double valeur;
        double deriv;
        int i;

        x = point_initial;

        for (i = 0; i < max_iterations; i++)
        {
            valeur = evaluer(x);
            deriv = derivee(x);

            if (fabs(deriv) < 1e-12)
            {
                return (x);
            }

            suivant = x - valeur / deriv;

            if (fabs(suivant - x) < tolerance)
            {
                return (suivant);
            }

            x = suivant;
        }

        return (x);
    }

    // ==========================
    // VERIFIER SI EXISTE
    // ==========================
    bool ::Fonction::existe(double solutions[], int taille, double x, double tolerance)
    {
        int i;

        for (i = 0; i < taille; i++)
        {
            if (fabs(solutions[i] - x) < tolerance)
            {
                return (true);
            }
        }

        return (false);
    }

    // ==========================
    // DOMAINE DE DEFINITION
    // ==========================
    void::Fonction:: domaineDefinition()
    {
        double solutions[10];
        double points_initiaux[5] = {-3, -2, -0.5, 0.5, 2};
        double racine;
        int nombre_solutions;
        int i;

        nombre_solutions = 0;

        for (i = 0; i < 5; i++)
        {
            racine = trouverRacine(points_initiaux[i], 1e-6, 100);

            if (!existe(solutions, nombre_solutions, racine, 1e-4))
            {
                solutions[nombre_solutions] = racine;
                nombre_solutions++;
            }
        }

        if (nombre_solutions == 2)
        {
            cout << "Domaine de définition: ]-inf ; " << solutions[0] << "[ U ]"
                 << solutions[0] << " ; " << solutions[1] << "[ U ]"
                 << solutions[1] << " ; +inf[" << endl;
        }
        else
        {
            cout << "Domaine de définition: ]-inf ; " << solutions[0]
                 << "[ U ]" << solutions[0] << " ; +inf[" << endl;
        }
    }

    // ==========================
    // ANALYSE D'UN POINT
    // ==========================
    void ::Fonction::analyserPoint(double point)
    {
        cout << "Analyse au point x = " << point << endl;

        if (estContinue(point))
        {
            cout << "f est continue sur ce point" << endl;
        }
        else
        {
            cout << "f est non continue sur ce point" << endl;
        }

        if (estDerivable(point))
        {
            cout << "f est dérivable sur ce point" << endl;
        }
        else
        {
            cout << "f est non dérivable sur ce point" << endl;
        }
    }
