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
    const int XXX = 23; //variabile di tipo intero costante

private: //i membri non sono accessibili dall'esterno della classe
    unsigned giorno;
    unsigned mese;
    unsigned anno;
    bool Bisestile() const; //metodo privato
    unsigned GiorniDelMese() const;
    bool Valida(); //lavora su i membri della classe non ha bisogno di parametri, metodo solo dichiarato la definizione è all'esterno, questo va nel .hpp
};