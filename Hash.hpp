#ifndef HASH_HPP
#define HASH_HPP

#include <string>
#include "Bucket.hpp"

class HashTableExtensivel {
private:
    int profundidadeGlobal;
    int tamanhoBucket;
    Bucket **bucketArr;

    int hash(int chave);
    void doubleArr();
    void split(int index);
    void fusao(int index);
    void reduzirDiretorio();


public:
    HashTableExtensivel(int tamanhoBucket);

    void insert(int chave, int valor);
    bool buscar(int chave, int &valor);
    void remover(int chave);

    void display();
    void gerarDot(const std::string& nomeArquivo);
};

#endif
