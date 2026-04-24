#include "fonction.h"

int main(int argc, char* argv[])
{
    // Vérification : au moins un argument 
    if (argc < 2)
    {
        std::cout << "Usage : " << argv[0] << " <fonction>" << std::endl;
        std::cout << "Exemple : " << argv[0] << " \"x^2-4\"" << std::endl;
        return 1;
    }

    Fonction fx;
    double solution_fx;
    std::string args;

    for (int i = 1; argv[i] != NULL; i++)
    {
        args += argv[i];
    }

    std::cout << "Fonction : " << args << std::endl;

    if (!fx.setFonction(args))
    {
        return 1;
    }

    // Demander le domaine de définition [a, b]
    double a, b;
    while (true)
    {
        std::cout << "Entrez la borne inferieure du domaine (a) : ";
        if (!(std::cin >> a))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Erreur : veuillez entrer un nombre valide." << std::endl;
            continue;
        }

        std::cout << "Entrez la borne superieure du domaine (b) : ";
        if (!(std::cin >> b))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Erreur : veuillez entrer un nombre valide." << std::endl;
            continue;
        }

        if (a >= b)
        {
            std::cout << "Erreur : a doit etre strictement inferieur a b." << std::endl;
            continue;
        }

        break;
    }

    fx.setA(a);
    fx.setB(b);
    std::cout << "Domaine de definition : [" << a << ", " << b << "]" << std::endl;

    // Demander x0 et vérifier qu'il est dans le domaine
    double x0;
    while (true)
    {
        std::cout << "Entrez le point initial x0 (dans [" << a << ", " << b << "]) : ";
        if (!(std::cin >> x0))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Erreur : veuillez entrer un nombre valide." << std::endl;
            continue;
        }

        if (x0 < a || x0 > b)
        {
            std::cout << "Erreur : x0 doit etre dans le domaine [" << a << ", " << b << "]." << std::endl;
            continue;
        }

        break;
    }

    // Résolution par Newton-Raphson
    solution_fx = fx.newtonRaphson(x0);
    std::cout << "Solution: " << solution_fx << std::endl;

    return 0;
}