#include <iostream>
#include <string>
#include "Hash.hpp"

using namespace std;

void limparTela() {
    system("clear");
}

void esperarEnter() {
    cout << "\nPressione Enter para continuar...";
    cin.ignore();
    cin.get();
    limparTela();
}

int main() {
    HashTableExtensivel ht(2);
    int opcao;
    int contadorVisualizacao = 1;

    do {
        cout << "\n";
        cout << "========================================\n";
        cout << "       HASH TABLE EXTENSIVEL - MENU\n";
        cout << "========================================\n\n";
        cout << "1. Inserir elemento\n";
        cout << "2. Remover elemento\n";
        cout << "3. Buscar elemento\n";
        cout << "4. Exibir estrutura (terminal)\n";
        cout << "5. Gerar visualizacao (DOT + SVG) e ver no terminal\n";
        cout << "6. Sair\n";
        cout << "\n========================================\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1: {
                limparTela();
                int chave, valor;
                cout << "=== INSERIR ELEMENTO ===\n\n";
                cout << "Digite a chave: ";
                cin >> chave;
                cout << "Digite o valor: ";
                cin >> valor;
                ht.insert(chave, valor);
                cout << "\nElemento inserido com sucesso!\n";
                esperarEnter();
                break;
            }
            case 2: {
                limparTela();
                int chave;
                cout << "=== REMOVER ELEMENTO ===\n\n";
                cout << "Digite a chave a remover: ";
                cin >> chave;
                ht.remover(chave);
                cout << "\nElemento removido (se existia).\n";
                esperarEnter();
                break;
            }
            case 3: {
                limparTela();
                int chave, valor;
                cout << "=== BUSCAR ELEMENTO ===\n\n";
                cout << "Digite a chave a buscar: ";
                cin >> chave;
                if (ht.buscar(chave, valor)) {
                    cout << "\nChave encontrada! Valor: " << valor << "\n";
                } else {
                    cout << "\nChave nao encontrada.\n";
                }
                esperarEnter();
                break;
            }
            case 4: {
                limparTela();
                cout << "=== ESTRUTURA ATUAL ===\n\n";
                ht.display();
                esperarEnter();
                break;
            }
            case 5: {
                limparTela();
                cout << "=== GERAR VISUALIZACAO ===\n\n";

                string nomeDot = "dotFiles/exemplo" + to_string(contadorVisualizacao) + ".dot";
                string nomeSvg = "svgFiles/exemplo" + to_string(contadorVisualizacao) + ".svg";
                string nomePng = "pngFiles/exemplo" + to_string(contadorVisualizacao) + ".png";
                ht.gerarDot(nomeDot);

                string comandoSvg = "dot -Tsvg " + nomeDot + " -o " + nomeSvg;
                system(comandoSvg.c_str());

                string comandoPng = "rsvg-convert -o " + nomePng + " " + nomeSvg;
                system(comandoPng.c_str());

                cout << "Arquivos gerados:\n";
                cout << "  - SVG: " << nomeSvg << "\n";
                cout << "  - PNG: " << nomePng << "\n\n";

                string comandoViu = "viu " + nomePng + " 2>/dev/null";
                int result = system(comandoViu.c_str());

                if (result != 0) {
                    cout << "\nviu nao instalado.\n";
                    cout << "Visualize o SVG em: " << nomeSvg << "\n";
                }

                contadorVisualizacao++;
                esperarEnter();
                break;
            }
            case 6:
                limparTela();
                cout << "Saindo...\n";
                break;
            default:
                limparTela();
                cout << "Opcao invalida!\n";
                esperarEnter();
        }
    } while (opcao != 6);

    return 0;
}