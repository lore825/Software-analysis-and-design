# Overloading degli operatori in C++

```cpp
complessi c1, c2, c3;

c3 = c1 + c2; // Utilizza l'operatore + sovraccaricato

```
Al posto di definire delle funzioni sovraccarchiamo gli operatori stessi. 
Non sempre ha senso farlo per tutti gli operatori, ma per quelli più comuni come +, -, *, /, =, <<, >>, devo dare gli operandi che gli operatori richiedono.

# Overloading nella classe Data

```cpp
Data d1(20, 3, 2025), d2;

//incrementare di un giorno -> data successiva 
d1++;
d1--;

//scrivere in una data una data più un intero o posso sottrarre le date
d1 = d2 + 5; // aggiungo 5 giorni a d2
a = d1 - d2; // calcolo la differenza in giorni tra d1 e d2
d1 += 10; // lo posso usare al posto di s1.SommaGiorni(10);


// vorrei vedere se le date sono uguali o diverse
if (d1 < d2)
```
Applichiamo l'overloading degli operatori alla classe Data vista in precedenza.

```hpp
class Data 
{

public: 
    Data(); 
    Data(unsigned g, unsigned m, unsigned a); 

    void operator++(); // prefisso
    void operator--(); // prefisso
    void operator+=(int n);
    Data operator+(int n) const; // somma un intero ad una data senza cambiare la data originale

    unsigned Giorno() const { return giorno; } 
    unsigned Mese() const { return mese; }
    unsigned Anno() const { return anno; }
    void Stampa();

private: 
    unsigned giorno;
    unsigned mese;
    unsigned anno;
    bool Bisestile() const; 
    unsigned GiorniDelMese() const;
    bool Valida(); 
};

```

gli operatori ++ e -- sono definiti come metodi della classe Data, senza parametri e senza valore di ritorno. e permettono di incrementare o decrementare la data di un giorno usando solo ++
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


void Data::operator++()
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

void Data::operator--()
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


int Data::operator+=(int n)
{
   unsigned i;
   if( n > 0)
       for(i=0; i<n; i++)
           ++(*this);
   else
       for(i=0; i>-n; i--)
           --(*this); // uso *this per riferirmi all'oggetto 
}

Data Data::operator+(int n) const
{
    Data d = *this; // creo una copia dell'oggetto corrente

    unsigned i;

    if( n > 0)
       for(i=0; i<n; i++)
           ++d;
    else
       for(i=0; i>-n; i--)
           --d;

    return d; // ritorno la nuova data
}

void Data::Stampa() 
{
    cout << giorno << "/" << mese << "/" << anno << endl;
}


```

"this" è il puntatore implicito al'oggetto su cui viene chiamato il metodo, mentre *this è l'oggetto stesso.

Posso sostituire "* ." con l'operatore "->", mi porta dal puntatore all'oggetto a cui punta.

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

    d2 = d2 + 30; // somma 30 giorni a d2 senza modificare d2 è uguale a scrivere d2.operator+(30) ma mi basta scrivere l'operatore +

    int n;
    do
    {
        d.Stampa();
        cout << "Quanti giorni vuoi sommare (0 per terminare)? ";
        cin >> n;
        d += n;
        
    } while (n != 0);

    return 0;
    
}
```

Nel driver d += n chiama il metodo operator+= della classe Data, passando n come argomento e quindi somma n giorni alla data d.
