usar "gcc -o main main.c -lrt" para compilar o código

# Simulador de Sistema de Arquivos em C

## 1. Descrição do Projeto

Este projeto implementa um simulador conceitual de sistema de arquivos desenvolvido em linguagem C. O objetivo principal é representar, de forma didática, como um sistema operacional pode organizar arquivos, diretórios, permissões de acesso, metadados e blocos de dados em disco.

O simulador não manipula diretamente os arquivos reais do sistema operacional. Em vez disso, todas as operações são realizadas em memória, por meio de estruturas de dados próprias. Dessa forma, comandos como `touch`, `cat`, `echo`, `rm`, `cp`, `mv`, `mkdir`, `cd`, `chmod` e `stat` são simulados internamente.

O projeto utiliza conceitos importantes da disciplina de Sistemas Operacionais, como:

* File Control Block (FCB);
* inode simulado;
* estrutura hierárquica de diretórios;
* permissões RWX para proprietário, grupo e outros;
* gerenciamento de arquivos;
* alocação de blocos em disco;
* uso de ponteiros e structs em C;
* organização eficiente por árvore B.

---

## 2. Integrantes

* Vinicius Pereira
* Thiago Pacheco

---

## 3. Estrutura Geral do Projeto

A estrutura principal do projeto é composta por arquivos em linguagem C responsáveis por definir e implementar o sistema de arquivos simulado.

Exemplo de organização:

```txt
.
├── main.c
├── filesystem.c
├── filesystem.h
└── README.md
```

### Arquivos principais

#### `filesystem.h`

Contém as definições das estruturas utilizadas no simulador, como:

* `File`;
* `TreeNode`;
* `Directory`;
* `BTree`;
* `BTreeNode`;
* constantes de permissões;
* constantes do disco simulado;
* protótipos das funções principais.

#### `filesystem.c`

Contém a implementação das operações do sistema de arquivos, incluindo:

* criação de arquivos;
* criação de diretórios;
* busca na árvore B;
* inserção e remoção de nós;
* leitura e escrita de arquivos;
* cópia e movimentação de arquivos;
* controle de permissões;
* simulação de blocos de dados;
* visualização do disco simulado.

#### `main.c`

Contém o loop principal do simulador, responsável por:

* ler os comandos digitados pelo usuário;
* interpretar os comandos;
* chamar as funções adequadas;
* manter o diretório atual;
* simular um terminal simples.

---

## 4. Como Compilar

Para compilar o projeto, utilize o GCC.

No terminal, dentro da pasta do projeto, execute:

```bash
gcc main.c -o simulador
```

Caso o projeto esteja separado em múltiplos arquivos sem incluir diretamente o `filesystem.c` dentro do `main.c`, a compilação pode ser feita assim:

```bash
gcc main.c filesystem.c -o simulador
```

Observação: se o arquivo `main.c` já possuir a linha:

```c
#include "filesystem.c"
```

então use apenas:

```bash
gcc main.c -o simulador
```

---

## 5. Como Executar

Após compilar, execute:

```bash
./simulador
```

No Windows, caso esteja usando MinGW, o comando pode ser:

```bash
simulador.exe
```

Ao executar, o programa exibirá uma interface simples de terminal, permitindo digitar comandos simulados.

---

## 6. Comandos Disponíveis

### `ls`

Lista os arquivos e diretórios da pasta atual.

```bash
ls
```

---

### `ls-r`

Lista os arquivos e diretórios da pasta atual e também de todos os subdiretórios.

```bash
ls-r
```

---

### `ls-b`

Lista os arquivos e diretórios mostrando a organização interna em árvore B.

```bash
ls-b
```

---

### `cd`

Acessa um diretório.

```bash
cd documentos
```

Para voltar ao diretório pai:

```bash
cd ..
```

---

### `touch`

Cria um novo arquivo no diretório atual.

```bash
touch arquivo.txt
```

---

### `mkdir`

Cria um novo diretório no diretório atual.

```bash
mkdir documentos
```

---

### `cat`

Mostra o conteúdo de um arquivo.

```bash
cat arquivo.txt
```

---

### `echo`

Altera o conteúdo de um arquivo.

```bash
echo arquivo.txt Este é o novo conteúdo do arquivo
```

---

### `rm`

Remove um arquivo.

```bash
rm arquivo.txt
```

---

