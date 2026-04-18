#include <iostream>
#include "Hash.hpp"

using namespace std;

int main() {
    // Bucket pequeno para forçar splits rapidamente
    HashTableExtensivel ht(2);

    cout << "=== INSERCAO ===\n";

    ht.insert(1, 100);
    ht.insert(2, 100);
    ht.insert(3, 50);
    ht.insert(4, 200);
    ht.insert(5, 150);
    ht.insert(6, 100);
    ht.insert(7, 150);
    ht.insert(8, 200);
    ht.insert(9, 250);

    ht.display(); // importante para visualizar estrutura

    cout << "=== Remoção ===\n";

    ht.remover(5);
    ht.display();

    /*
    cout << "\n=== BUSCA ===\n";

    int value;

    if (ht.buscar(5, value))
        cout << "Chave 5 encontrada com valor: " << value << endl;
    else
        cout << "Chave 5 nao encontrada\n";

    if (ht.buscar(2, value))
        cout << "Chave 2 encontrada com valor: " << value << endl;
    else
        cout << "Chave 2 nao encontrada\n";

    cout << "\n=== REMOCAO ===\n";

    ht.remover(5);
    ht.remover(7);

    ht.display();

    cout << "\n=== BUSCA APOS REMOCAO ===\n";

    if (ht.buscar(5, value))
        cout << "Chave 5 encontrada com valor: " << value << endl;
    else
        cout << "Chave 5 nao encontrada\n";

    cout << "\n=== INSERCAO APOS REMOCAO ===\n";

    ht.insert(21, 210);
    ht.insert(25, 250);

    ht.display();

    */
    return 0;
}
