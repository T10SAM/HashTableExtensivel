#ifndef BUCKET_HPP
#define BUCKET_HPP

struct Entry {
    int chave;
    int valor;
    bool ocupado;
    bool deletado;

    Entry() {
        ocupado = false;
        deletado = false;
    }
};

class Bucket {
public:
    int profundidadeLocal;
    int size;
    Entry *valueArr;

    Bucket(int profundidadeLocal, int size);

    bool inserir(int chave, int valor);
    bool buscar(int chave, int &valor);
    bool remover(int chave);

    bool cheio();
    bool vazio();
};

#endif
