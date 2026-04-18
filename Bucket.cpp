#include "Bucket.hpp"

//Construtor
Bucket::Bucket(int profundidadeLocal, int size){
    this->profundidadeLocal = profundidadeLocal;
    this->size = size;
    valueArr = new Entry[size];
}

bool Bucket::inserir(int chave, int valor){
    int index = chave % size; // operação de mod(%) pelo tamanho do bucket

     // Percorre o bucket tentando encontrar posição livre, por sondagem linear + 1
    for(int i = 0; i < size; i++){
        int idx = (index + i) % size;

        if(!valueArr[idx].ocupado || valueArr[idx].deletado){
            valueArr[idx].chave = chave;
            valueArr[idx].valor = valor;
            valueArr[idx].ocupado = true;
            valueArr[idx].deletado = false;
            return true; // Inserção realizada
        }
    }
    return false; // Bucket cheio
}

bool Bucket::buscar(int chave, int &valor){
    int index = chave % size;

    for(int i = 0; i < size; i++){
        int idx = (index + i) % size;

        // Se encontrar posição nunca ocupada, então a chave não existe
        if(!valueArr[idx].ocupado)
            return false;

        if(valueArr[idx].ocupado && !valueArr[idx].deletado && valueArr[idx].chave == chave){
            valor = valueArr[idx].valor;
            return true;
        }
    }
    return false;
}

bool Bucket::remover(int chave){
    int index = chave % size;

    for(int i = 0; i < size; i++){
        int idx = (index + i) % size;

        if(!valueArr[idx].ocupado)
            return false;

        if(valueArr[idx].ocupado && !valueArr[idx].deletado && valueArr[idx].chave == chave){
            valueArr[idx].deletado = true;
            return true;
        }
    }
    return false;
}

bool Bucket::cheio(){
    for(int i = 0; i < size; i++){
        // Se existir posição livre ou deletada, então não está cheio
        if(!valueArr[i].ocupado || valueArr[i].deletado)
            return false;
    }
    return true;
}

bool Bucket::vazio(){
    for(int i = 0; i < size; i++){
        // Caso exista elemento válido, então não está vazio
        if(valueArr[i].ocupado && !valueArr[i].deletado)
            return false;
    }
    return true;
}