### `rmdir`

Remove um diretório vazio.

```bash
rmdir documentos
```

---

### `chmod`

Altera as permissões de um arquivo ou diretório.

```bash
chmod 755 arquivo.txt
```

Exemplos:

```bash
chmod 644 texto.txt
chmod 700 privado.txt
chmod 777 publico.txt
```

---

### `stat`

Mostra as informações do FCB/inode simulado de um arquivo.

```bash
stat arquivo.txt
```

Esse comando exibe informações como:

* ID do arquivo;
* nome;
* tipo;
* tamanho;
* permissões;
* data de criação;
* conteúdo;
* blocos ocupados no disco simulado.

---

### `cp`

Copia um arquivo para um diretório de destino.

```bash
cp arquivo.txt documentos
```

Esse comando cria uma cópia do arquivo dentro do diretório informado.

---

### `mv`

Move ou renomeia um arquivo.

Para renomear:

```bash
mv arquivo.txt novo_nome.txt
```

Para mover para um diretório:

```bash
mv arquivo.txt documentos
```

---

### `fs.img`

Gera uma imagem textual da estrutura de arquivos a partir do diretório atual.

```bash
fs.img
```

O resultado é salvo no arquivo:

```txt
fs.img
```

---

### `disk`

Mostra os blocos ocupados no disco simulado.

```bash
disk
```

Esse comando permite visualizar como o conteúdo dos arquivos foi dividido em blocos.

---

## 7. Exemplo de Uso

Exemplo básico de execução:

```bash
mkdir docs
touch texto.txt
echo texto.txt abcdefghijklmnopqrstuvwxyz
stat texto.txt
disk
cp texto.txt docs
cd docs
cat texto.txt
```

Resultado esperado:

```txt
abcdefghijklmnopqrstuvwxyz
```

Como o disco simulado divide o conteúdo em blocos de tamanho fixo, o conteúdo do arquivo será separado em partes. Por exemplo, considerando blocos de 16 caracteres:

```txt
Bloco 000: [abcdefghijklmnop]
Bloco 001: [qrstuvwxyz......]
```

O comando `stat texto.txt` mostrará os blocos referenciados pelo FCB do arquivo.

---

## 8. Escolhas de Design

### 8.1 Uso da Linguagem C

A linguagem C foi escolhida por permitir trabalhar diretamente com conceitos importantes para Sistemas Operacionais, como:

* structs;
* ponteiros;
* alocação dinâmica de memória;
* manipulação de arrays;
* controle manual de estruturas de dados.

Esses recursos tornam a implementação mais próxima dos conceitos estudados na disciplina, principalmente na representação de arquivos, diretórios, permissões e blocos de disco.

---

### 8.2 Representação de Arquivos

Os arquivos são representados pela struct `File`.

Essa estrutura armazena os principais atributos de um arquivo, como:

```c
typedef struct File {
    char* name;
    char* content;
    size_t size;
    char* type;
    time_t creation_date;
    int id;
    int permissions;

    int block_count;
    int blocks[MAX_FILE_BLOCKS];
} File;
```

Cada arquivo possui:

* nome;
* conteúdo;
* tamanho;
* tipo;
* data de criação;
* identificador único;
* permissões;
* quantidade de blocos utilizados;
* lista de blocos alocados no disco simulado.

Essa estrutura representa o File Control Block, ou FCB, do sistema de arquivos simulado.

---

### 8.3 Representação do FCB e inode simulado

O FCB é uma estrutura de controle que armazena os metadados de um arquivo. No projeto, a struct `File` cumpre esse papel.

O campo `id` funciona como um inode simulado. Ele identifica unicamente o arquivo dentro do sistema simulado.

Além disso, o FCB mantém referências aos blocos de dados ocupados pelo arquivo por meio do vetor:

```c
int blocks[MAX_FILE_BLOCKS];
```

E da quantidade de blocos usados:

```c
int block_count;
```

Dessa forma, o FCB não guarda apenas os dados básicos do arquivo, mas também aponta para onde o conteúdo está armazenado no disco simulado.

---

### 8.4 Representação de Arquivos e Diretórios com `TreeNode`

A struct `TreeNode` foi utilizada para representar tanto arquivos quanto diretórios.

Ela possui um campo `type`, que indica se o nó representa um arquivo ou um diretório:

