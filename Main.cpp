#include <iostream>
#include <string>
#include "Hash.hpp"

using namespace std;

int main() {
    HashTableExtensivel ht(2);
    int opcao;
    int contadorVisualizacao = 1;

    do {
        cout << "\n======================================\n";
        cout << "    HASH TABLE EXTENSIVEL - MENU\n";
        cout << "======================================\n";
        cout << "1. Inserir elemento\n";
        cout << "2. Remover elemento\n";
        cout << "3. Buscar elemento\n";
        cout << "4. Exibir estrutura (terminal)\n";
        cout << "5. Gerar visualizacao (DOT + SVG)\n";
        cout << "6. Sair\n";
        cout << "======================================\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1: {
                int chave, valor;
                cout << "Digite a chave: ";
                cin >> chave;
                cout << "Digite o valor: ";
                cin >> valor;
                ht.insert(chave, valor);
                cout << "Elemento inserido com sucesso!\n";
                break;
            }
            case 2: {
                int chave;
                cout << "Digite a chave a remover: ";
                cin >> chave;
                ht.remover(chave);
                cout << "Elemento removido (se existia).\n";
                break;
            }
            case 3: {
                int chave, valor;
                cout << "Digite a chave a buscar: ";
                cin >> chave;
                if (ht.buscar(chave, valor)) {
                    cout << "Chave encontrada! Valor: " << valor << "\n";
                } else {
                    cout << "Chave nao encontrada.\n";
                }
                break;
            }
            case 4: {
                ht.display();
                break;
            }
            case 5: {
                string nomeDot = "dotFiles/exemplo" + to_string(contadorVisualizacao) + ".dot";
                string nomeSvg = "svgFiles/exemplo" + to_string(contadorVisualizacao) + ".svg";
                ht.gerarDot(nomeDot);
                
                string comando = "dot -Tsvg " + nomeDot + " -o " + nomeSvg;
                system(comando.c_str());
                
                cout << "Arquivos gerados:\n";
                cout << "  - " << nomeDot << "\n";
                cout << "  - " << nomeSvg << "\n";
                contadorVisualizacao++;
                break;
            }
            case 6:
                cout << "Saindo...\n";
                break;
            default:
                cout << "Opcao invalida!\n";
        }
    } while (opcao != 6);

    return 0;
}