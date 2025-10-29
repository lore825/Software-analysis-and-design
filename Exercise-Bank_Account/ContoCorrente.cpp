#include <iostream>
#include "ContoCorrente.hpp"
using namespace std;

ContoCorrente::ContoCorrente()
{
  interesse_annuo = 0.0;
  euro = 0;
  centesimi = 0;
}

ContoCorrente::ContoCorrente (double inter, int eur, int cent)
{
    interesse_annuo = inter;
    euro = eur;

    if (cent >= 100)
    {
        euro += (cent / 100);
        cent = (cent % 100);
    }

    centesimi = cent;
    
}

int ContoCorrente::SaldoInEuro()
{
    return euro;
}

int ContoCorrente::SaldoCentesimi()
{
    return centesimi;
}

double ContoCorrente::SaldoInLire()
{
    return (euro * 1936.27) + (centesimi * 19.36);
}

void ContoCorrente::FissaTassoInteresse (double T)
{
    if(T > 0)
        interesse_annuo = T;
    else
    {
        cout << "tasso negativo, inserito a 1 di default" << endl;
        interesse_annuo = 1;
    }
}

void ContoCorrente::DepositaEuro(int e, int c)
{
    if(c >= 0 && e >= 0)
    {
        euro += e;

        if ((c + centesimi) >= 100)
        {
            euro += ((c + centesimi) / 100);

            centesimi = ((c + centesimi) % 100);

        }
    }
    else
    {
        cout << "euro o centesimi negativi, reinserire" << endl << endl;
    }
}

void ContoCorrente::PrelevaEuro(int e, int c)
{
    if(c >= 0 && e >=0)
    {
        euro -= e; 

        if ((centesimi - c) <= 0)
        {
            int cent = 0;
            cent = centesimi - c;

            do
            {

                --euro;
                cent += 100;

            }while (cent >=0 && cent <= 100);

            centesimi = cent;
        }
        else
        {
            centesimi -= c;
        }
    }
    else
    {
        cout << "valori negativi, reinserire" << endl;
    }
}

void ContoCorrente::AggiornaSaldo()
{
    int e , c;

    e = euro;
    c = centesimi;

    e = (e * interesse_annuo);
    c = (c * interesse_annuo);

    euro += e;

    if((centesimi + c) >= 100 )
    {
        euro += ((c + centesimi) / 100);

        centesimi = ((c + centesimi) % 100);
    }

}