```c
typedef enum { FILE_TYPE, DIRECTORY_TYPE } NodeType;
```

A estrutura possui uma `union`, permitindo que o mesmo nó armazene dados de arquivo ou de diretório:

```c
union {
    File* file;
    struct Directory* directory;
} data;
```

Essa escolha evita a criação de estruturas totalmente separadas para arquivos e diretórios, permitindo que ambos sejam tratados como nós de uma mesma árvore de diretórios.

---

### 8.5 Representação de Diretórios

Os diretórios são representados pela struct `Directory`.

Cada diretório possui:

```c
typedef struct Directory {
    BTree* tree;
    TreeNode* parent;
} Directory;
```

O campo `tree` aponta para uma árvore B contendo os arquivos e subdiretórios daquele diretório.

O campo `parent` aponta para o diretório pai, permitindo implementar o comando:

```bash
cd ..
```

Essa estrutura permite criar uma hierarquia semelhante à estrutura real de diretórios de um sistema operacional.

---

### 8.6 Uso de Árvore B

A árvore B foi utilizada para armazenar os arquivos e diretórios dentro de cada diretório.

Em vez de usar uma lista simples, cada diretório possui uma árvore B. Essa escolha melhora a organização e permite buscas, inserções e remoções de forma mais eficiente.

A árvore B é composta pelas structs:

```c
typedef struct BTreeNode {
    int num_keys;
    TreeNode* keys[BTREE_ORDER - 1];
    struct BTreeNode* children[BTREE_ORDER];
    struct BTreeNode* parent;
    int leaf;
} BTreeNode;
```

E:

```c
typedef struct BTree {
    BTreeNode* root;
} BTree;
```

Cada nó da árvore B armazena referências para `TreeNode`, que podem ser arquivos ou diretórios.

---

## 9. Conceitos Teóricos Demonstrados

### 9.1 Conceito de Arquivo e seus Atributos

Em Sistemas Operacionais, um arquivo é uma abstração usada para armazenar dados de forma persistente ou organizada.

No simulador, cada arquivo possui atributos como:

* nome;
* conteúdo;
* tamanho;
* tipo;
* data de criação;
* identificador único;
* permissões;
* blocos ocupados.

Esses atributos são armazenados na struct `File`, funcionando como os metadados do arquivo.

O comando `stat` demonstra esses atributos ao usuário.

Exemplo:

```bash
stat texto.txt
```

---

### 9.2 Operações com Arquivos

O simulador implementa operações básicas de manipulação de arquivos, semelhantes às encontradas em sistemas Unix/Linux.

As principais operações são:

#### Criar arquivo

```bash
touch arquivo.txt
```

Cria um novo arquivo no diretório atual.

#### Ler arquivo

```bash
cat arquivo.txt
```

Mostra o conteúdo armazenado no arquivo.

#### Escrever arquivo

```bash
echo arquivo.txt novo conteúdo
```

Altera o conteúdo do arquivo.

#### Excluir arquivo

```bash
rm arquivo.txt
```

Remove o arquivo do diretório atual e libera seus blocos no disco simulado.

#### Copiar arquivo

```bash
cp arquivo.txt destino
```

Cria uma cópia do arquivo dentro de outro diretório.

#### Mover ou renomear arquivo

```bash
mv arquivo.txt novo_nome.txt
```

ou:

```bash
mv arquivo.txt diretorio
```

Permite renomear ou mover arquivos.

Essas operações demonstram como um sistema operacional gerencia arquivos por meio de chamadas e manipulações internas das estruturas de dados.

---

### 9.3 File Control Block e inode simulado

O File Control Block, ou FCB, é a estrutura responsável por armazenar os metadados de um arquivo.

Neste projeto, o FCB é representado pela struct `File`.

O campo:

```c
int id;
```

representa o inode simulado do arquivo.

Esse identificador é gerado no momento da criação do arquivo e permite diferenciar um arquivo de outro.

Além do ID, o FCB também armazena:

* nome;
* tamanho;
* tipo;
* data de criação;
* permissões;
* conteúdo;
* referências aos blocos de dados.

Portanto, o projeto demonstra o papel do FCB como estrutura de controle dos arquivos.

---

### 9.4 Estrutura de Diretórios em Árvore

A estrutura de diretórios do projeto é hierárquica.

Um diretório pode conter:

* arquivos;
* outros diretórios.

