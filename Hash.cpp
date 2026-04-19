#include <iostream>
#include <fstream>
#include <set>
#include <cstdint>
#include "Hash.hpp"

using namespace std;

//Construtor
HashTableExtensivel::HashTableExtensivel(int tamanhoBucket){
    this->tamanhoBucket = tamanhoBucket;
    profundidadeGlobal = 1;

    int size = 1 << profundidadeGlobal; // 2^profundidadeGlobal

    bucketArr = new Bucket*[size];

    for(int i = 0; i < size; i++){
        bucketArr[i] = new Bucket(profundidadeGlobal, tamanhoBucket);
    }
}

// Funcao hash baseada em bits
int HashTableExtensivel::hash(int chave){
    return chave & ((1 << profundidadeGlobal) - 1);
}

// Duplica o diretorio quando necessario
void HashTableExtensivel::doubleArr(){
    int oldSize = 1 << profundidadeGlobal;
    int newSize = oldSize * 2;

    Bucket **novoArr = new Bucket*[newSize];

    // Copia referencias dos buckets
    for(int i = 0; i < oldSize; i++){
        novoArr[i] = bucketArr[i];
        novoArr[i + oldSize] = bucketArr[i];
    }

    delete[] bucketArr;
    bucketArr = novoArr;

    profundidadeGlobal++;
}

// Split de bucket para quando ocorrer overflow
void HashTableExtensivel::split(int index){
    Bucket *bucketAntigo = bucketArr[index];
    int ProfundidadeLocal = bucketAntigo->profundidadeLocal;

    // Caso necessario, deve-se dobrar o diretorio
    if(ProfundidadeLocal == profundidadeGlobal){
        doubleArr();
    }

    // Cria novo Bucket
    Bucket *novoBucket = new Bucket(ProfundidadeLocal + 1, tamanhoBucket);
    bucketAntigo->profundidadeLocal++;

    int mask = (1 << bucketAntigo->profundidadeLocal) - 1;

    // Necessario redistribuir as referencias no diretorio
    for(int i = 0; i < (1 << profundidadeGlobal); i++){
        if(bucketArr[i] == bucketAntigo && (i & mask) != (index & mask)){
            bucketArr[i] = novoBucket;
        }
    }

    Entry *temp = new Entry[tamanhoBucket];

    // Copia e limpa bucket antigo
    for(int i = 0; i < tamanhoBucket; i++){
        temp[i] = bucketAntigo->valueArr[i];
        bucketAntigo->valueArr[i].ocupado = false;
        bucketAntigo->valueArr[i].deletado = false;
    }

    // Apos copiar e limpar o bucket, eh necessario reinserir os elementos.
    for(int i = 0; i < tamanhoBucket; i++){
        if(temp[i].ocupado && !temp[i].deletado){
            insert(temp[i].chave, temp[i].valor);
        }
    }

    delete[] temp;
}

void HashTableExtensivel::fusao(int index){
    Bucket *bucket = bucketArr[index];

    if(bucket->profundidadeLocal == 0)
        return;

    int ProfundidadeLocal = bucket->profundidadeLocal;

    // Calcula bucket irmao
    int indexIrmao = index ^ (1 << (ProfundidadeLocal - 1));

    Bucket * irmao = bucketArr[indexIrmao];

    // Condicoes para fundir o bucket atual e o seu irmao
    if(irmao == bucket) return;
    if(irmao->profundidadeLocal != ProfundidadeLocal) return;
    if(!bucket->vazio()) return;

    irmao->profundidadeLocal--;

    int mask = (1 << irmao->profundidadeLocal) - 1;

    // Atualiza diretorio
    for(int i = 0; i < (1 << profundidadeGlobal); i++){
        if(bucketArr[i] == bucket){
            if((i & mask) == (indexIrmao & mask)){
                bucketArr[i] = irmao;
            }
        }
    }

    delete bucket;

    reduzirDiretorio();
}

