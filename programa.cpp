#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Ingrese la cantidad de numeros: ";
    cin >> n;

    int suma = 0, num;
    for (int i = 0; i < n; i++) {
        cout << "Numero " << i + 1 << ": ";
        cin >> num;
        suma += num;
    }

    cout << "La suma total es: " << suma << endl;
    return 0;
}
