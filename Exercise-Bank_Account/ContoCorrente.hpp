#include <iostream>
using namespace std;

class ContoCorrente
{
public:
    ContoCorrente ();
    ContoCorrente (double inter, int eur, int cent);
    int SaldoInEuro ();
    int SaldoCentesimi ();
    double SaldoInLire ();
    void FissaTassoInteresse(double T);
    void DepositaEuro (int e, int c);
    void PrelevaEuro (int e, int c);
    void AggiornaSaldo ();

private:
    double interesse_annuo;
    double saldo;
    int euro;
    int centesimi;

};