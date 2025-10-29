#include <iostream>
#include <cmath>
using namespace std;

double Newton (double n);

int main()
{
    double numero, rad;

    cout << "Inserire il numero di cui si vuole fare la radice quadrata: ";
    cin >> numero;

    rad = sqrt(numero);

    cout << "La radice quadrata calcolata con il metodo di Newton vale: " << Newton (numero) << endl;
    cout << "La radice quadrata calcolata con la funzione di libreria vale: " << rad << endl;

    return 0;

}

double Newton (double n)
{
    double x = 1, k = 0, cost = 0.0001;
    
    while (abs(x - k) > cost)
    {
        k = x;
        x = (k + (n / k)) / 2;
    }

    return x;

}
