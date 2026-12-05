# Comparação de projeções ortográfica e em perspectiva na percepção de profundidade em cenas tridimensionais

Este repositório contém a implementação de referência e os resultados experimentais desenvolvidos para o artigo **"Comparação de projeções ortográfica e em perspectiva na percepção de profundidade em cenas tridimensionais"**, na área de Computação Gráfica. Consiste em um renderizador desenvolvido em C++ (`main.cpp`) capaz de gerar imagens sintéticas a partir de arquivos de descrição de cena, explorando conceitos como projeção, oclusão e perspectiva linear.

---

## Estrutura do Repositório

```text
├── blender_files/          # Arquivos fonte (.blend) utilizados para modelagem/referência das cenas
├── cenas/                  # Diretórios contendo os arquivos de entrada e as imagens renderizadas
│   ├── 01-apenas_projecao/ # Experimentos focados apenas em projeção
│   ├── 02-oclusao/         # Experimentos envolvendo cálculo de oclusão/visibilidade
│   └── 03-perspectiva-linear/ # Experimentos com perspectiva linear
├── commands/               # Scripts auxiliares para configuração, compilação e execução
│   ├── install_deps.sh     # Instalação de dependências do sistema (apenas Linux)
│   ├── build.sh            # Script de compilação e execução
│   └── run_and_build.sh    # Automação completa de build e renderização
├── docs/                   # Documentação adicional, anotações ou rascunhos do artigo
├── cena.txt                # Arquivo de exemplo contendo a descrição de uma cena
├── main.cpp                # Código-fonte principal do renderizador
├── main_legacy.cpp         # Versão anterior/legada do código (mantida para histórico)
└── stb_image_write.h       # Biblioteca header-only para exportação das imagens geradas
```

---

## Pré-requisitos e Instalação

Certifique-se de estar em um ambiente Linux/Unix (ou WSL) com permissões para executar shell scripts.

1. **Conceda permissão de execução aos scripts:**
   ```sh
   chmod +x ./commands/install_deps.sh
   chmod +x ./commands/build.sh
   chmod +x ./commands/run_and_build.sh
   ```

2. **Instale as dependências necessárias:**
   ```sh
   ./commands/install_deps.sh
   ```

---

## Compilar e Executar

Você pode compilar e rodar o renderizador utilizando o script `build.sh` (ou `run_and_build.sh`), passando o arquivo de cena desejado e as flags de configuração:

```sh
./renderer <file_name> --prefix=XXXX --grid --rotation=0,0
```

### Parâmetros Disponíveis

| Parâmetro / Flag | Descrição | Exemplo |
| :--- | :--- | :--- |
| `<file_name>` | Caminho para o arquivo `.txt` contendo a descrição da cena. | `cena.txt` |
| `--prefix=XXXX` | *(Opcional)* Prefixo utilizado para nomear os arquivos de imagem de saída. | `--prefix=teste01` |
| `--grid` | *(Opcional)* Habilita a renderização de uma grade de referência na imagem. | `--grid` |
| `--rotation=X,Y` | *(Opcional)* Define os ângulos de rotação da câmera/cena nos eixos. | `--rotation=0,0` |

### Exemplo de Uso

Input:
```sh
./commands/build.sh cena.txt --prefix=exp01 --grid --rotation=15,30
```

Output:
```sh
exp01_orthographic.jpg
exp01_perspective.jpg
```

---

## Formato do Arquivo de Input

O arquivo de entrada define os objetos, posição, cor e escala:

```text
<N>
<w>(<x>,<y>,<z>)(<r>,<g>,<b>,<a>)(<s>)
```

Onde a primeira linha contém o número de objetos (linhas subsequentes), que são declarados no formato `<w>(<x>,<y>,<z>)(<r>,<g>,<b>,<a>)(<s>)`:

- `w` -> O tipo do objeto (SQUARE,TRIANGLE,CIRCLE)
- `x` -> Coordenada X
- `y` -> Coordenada Y
- `x` -> Coordenada Z
- `r` -> vermelho
- `g` -> verde
- `b` -> azul
- `a` -> alpha
- `s` -> escala

---

## Contato

* **Bruno Santana Andrade** - [brunosana@academico.ufs.br]
* Link do Artigo: <Não possui link ainda>