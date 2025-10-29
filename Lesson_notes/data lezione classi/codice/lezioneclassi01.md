# Le classi in C++

*Le classi in C++* sono un'estensione degli struct del C.

```cpp

# include <math.h>
 struct Complesso
 {
  double re;
  double im;
};

struct Complesso c1, c2, c3;

c1.re = 2.3;
c1.im = 3.4;
c2.re = c1.re + 2;

c2 = c1;

// if (c1 == c2) non si può fare
```

in C++ abbiamo un estensione degli´struct, le classi.

Una classe è un modello (o template) che definisce come saranno fatti gli oggetti.
Descrive quali dati (campi) e quali funzioni (metodi) conterranno.

Incapsulamento: i campi e i metodi di una classe sono nascosti all'esterno della classe stessa.

In C è possibile definire due funzioni con lo stesso nome se hanno parametri diversi (sovraccarico delle funzioni).

Costruttore: funzione speciale che viene chiamata quando si crea un oggetto della classe. Ha lo stesso nome della classe e non ha tipo di ritorno.

Oggetto anonimo: oggetto che non viene mai usato, si usa solo per chiamare un metodo.
```cpp
c2 = 3.4; // sostituibile da c2 = Complesso(3.4);
```

```cpp
# include <cmath> // libreria del C
    class Complesso
    {
        double re;      //campo della classe
        double im;
        Complesso(double r, double i) {re = r} // costruttore della classe, si chiama come la classe stessa, può essere sovraccaricato.
        Complesso(double r) {´
        Complesso() 

        double Modulo() { return sqrt(re*re + im*im); } // Funzione di classe, chiamata anche metodo in C++. Non puoi invocarle senza un oggetto(x = Metodo())
        double Fase()
        {
            if (im > 0)
                return acos(re/Modulo());
            else
                return -acos(re/Modulo());
        }
        };

    Complesso c1(2.4, 1.2), c2, c3; // creazione degli oggetti, istanze della classe Complesso e li inizializzo
    double x, y;

    c1.re = 2.3;
    c1.im = 3.4;
    c2.re = c1.re + 2;

    x = c1.Modulo();
    y = c1.Fase();

    x = c1.Modulo();
    
```

# Parametri di default

```cpp

int F(int a, int b, int c);
x = F(2, 3, 4);
x = F(2); // da errore perché mancano i parametri

int F(int a, int b=0, int c=1); // b e c hanno un valore di default
x = F(2); // ok, b e c prendono i valori di default
x = F(2, 3); // ok, c prende il valore di default
```
Non posso definire un parametro in mezzo con valore di default e uno senza valore di default dopo.

```cpp
int F(int a=0, int b, int c=1); // errore
```
Posso definire solo il primo parametro con valore di default? 
No, tutti i parametri a destra devono avere un valore di default.

# Conversione implicita dei tipi
```cpp
a = b; // se a e b sono di tipi diversi, il compilatore converte b nel tipo di a
c2 = 3.4; // non funziona, non c'è una conversione implicita da double a Complesso.
```

# Definizione delle classi

```hpp
class Data 
{

public: 
    Data(); 
    Data(unsigned g, unsigned m, unsigned a); 
    bool Valida(); 
    unsigned GiorniDelMese();
    bool Bisestile(); 
    void Successiva();
    int SommaGiorni(int n);
    void Precedente(); 
    
    unsigned Giorno() { return giorno; } //metodo inline posso usare si Get che Set
    unsigned Mese() { return mese; }
    unsigned Anno() { return anno; }

private: 
    unsigned giorno;
    unsigned mese;
    unsigned anno;
};
```
Le classi in C++ lavorano su i membri della classe non hanno bisogno di parametri, il metodo è solo dichiarato mentre la definizione è all'esterno ovvero nel .hpp. Importante è l'uso di public e private.
public:
    -I membri sono accessibili dall'esterno della classe
private:
    -I membri non sono accessibili dall'esterno della classe

Vogliamo che i dati siano privati in scrittura ma pubblici in lettura utilizzaimo dei costruttori di default e dei metodi per leggere i dati; i metodi possono essere inline (definiti all'interno della classe) o definiti all'esterno della classe (nel .cpp).

```cpp
Data::Data() 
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
}


bool Data::Valida()
{
    return anno >= 1 && mese >= 1 && mese <= 12 && giorno >= 1 && giorno <= GiorniDelMese(); 
}

unsigned Data::GiorniDelMese() 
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

bool Data::Bisestile() 
{
    return (anno % 4 == 0 && anno % 100 != 0) || (anno % 400 == 0);
}


void Data::Successiva()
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

```
In questa parte si possono vedere i metodi definiti all'esterno della classe; per definire un metodo all'esterno della classe si usa la notazione :: (operatore di risoluzione dello scope) per specificare a quale classe appartiene il metodo.

```cpp
int main()
{
    Data d1(28, 2, 2020), d2;

    unsigned a;

    d1.Successiva();
    d1.Successiva();

    //d1.giorno = 34; //errore, giorno è privato
    //a = d1.giorno; //giorno è privato

    a = d1.Giorno(); // è valido perchè Giorno è pubblico

    cout << d1.Giorno();

    return 0;
}
```
In questa parte si può vedere l'uso della classe Data, si crea un oggetto di tipo Data e si usano i metodi della classe per manipolare i dati. Non è possibile accedere direttamente ai campi privati della classe. Si usano i metodi pubblici per accedere ai dati.