Cada diretório possui uma árvore B própria, onde seus elementos são armazenados.

Essa organização permite formar caminhos como:

```txt
~/documentos/trabalhos
```

A vantagem da estrutura em árvore é permitir:

* agrupamento lógico de arquivos;
* melhor organização;
* navegação entre diretórios;
* criação de subdiretórios;
* separação de arquivos por contexto;
* busca mais eficiente dentro dos diretórios.

O comando `cd` permite navegar entre diretórios, enquanto `ls`, `ls-r` e `ls-b` demonstram a estrutura armazenada.

---

### 9.5 Proteção de Acesso com RWX

O projeto implementa um mecanismo de proteção baseado em permissões RWX:

* `r`: leitura;
* `w`: escrita;
* `x`: execução.

As permissões são aplicadas para três classes de usuários:

* proprietário;
* grupo;
* outros.

O formato utilizado é semelhante ao padrão Unix/Linux:

```txt
owner group public
```

Exemplo:

```txt
755
```

Significa:

```txt
owner:  rwx
group:  r-x
public: r-x
```

Outro exemplo:

```txt
644
```

Significa:

```txt
owner:  rw-
group:  r--
public: r--
```

No código, as permissões são manipuladas com bitmasks:

```c
#define PERM_READ    4
#define PERM_WRITE   2
#define PERM_EXECUTE 1
```

Também são definidos deslocamentos para cada classe:

```c
#define CLASS_OWNER  6
#define CLASS_GROUP  3
#define CLASS_PUBLIC 0
```

Assim, as permissões podem ser armazenadas em um único número inteiro e verificadas com operadores bit a bit.

---

### 9.6 Implementação do `chmod`

O comando `chmod` permite alterar as permissões de arquivos e diretórios.

Exemplo:

```bash
chmod 755 arquivo.txt
```

O programa separa os dígitos da permissão:

```txt
7 = permissões do proprietário
5 = permissões do grupo
5 = permissões dos outros
```

Depois, utiliza operações de deslocamento de bits para montar a máscara final:

```c
(owner_perm << CLASS_OWNER) |
(group_perm << CLASS_GROUP) |
(public_perm << CLASS_PUBLIC)
```

Com isso, o projeto demonstra como permissões podem ser representadas de forma compacta usando bitmasks.

---

## 10. Simulação de Disco e Alocação de Blocos

### 10.1 Disco Simulado

O projeto também implementa uma simulação conceitual de disco.

Essa simulação é feita por meio de um array de caracteres:

```c
char simulated_disk[DISK_BLOCKS][BLOCK_SIZE];
```

Cada posição do array representa um bloco de dados do disco.

Por exemplo, se `BLOCK_SIZE` for 16, cada bloco pode armazenar até 16 caracteres.

Também é utilizado um vetor para indicar quais blocos estão ocupados:

```c
bool disk_block_used[DISK_BLOCKS];
```

---

### 10.2 Divisão do Conteúdo em Blocos

Quando um arquivo é criado ou modificado, o conteúdo é dividido em partes menores.

Exemplo de conteúdo:

```txt
abcdefghijklmnopqrstuvwxyz
```

Com blocos de tamanho 16, o conteúdo é dividido assim:

```txt
Bloco 0: abcdefghijklmnop
Bloco 1: qrstuvwxyz
```

O restante do bloco pode ficar vazio ou preenchido visualmente com pontos ao imprimir o disco.

---

### 10.3 Alocação Indexada Simplificada

O método utilizado no projeto é a alocação indexada simplificada.

Nesse modelo, os blocos de um arquivo não precisam estar em posições consecutivas no disco.

O FCB do arquivo guarda uma lista com os blocos utilizados:

```c
int blocks[MAX_FILE_BLOCKS];
```

E a quantidade de blocos usados:

```c
int block_count;
```

Exemplo:

```txt
Arquivo: texto.txt
Blocos usados: 0, 1, 4
```

Isso significa que o conteúdo do arquivo está armazenado nos blocos 0, 1 e 4 do disco simulado.

Essa abordagem demonstra o funcionamento de uma alocação indexada, em que o arquivo mantém referências para os blocos onde seus dados estão armazenados.

---

### 10.4 Vantagens da Alocação Indexada

A alocação indexada possui algumas vantagens importantes:

