#include <iostream>
using namespace std;

void Piramide (int m);

int main()
{
    int n;
    cout << "Inserire un numero compreso tra 1 e 9: ";
    cin >> n;

    while (n < 1 || n > 9)
    {   
        cout << "Il valore inserito non è valido, reinserirlo: ";
        cin >> n;
    }
        
            

    Piramide(n);

    return 0;
}

void Piramide (int m)
{
    int i, j, k, x;

    for (i = 0; i <= m; i++)
    {
        for (j = 0; j < (m - i); j++)
        {
            cout << " ";
        }

        for (k = 1; k <= (m - j); k++)
        {
            cout << k;
        }

        for (x = (k-2); x >= 1; x--)
        {
            cout << x;
        }
        
        cout << endl;
    }

    
}