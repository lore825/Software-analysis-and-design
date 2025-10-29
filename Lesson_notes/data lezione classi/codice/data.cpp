#include <iostream>
#include "data.hpp"
using namespace std;



Data::Data() //definizione del metodo all'esterno della classe questo nel .cpp
{
    giorno = 1;
    mese = 1;
    anno = 1970;
}

Data::Data(unsigned g, unsigned m, unsigned a)
    :XXX(34) //inizializzatore per i membri della classe
{
    giorno = g;
    mese = m;
    anno = a;
    if (!Valida())
    {
        giorno = 1;
        mese = 1;
        anno = 1970;
    }
}


bool Data::Valida() //definizione del metodo all'esterno della classe questo nel .cpp
{
    return anno >= 1 && mese >= 1 && mese <= 12 && giorno >= 1 && giorno <= GiorniDelMese(); //controlli molto semplici
}

unsigned Data::GiorniDelMese() const//definizione del metodo all'esterno della classe questo nel .cpp
{
    if (mese == 4 || mese == 6 || mese == 9 || mese == 11)
        return 30;
    if (mese == 2)
    {
        if (Bisestile())
            return 29;
        else
            return 28;
    }
    else
        return 31;
}

bool Data::Bisestile() const//definizione del metodo all'esterno della classe questo nel .cpp
{
    return (anno % 4 == 0 && anno % 100 != 0) || (anno % 400 == 0);
}


void Data::Successiva() //definizione del metodo all'esterno della classe questo nel .cpp
{
    if (!Valida())
        return; //se la data non è valida non fa niente
    giorno++;
    if (giorno > GiorniDelMese())
    {
        giorno = 1;
        mese++;
        if (mese > 12)
        {
            mese = 1;
            anno++;
        }
    }
}

void Data::Precedente() //definizione del metodo all'esterno della classe questo nel .cpp
{
    if (giorno > 1)
    {
        giorno--;
    }
    else if (mese > 1)
    {
        mese--;
        giorno = GiorniDelMese();
    }
    else
    {
        anno--;
        mese = 12;
        giorno = 31;
    }
    
}


int Data::SommaGiorni(int n) //definizione del metodo all'esterno della classe questo nel .cpp
{
   unsigned i;
   if( n >= 0)
       for(i=0; i<n; i++)
           Successiva();
   else
       for(i=0; i>-n; i--)
           Precedente();
}

void Data::Stampa() //definizione del metodo all'esterno della classe questo nel .cpp
{
    cout << giorno << "/" << mese << "/" << anno << endl;
}


