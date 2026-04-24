#ifndef FONCTION_H
#define FONCTION_H

#include <iostream>
#include <cmath>
#include "exprtk.hpp"

class Fonction 
{

private:
    double (*f)(double);
    double a;              
    double b;              
    double epsilon;        

    double x_var;
    exprtk::symbol_table<double> symbol_table;
    exprtk::expression<double> expression;
    exprtk::parser<double> parser;
    bool fonction_valide;

    double evaluer(double x);

public:
    
    Fonction();
    ~Fonction();

    
    void setA(double a);
    void setB(double b);
    void setEpsilon(double eps);
    bool setFonction(std::string formule_texte);

    
    double getA();
    double getB();
    double getEpsilon();

           
    double derivee(double x);           
    double newtonRaphson(double x0);
};

#endif