#include <cmath> // libreria del C
#include <iostream>
using namespace std;

class Complesso
{
    Complesso(double r = 0.0, double i = 0.0)  //costruttore con parametri di default
    {
        re = r;
        im = i;
    }

    // Complesso()                     
    // {
    //     re = 0.0;
    //     im = 0.0;
    // }

    // Complesso(double r)
    // {
    //     re = r;
    //     im = 0.0; 
    // }



    double Modulo() 
    {
        return sqrt(re*re + im*im); 
    }

    double fase ()
    {
        if (im > 0)
            return acos(re/Modulo());
        else
            return -acos(re/Modulo());
            
        
    }
    double re;
    double im;
};

Complesso c1(2.4, 1.2), c2, c3(-2.45);

double x;

c1.re = 2.3;
c1.im = 3.4;
c2.re = c1.re + 2;

c2 = 3.4; // è la stessa cosa di c2 = Complesso(3.4) conversione implicita
// i costruttori li posso marcare con explicit per evitare conversioni implicite


x = c1.Modulo();

// x = Modulo(c1) è sbagliato perchè Modulo è un metodo quindi una funzione dentro la classe

y= c1.Fase();

//Paramentri di default

int F(int a, int b, int c = 0); // c è un parametro di default

x = F(3,4,5);
x = F(4,5);
x = F(3); // errore
x = F();  // errore