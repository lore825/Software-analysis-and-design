#include <iostream>
using namespace std;

bool NumeriPrimi (int n);

int main()
{
    int n;
    cout << "inserisci il numero da valutare: ";
    cin >> n;

    if(NumeriPrimi(n))
    {
        cout << "Il numero è primo" << endl;
    }
    else
    {
        cout << "Il numero non è primo" << endl;
    }
    return 0;
}






bool NumeriPrimi (int n)
{
    if (n > 1)
    {
        for (int i = 2; i < n; i++)
        {
            if((n % i) == 0)
            {
                return false;
            }
        }
        
        return true;
    }

    return false;
}