* os blocos não precisam ser contíguos;
* reduz problemas de fragmentação externa;
* facilita o crescimento do arquivo;
* permite localizar os blocos por meio da tabela de índices do FCB;
* representa de forma simples a ideia de ponteiros para blocos de dados.

No simulador, essa técnica é suficiente para demonstrar como um sistema operacional pode associar um arquivo aos blocos físicos onde seus dados estão armazenados.

---

### 10.5 Liberação de Blocos

Quando um arquivo é removido com:

```bash
rm arquivo.txt
```

os blocos ocupados por ele são liberados no disco simulado.

Da mesma forma, quando o conteúdo de um arquivo é alterado com:

```bash
echo arquivo.txt novo conteúdo
```

os blocos antigos são liberados e novos blocos são alocados conforme o novo tamanho do conteúdo.

Isso demonstra o gerenciamento dinâmico de espaço em disco.

---

## 11. Relação com Sistemas de Arquivos Reais

Embora o simulador seja simplificado, ele representa vários conceitos presentes em sistemas de arquivos reais.

### Arquivos reais

Em um sistema operacional real, arquivos possuem metadados como nome, tamanho, permissões e datas. No projeto, esses dados são armazenados no FCB.

### Diretórios reais

Sistemas reais organizam arquivos em diretórios hierárquicos. O projeto representa essa hierarquia por meio de diretórios contendo árvores B.

### Inodes

Em sistemas Unix/Linux, inodes armazenam metadados e ponteiros para blocos de dados. No projeto, o campo `id` simula o inode, e o vetor `blocks` simula as referências para blocos de dados.

### Permissões

Sistemas Unix/Linux utilizam permissões para proprietário, grupo e outros. O projeto implementa esse conceito com RWX e bitmasks.

### Blocos de disco

Sistemas de arquivos reais armazenam dados em blocos. O projeto simula esse comportamento usando um array de caracteres dividido em blocos de tamanho fixo.

---

## 12. Exemplo Completo de Demonstração

Uma sequência interessante para demonstrar o projeto é:

```bash
mkdir docs
touch a.txt
echo a.txt Sistemas Operacionais trabalha com arquivos e blocos
stat a.txt
disk
cp a.txt docs
mv a.txt b.txt
ls
cd docs
ls
cat a.txt
cd ..
chmod 700 b.txt
stat b.txt
rm b.txt
disk
```

Essa sequência demonstra:

* criação de diretório;
* criação de arquivo;
* escrita de conteúdo;
* visualização do FCB;
* visualização dos blocos no disco;
* cópia de arquivo;
* renomeação de arquivo;
* navegação entre diretórios;
* leitura de conteúdo;
* alteração de permissões;
* remoção de arquivo;
* liberação de blocos.

---

## 13. Limitações do Projeto

Por se tratar de uma simulação acadêmica, algumas simplificações foram adotadas:

* os arquivos são armazenados em memória durante a execução;
* o sistema não persiste automaticamente os dados após encerrar o programa;
* o comando `cp` considera diretórios de destino no contexto atual;
* o comando `mv` implementa movimentação e renomeação de forma simplificada;
* não há usuários reais do sistema operacional, apenas usuário e grupo simulados;
* a alocação de blocos é conceitual;
* não há recuperação automática de dados após fechar o programa;
* não há suporte completo a caminhos absolutos e relativos complexos.

Essas limitações não comprometem o objetivo do projeto, pois o foco é demonstrar os conceitos fundamentais de um sistema de arquivos.

---

## 14. Conclusão

O simulador desenvolvido demonstra, de forma prática e conceitual, como um sistema de arquivos pode ser organizado internamente.

Por meio de structs, ponteiros, árvore B, FCBs, permissões RWX e blocos de dados simulados, o projeto apresenta uma visão simplificada, porém representativa, de como sistemas operacionais gerenciam arquivos e diretórios.

O trabalho implementa os principais conceitos estudados na disciplina, incluindo:

* criação e manipulação de arquivos;
* metadados de arquivos;
* File Control Block;
* inode simulado;
* estrutura hierárquica de diretórios;
* permissões de acesso;
* bitmasks;
* comandos semelhantes aos do Linux;
* simulação de alocação de blocos em disco.

Dessa forma, o projeto cumpre o objetivo de aproximar a teoria de Sistemas Operacionais de uma implementação prática em linguagem C.
