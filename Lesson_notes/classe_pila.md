# Classe pila

La classe `Pila` rappresenta una struttura dati di tipo pila (stack) che segue il principio LIFO (Last In, First Out). Gli elementi possono essere aggiunti o rimossi solo dalla cima della pila.

operazioni principali:

- "push(elemento)": Aggiunge un elemento alla cima della pila.
- "pop()": Rimuove e restituisce l'elemento dalla cima della pila.
- "top()": Restituisce l'elemento in cima alla pila senza rimuoverlo.
- "is_empty()": Verifica se la pila è vuota.

```cpp

class Pila 
{
public:
    Pila(); // costruttore
    void push(int e);
    void pop();
    int top() const;
    bool is_empty() const;

private:


};



Pila p; // crea una pila vuota
p.Push(10); // aggiunge l'elemento 10 alla cima della pila
p.Push(20);
p.Push(30); // la pila ora contiene 10, 20, 30 (30 è in cima) 

p.Pop(); // rimuove l'elemento in cima (20)
cout << p.Top(); // stampa l'elemento in cima (20)
```

Passiamo alla parte privata delle classe.
Caratteristica che la pila non ha un dimensione fissata ma può crescere dinamicamente. Non posso allocare un array di dimensione fissa.
Soluzione -> alloco un vettore lungo per esempio 100 elementi e tengo traccia del numero di elementi effettivi nella pila se gli elementi sforano raddoppio per esempio la dimensione del vettore.
Questo procedimento deve avvenire quando faccio la push e la pila è piena, deve essere nascosto all'utente.

```cpp
class Pila 
{
public:
    Pila(); // costruttore
    void Push(int e);
    void Pop() { top--; };
    int Top() const { return vet[top]; };
    bool Is_empty() const { return top == -1; };

private:
    int* vet;
    int dim; // dimensione del vettore
    int top;


};

Pila::Pila ()
{
    dim = 100;
    vet = new int[dim];
    top = -1;
}

Pila::Push (int e)
{
    if (top == dim -1)
    {
        int* aux_vet;
        aux_vet = new int[dim * 2];

        for (int i = 0; i <= top; i++)
        {
            aux_vet[i] = vet[i];
        }

        delete[] vet;
        vet = aux_vet;
        dim *= 2;
    }

    top++;
    vet[top] = e;
}
```

Abbiamo messo nella classe privata un puntatore ad interi `vet` che punta al vettore che contiene gli elementi della pila, una variabile `dim` che indica la dimensione del vettore e una variabile `top` che indica l'indice dell'ultimo elemento inserito nella pila. A questo punto abbiamo implementato il metodo Push che è l'unica operazione che andando ad inserire un elemento potrebbe far sforare la pila. Per ovviare a questo problmea abbiamo controllato che se la pila è piena (top == dim -1) allora dobbiamo creare un nuovo vettore di dimensione doppia, copiare gli elementi dal vecchio vettore al nuovo, eliminare il vecchio vettore e aggiornare il puntatore vet e la dimensione dim. Infine inseriamo l'elemento nella pila incrementando top e assegnando l'elemento alla posizione vet[top].

## Operatori di debugging lettura e scrittura

Per facilitare il debugging della classe Pila possiamo sovraccaricare gli operatori di input e output per leggere e scrivere gli elementi della pila.

```cpp

class Pila 
{
    friend ostream& operator << (ostream& os, const Pila& p);
    friend istream& operator >> (istream& is, Pila& p);

public:
    Pila(); // costruttore
    void Push(int e);
    void Pop() { top--; };
    int Top() const { return vet[top]; };
    bool Is_empty() const { return top == -1; };

private:
    int* vet;
    int dim; // dimensione del vettore
    int top;


};


//(3, -5, 17)
//()

ostream& operator<<(ostream& os, const Pila& p)
{
    os << "(";

    for (int i = 0; i < p.top; i++) //scrivo p.top perche è una funzione esterna alla classe
        os << p.vet[i] << ", ";
    
    if (p.top != -1)
        os << p.vet[p.top];
    
    os << ")";

    return os;
}

istream& operator >> (istream& is, Pila& p)
{
    char ch;
    int e;

    p.top = -1; //svuoto la pila
    is >> ch; //leggo '('
    ch = is.peek(); //guardo il prossimo carattere senza consumarlo

    if (ch != ')')
    {
        do
        {
            is >> e >> ch;
            p.Push(e);
        }
        while (ch != ')');
    }
    else
    {
        is >> ch; //leggo ')'
    }

    return is;
}



```

Io ho la libraria iostream che mi fornisce gli stream di input e output. In questa libreria ci sono le classi istream e ostream, in queste due classi sono presenti gli operatori in input e output ">>" e "<<" che però accettano solo dei tipi di dato standard che sono presenti nella classe iostream. Se voglio usare questi operatori per fare input e output di dati che non sono standard ma che appartengono ad una calsse definita da me devo sovraccaricare questi operatori, grazie ad operator mentre con friend riesco ad accedere ai membri privati della classe.
Per leggere un carattere ci sono tre possibilità:

-is >> ch; leggo e consumo il carattere solo significativi (per esempio spazi bianchi vengono saltati).
-ch = is.get(); leggo e consumo il carattere anche se non significa niente.
-ch = is.peek(); guardo il prossimo carattere senza consumarlo;
