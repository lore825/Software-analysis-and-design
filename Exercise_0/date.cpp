#include <iostream>
using namespace std;

void DataPrecedente (unsigned &giorno, unsigned &mese, unsigned &anno);
bool DataValida (unsigned giorno, unsigned mese, unsigned anno);
unsigned GiornoDelMese (unsigned mese, unsigned anno);
bool Bisestile (unsigned a);


int main()
{
    unsigned giorno, mese, anno;
    cout << "inserisci la data (gg mm aaaa): ";
    cin >> giorno >> mese >> anno;

    if(DataValida(giorno, mese, anno))
    {
        cout << "La data è valida" << endl; 

        DataPrecedente (giorno, mese, anno);
        
        cout << "La data precedente è: " << giorno << "/" << mese << "/" << anno << endl;
    }
    else
    {
        cout << "La data non è valida" << endl;
    }

   

    return 0;
}

void DataPrecedente (unsigned &giorno, unsigned &mese, unsigned &anno)
{
    if(giorno != 1)
    {
        giorno--;
    }
    else if (mese != 1)
    {
        mese--;
        giorno = GiornoDelMese(mese, anno);
       
    }
    else if (anno > 1)
    {
        mese = 12;
        anno--;
        giorno = GiornoDelMese(mese, anno);
    }

}

bool DataValida (unsigned giorno, unsigned mese, unsigned anno)
{
    return anno >= 1 && mese <=12 && giorno >=1 && giorno <= GiornoDelMese(mese, anno);
}

unsigned GiornoDelMese (unsigned mese, unsigned anno)
{
    if(mese == 11 || mese == 4 || mese == 9 || mese == 6)
    {
        return 30;
    }
    else if(mese == 2)
    {
        if(Bisestile(anno))
        {
            return 29;
        }
        else
        {
            return 28;
        }
    }
    else
    {
        return 31;
    }
}

bool Bisestile (unsigned a)
{
    if(a % 4 != 0)
    {
        return false;
    }
    else if(a % 100 != 0)
    {
        return true;
    }
    else if(a % 400 != 0)
    {
        return false;
    }
    else
    {
        return true;
    }
}
