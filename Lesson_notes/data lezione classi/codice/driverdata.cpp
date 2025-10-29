#include <iostream>
#include "data.hpp"
#include "data.cpp"
using namespace std;



int main()
{
    unsigned g, m, a;

    cout << "Data iniziale (giorno mese anno): "; 
    cin >> g >> m >> a;
    Data d(g, m, a); //creazione di un oggetto di tipo Data

    const int I = 10;
    const Data D(g, m, a);

    int n;
    do
    {
        d.Stampa();
        cout << "Quanti giorni vuoi sommare (0 per terminare)? ";
        cin >> n;
        d.SommaGiorni(n);
        
    } while (n != 0);

    return 0;
    
}