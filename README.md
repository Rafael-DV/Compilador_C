# ⚙️ Compilador em C - Linguagem PORTUGOL

Trabalho desenvolvido e **finalizado** para a disciplina de **Compiladores** do **Grupo Anchieta** (Prof. Clayton Valdo).

Este projeto consiste em um compilador completo (Front-end) desenvolvido inteiramente na linguagem C, projetado para analisar e validar códigos escritos em um subconjunto da linguagem **PORTUGOL**. O compilador passa por todas as etapas fundamentais: **Análise Léxica, Análise Sintática e Análise Semântica**.

---

## 🎯 Fases e Funcionalidades Implementadas

### 1. Analisador Léxico (Scanner)
Lê o arquivo fonte (`*.POR`), ignora espaços/quebras de linha e classifica os caracteres formando os tokens.
- **Tabela de Palavras Reservadas:** Identificação precisa de comandos como `se`, `entao`, `escreva`, `leia`, `para`, etc.
- **Identificadores e Constantes:** Captura de variáveis (`ID`), números inteiros (`NUMINT`) e literais de texto (`STRING`).
- **Operadores:** Reconhecimento completo de operadores matemáticos (+, -, *, /), relacionais (>, <, >=, <=, =, <>) e lógicos (E, OU, NAO).
- **Saída:** Geração automática do arquivo de fita de tokens (`saida.OBJ`).

### 2. Analisador Sintático (Parser)
Implementado utilizando a técnica de **Descida Recursiva** (Recursive Descent), validando a ordem e a estrutura gramatical definida pela linguagem.
- **Estruturas de Dados:** Validação de declarações (`<tipo>:<identificador>;`).
- **Comandos de I/O:** Validação estrutural do `leia()` e `escreva()`.
- **Atribuições e Expressões:** Garantia da correta formulação de contas matemáticas e lógicas.
- **Controle de Fluxo:** Suporte completo ao aninhamento e sintaxe dos blocos `se...entao...senao...fim_se` e `para...ate...passo...fim_para`.
- **Tratamento de Erros:** Interrupção imediata da análise e indicação exata do token inesperado (Syntax Error).

### 3. Analisador Semântico e Tabela de Símbolos
Garante que o código não apenas faça sentido na gramática, mas também na lógica de execução.
- **Tabela de Símbolos:** Armazena os identificadores (variáveis) declarados ao longo do código.
- **Validação de Escopo:** Verifica se uma variável está sendo utilizada (em uma atribuição ou no `leia`/`escreva`) sem ter sido previamente declarada.
- **Prevenção de Duplicidade:** Impede que a mesma variável seja declarada duas vezes no programa.

---

## 🛠️ Tecnologias Utilizadas
- **Linguagem:** C padrão (Standard C)
- **Bibliotecas:** `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`
- **Ambiente:** VS Code / Windows
- **Compilador:** GCC (MinGW)
- **Versionamento:** Git / GitHub

---

## 🚀 Como Executar o Projeto

1. **Clone o repositório:**
   ```bash
   git clone https://github.com/Rafael-DV/Compilador_C.git
