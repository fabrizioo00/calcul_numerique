#include "fonction.h"

Fonction::Fonction() 
{
    f = nullptr;
    a = 0.0;
    b = 0.0;
    epsilon = 1e-10;
    x_var = 0.0;
    fonction_valide = false;

    //Initialisation de ExprTk
    symbol_table.add_variable("x", x_var); // On relie la lettre 'x' à notre variable x_var
    symbol_table.add_constants();          // Ajoute pi, e, etc.
    expression.register_symbol_table(symbol_table);
}
Fonction::~Fonction()
{

}

void Fonction::setA(double borne_sup)         
{ 
    a = borne_sup;       
}
void Fonction::setB(double borne_inf)         
{ 
    b = borne_inf;       
}
void Fonction::setEpsilon(double eps) 
{
    if (eps <= 0) 
    {
        std::cout << "Erreur : epsilon doit etre positif." << std::endl;
        return;
    }
    epsilon = eps;
}



// Le setter compile le texte tapé par l'utilisateur
bool Fonction::setFonction(std::string formule_texte)
{
    fonction_valide = parser.compile(formule_texte, expression);
    
    if (!fonction_valide)
    {
        std::cout << "Erreur de syntaxe dans la fonction : " << formule_texte << std::endl;
    }
    
    return fonction_valide;
}



double Fonction::getA()       
{ 
    return a;       
}
double Fonction::getB()       
{ 
    return b;
}
double Fonction::getEpsilon() 
{ 
    return epsilon; 
}

double Fonction::evaluer(double x)
{
    if (!fonction_valide) return 0.0; // Sécurité
    x_var = x;                        // Met à jour la valeur de 'x' pour ExprTk
    return expression.value();        // Fait le calcul
}




//  Dérivée approchée : f'(x) ≈ (f(x+h) - f(x-h)) / 2h

double Fonction::derivee(double x) 
{
    double h = 1e-7;
    return (evaluer(x + h) - evaluer(x - h)) / (2 * h);

}

double Fonction::newtonRaphson(double x0) 
{
    if (!fonction_valide)
    {
        std::cout << "Erreur : Veuillez définir une fonction valide d'abord." << std::endl;
        return x0;
    }
    
    double x = x0;

    for (int i = 0; i < 100; i++) 
    {
        double fx  = evaluer(x);
        double fpx = derivee(x);

        if (fabs(fpx) < 1e-14) 
        {
            std::cout << "Erreur : derivee nulle." << std::endl;
            return x;
        }

        double x_new = x - fx / fpx;

        if (fabs(x_new - x) < epsilon)
        {
            return x_new;
        }

        x = x_new;
    }

    return x;
}

