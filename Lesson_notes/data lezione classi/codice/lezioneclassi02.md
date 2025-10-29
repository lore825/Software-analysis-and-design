Lo si mette nel data.cpp


```cpp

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

unsigned Data::GiorniDelMese() //definizione del metodo all'esterno della classe questo nel .cpp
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

bool Data::Bisestile() //definizione del metodo all'esterno della classe questo nel .cpp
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


```
Lo si mette nel file header data.hpp

```hpp
class Data //definizione della classe che contine i membri e i metodi
{

public: //i membri sono accessibili dall'esterno della classe
    Data(); 
    Data(unsigned g, unsigned m, unsigned a); 
    void Successiva();
    int SommaGiorni(int n);
    void Precedente(); //metodo che prende un numero intero come parametro
    //per vedere i dati quindi averli pubblici in lettura e privati in scrittura uso i lookup
    unsigned Giorno() const { return giorno; } //metodo inline posso usare si Get che Set
    unsigned Mese() const { return mese; }
    unsigned Anno() const { return anno; }
    void Stampa();

private: //i membri non sono accessibili dall'esterno della classe
    unsigned giorno;
    unsigned mese;
    unsigned anno;
    bool Bisestile() const; //metodo privato
    unsigned GiorniDelMese() const;
    bool Valida(); //lavora su i membri della classe non ha bisogno di parametri, metodo solo dichiarato la definizione è all'esterno, questo va nel .hpp
};
```
Lo si mette nel file driver
```cpp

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
```

# Passaggio dei dati

I parametri possono essere passati ai metodi in diversi modi: per valore, per riferimento, per riferimento costante.

Il riferimento costate è utile quando si vuole evitare di copiare oggetti di grandi dimensioni (ad esempio oggetti di classi complesse) ma non si vuole permettere al metodo di modificare l'oggetto passato come parametro.

Es.

```cpp
int F (const A& a)
{   
    a.G(); //uso a ma non lo modifico
    A b;

    x = F(b); //passo b per riferimento costante
}
```
# Valori restituiti per riferimento

```cpp

int Max (int v[], unsigned n)
{
    unsigned i, m = 0;

    for (i = 1; i < n; i++)
        if (v[i] > v[m])
            m = i;
    return v[m];
} 

int w[100] = {23, 45, 12, 67, 34};
int a;



a = Max(w, 50); 

Max(w, 50) = 13; 
```
Questo non ha senso ma in c++ posso fare una cosa particolare

```cpp

int& Max (int v[], unsigned n)
{
    unsigned i, m = 0;

    for (i = 1; i < n; i++)
        if (v[i] > v[m])
            m = i;
    return v[m];
} 

int w[100] = {23, 45, 12, 67, 34};
int a;



a = Max(w, 50); 

Max(w, 50) = 13; 
```

In questo modo posso usare la funzione Max sia per leggere il valore massimo che per modificarlo. Perche viene passata la funzione mi restituisce l'allocazione del valore massimo del vettore quindi in "a c'è l'indirizzo di w[m]" mentre in "Max(w, 50) = 13;" vado a modificare il valore di w[m] direttamente.