void HashTableExtensivel::reduzirDiretorio(){
    // Verifica se algum bucket ainda usa profundidade global
    for(int i = 0; i < (1 << profundidadeGlobal); i++){
        if(bucketArr[i]->profundidadeLocal == profundidadeGlobal){
            return; // Nao pode reduzir
        }
    }

    int newSize = 1 << (profundidadeGlobal - 1);

    Bucket **novoArr = new Bucket*[newSize];

    for(int i = 0; i < newSize; i++){
        novoArr[i] = bucketArr[i];
    }

    delete[] bucketArr;
    bucketArr = novoArr;

    profundidadeGlobal--;
}

void HashTableExtensivel::insert(int chave, int valor){
    int index = hash(chave);

    if(!bucketArr[index]->inserir(chave, valor)){
        split(index);
        insert(chave, valor);
    }
}

bool HashTableExtensivel::buscar(int chave, int &valor){
    int index = hash(chave);
    return bucketArr[index]->buscar(chave, valor);
}

void HashTableExtensivel::remover(int chave){
    int index = hash(chave);

    if(bucketArr[index]->remover(chave)){
        if(bucketArr[index]->vazio()){
            fusao(index);
        }
    }
}

// Exibe hash no terminal
void HashTableExtensivel::display(){
    cout << "\n--- DIRETORIO ---\n";
    cout << "[Profundidade Global=" << this->profundidadeGlobal << "] " << endl;

    for(int i = 0; i < (1 << profundidadeGlobal); i++){
        cout << i << ": ";

        Bucket *b = bucketArr[i];

        cout << "[Profundidade Local=" << b->profundidadeLocal << "] ";

        for(int j = 0; j < tamanhoBucket; j++){
            if(b->valueArr[j].ocupado && !b->valueArr[j].deletado){
                cout << "("
                     << b->valueArr[j].chave << ","
                     << b->valueArr[j].valor << ") ";
            }
        }
        cout << endl;
    }
}

void HashTableExtensivel::gerarDot(const std::string& nomeArquivo) {
    std::ofstream arquivo(nomeArquivo);

    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir arquivo: " << nomeArquivo << std::endl;
        return;
    }

    int dirSize = 1 << profundidadeGlobal;

    arquivo << "digraph HashTableExtensivel {\n";
    arquivo << "    rankdir=LR;\n";
    arquivo << "    node [shape=record, fontname=\"Courier New\"];\n\n";

    arquivo << "    diretorio [style=filled, fillcolor=lightblue, label=\"{"
            << "Diretorario | PG = " << profundidadeGlobal << " | {";

    for (int i = 0; i < dirSize; i++) {
        if (i > 0) arquivo << " | ";
        arquivo << "<d" << i << "> " << i;
    }
    arquivo << "}}\"];\n\n";

    std::set<Bucket*> visitados;

    for (int i = 0; i < dirSize; i++) {
        Bucket* b = bucketArr[i];

        if (visitados.find(b) != visitados.end())
            continue;

        visitados.insert(b);

        uintptr_t id = (uintptr_t)b;

        arquivo << "    bucket_" << id
                << " [style=filled, fillcolor=lightyellow, label=\"{"
                << "PL = " << b->profundidadeLocal << " | {";

        for (int j = 0; j < tamanhoBucket; j++) {
            if (j > 0) arquivo << " | ";

            if (b->valueArr[j].ocupado && !b->valueArr[j].deletado) {
                arquivo << "chave:" << b->valueArr[j].chave
                        << " val:" << b->valueArr[j].valor;
            } else {
                arquivo << "[ vazio ]";
            }
        }

        arquivo << "}}\"];\n";
    }

    arquivo << "\n";

    for (int i = 0; i < dirSize; i++) {
        uintptr_t id = (uintptr_t)bucketArr[i];
        arquivo << "    diretorio:d" << i << " -> bucket_" << id << ";\n";
    }

    arquivo << "}\n";
    arquivo.close();

    std::cout << "Arquivo DOT gerado: " << nomeArquivo << std::endl;
}
