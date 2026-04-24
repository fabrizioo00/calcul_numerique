#include "fonction.h"

int main(int argc, char* argv[])
{

    Fonction fx;
    double solution_fx;
    std::string args;

    for (int i = 1; argv[i] != NULL; i++)
    {
        args += argv[i];
    }
    
    std::cout << args << std::endl;

    fx.setFonction(args);
    solution_fx = fx.newtonRaphson(1);
    
    std::cout << solution_fx << std::endl;

    return 0;
}