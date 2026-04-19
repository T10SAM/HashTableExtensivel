# Hash Table Extensivel

Implementacao de uma Hash Table Extensivel em C++ com visualizacao Graphviz.

## Requisitos

- g++ (compilador C++11 ou superior)
- graphviz (para gerar arquivos SVG)

### Instalacao dos Requisitos

** Debian/Ubuntu: **
```bash
sudo apt install g++ graphviz
```

** Fedora/RHEL: **
```bash
sudo dnf install gcc-c++ graphviz
```

** Arch Linux: **
```bash
sudo pacman -S gcc graphviz
```

** macOS: **
```bash
brew install gcc graphviz
```

** Windows (winget): **
```bash
winget install GNU.GCC
winget install Graphviz.Graphviz
```

**Nota para Windows:** Para visualizacao no terminal (viu), e necessario ter o rsvg-convert. No Windows, pode ser necessario usar o WSL (Windows Subsystem for Linux) ou compilar o projeto no WSL.

** Windows (chocolatey): **
```bash
choco install gcc graphviz
```

** Opcional - viu (visualizador de imagens no terminal): **
```bash
cargo install viu
```

## Compilacao

```bash
g++ -o hash Main.cpp Hash.cpp Bucket.cpp
```

## Execucao

```bash
./hash
```

## Menu

1. **Inserir elemento** - Adiciona par chave/valor na tabela hash
2. **Remover elemento** - Remove elemento pela chave
3. **Buscar elemento** - Procura chave e exibe o valor
4. **Exibir estrutura** - Mostra a tabela no terminal
5. **Gerar visualizacao** - Gera DOT + SVG e visualiza no terminal (se viu instalado)
6. **Sair** - Encerra o programa

## Arquivos Gerados

- `dotFiles/` - Arquivos .dot (Graphviz texto)
- `svgFiles/` - Arquivos .svg (visualizacao vetorial)
- `pngFiles/` - Arquivos .png (imagem rasterizada para viu)

## Estrutura do Projeto

```
HashTableExtensivel/
├── Hash.hpp       - Definicao da classe HashTableExtensivel
├── Hash.cpp       - Implementacao dos metodos
├── Bucket.hpp    - Definicao da classe Bucket
├── Bucket.cpp    - Implementacao dos metodos
├── Main.cpp      - Menu interativo
├── README.md    - Este arquivo
├── dotFiles/    - Arquivos .dot gerados
├── svgFiles/    - Arquivos .svg gerados
└── pngFiles/    - Arquivos .png gerados (para viu)
```