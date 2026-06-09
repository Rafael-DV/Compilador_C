#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


typedef enum {
    ATE, ATR, DOISP, E, ENTAO, ESCREVA, FIMPARA, FIMSE, ID,
    LEIA, LOGDIFF, LOGIGUAL, LOGMAIOR, LOGMAIORIGUAL, LOGMENOR,
    LOGMENORIGUAL, NAO, NUMINT, OPDIVI, OPMAIS, OPMENOS, OPMULTI,
    OU, PARA, PARAB, PARFE, PASSO, PVIR, SE, SENAO, STRING, TIPO,
    FIM_DE_ARQUIVO, ERRO_LEXICO
} TokenType;


const char* nomesTokens[] = {
    "ATE", "ATR", "DOISP", "E", "ENTAO", "ESCREVA", "FIMPARA", "FIMSE", "ID",
    "LEIA", "LOGDIFF", "LOGIGUAL", "LOGMAIOR", "LOGMAIORIGUAL", "LOGMENOR",
    "LOGMENORIGUAL", "NAO", "NUMINT", "OPDIVI", "OPMAIS", "OPMENOS", "OPMULTI",
    "OU", "PARA", "PARAB", "PARFE", "PASSO", "PVIR", "SE", "SENAO", "STRING", "TIPO",
    "FIM_DE_ARQUIVO", "ERRO_LEXICO"
};


typedef struct {
    TokenType tipo;
    char lexema[100];
} Token;

typedef struct {
    char palavra[50];
    TokenType token;
} PalavraReservada;


#define MAX_SIMBOLOS 200

typedef struct {
    char nome[100];
} Simbolo;

Simbolo tabelaSimbolos[MAX_SIMBOLOS];
int totalSimbolos = 0;


int inserirSimbolo(char *nome) {
    for (int i = 0; i < totalSimbolos; i++) {
        if (strcmp(tabelaSimbolos[i].nome, nome) == 0)
            return i;
    }
    strcpy(tabelaSimbolos[totalSimbolos].nome, nome);
    return totalSimbolos++;
}


int buscarSimbolo(char *nome) {
    for (int i = 0; i < totalSimbolos; i++) {
        if (strcmp(tabelaSimbolos[i].nome, nome) == 0)
            return i;
    }
    return -1;
}


PalavraReservada tabelaReservadas[] = {
    {"ate", ATE}, {"entao", ENTAO}, {"escreva", ESCREVA},
    {"fim_para", FIMPARA}, {"fim_se", FIMSE}, {"leia", LEIA},
    {"nao", NAO}, {"ou", OU}, {"para", PARA}, {"passo", PASSO},
    {"se", SE}, {"senao", SENAO}, {"inteiro", TIPO}, {"e", E}
};

int verificarPalavraReservada(char *identificador) {
    int tamanho = sizeof(tabelaReservadas) / sizeof(PalavraReservada);
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(identificador, tabelaReservadas[i].palavra) == 0)
            return tabelaReservadas[i].token;
    }
    return -1;
}


Token proximo_token(FILE *arquivo) {
    Token t;
    char c;

    do { c = fgetc(arquivo); } while (isspace(c));

    if (c == EOF) {
        t.tipo = FIM_DE_ARQUIVO;
        strcpy(t.lexema, "EOF");
        return t;
    }

    if (isalpha(c)) {
        int i = 0;
        t.lexema[i++] = c;
        char prox = fgetc(arquivo);
        while (isalnum(prox) || prox == '_') {
            t.lexema[i++] = prox;
            prox = fgetc(arquivo);
        }
        t.lexema[i] = '\0';
        ungetc(prox, arquivo);
        int codigo = verificarPalavraReservada(t.lexema);
        t.tipo = (codigo != -1) ? codigo : ID;
        return t;
    }

    if (isdigit(c)) {
        int i = 0;
        t.lexema[i++] = c;
        char prox = fgetc(arquivo);
        while (isdigit(prox)) { t.lexema[i++] = prox; prox = fgetc(arquivo); }
        t.lexema[i] = '\0';
        ungetc(prox, arquivo);
        t.tipo = NUMINT;
        return t;
    }

    if (c == '"') {
        int i = 0;
        t.lexema[i++] = c;
        char prox = fgetc(arquivo);
        while (prox != '"' && prox != EOF) { t.lexema[i++] = prox; prox = fgetc(arquivo); }
        if (prox == '"') t.lexema[i++] = prox;
        t.lexema[i] = '\0';
        t.tipo = STRING;
        return t;
    }

    if (c == '<') {
        char prox = fgetc(arquivo);
        if (prox == '-')      { t.tipo = ATR;           strcpy(t.lexema, "<-"); }
        else if (prox == '=') { t.tipo = LOGMENORIGUAL; strcpy(t.lexema, "<="); }
        else if (prox == '>') { t.tipo = LOGDIFF;       strcpy(t.lexema, "<>"); }
        else { ungetc(prox, arquivo); t.tipo = LOGMENOR; strcpy(t.lexema, "<"); }
        return t;
    }

    if (c == '>') {
        char prox = fgetc(arquivo);
        if (prox == '=') { t.tipo = LOGMAIORIGUAL; strcpy(t.lexema, ">="); }
        else { ungetc(prox, arquivo); t.tipo = LOGMAIOR; strcpy(t.lexema, ">"); }
        return t;
    }

    if (c == '=') { t.tipo = LOGIGUAL;  strcpy(t.lexema, "=");  return t; }
    if (c == '+') { t.tipo = OPMAIS;    strcpy(t.lexema, "+");  return t; }
    if (c == '-') { t.tipo = OPMENOS;   strcpy(t.lexema, "-");  return t; }
    if (c == '*') { t.tipo = OPMULTI;   strcpy(t.lexema, "*");  return t; }
    if (c == '/') { t.tipo = OPDIVI;    strcpy(t.lexema, "/");  return t; }
    if (c == ':') { t.tipo = DOISP;     strcpy(t.lexema, ":");  return t; }
    if (c == ';') { t.tipo = PVIR;      strcpy(t.lexema, ";");  return t; }
    if (c == '(') { t.tipo = PARAB;     strcpy(t.lexema, "(");  return t; }
    if (c == ')') { t.tipo = PARFE;     strcpy(t.lexema, ")");  return t; }

    t.tipo = ERRO_LEXICO;
    t.lexema[0] = c;
    t.lexema[1] = '\0';
    return t;
}


void fase_lexica(const char *entrada, const char *saida) {
    FILE *arqPOR = fopen(entrada, "r");
    if (!arqPOR) { printf("ERRO: Nao foi possivel abrir '%s'.\n", entrada); exit(1); }

    FILE *arqOBJ = fopen(saida, "w");
    if (!arqOBJ) { printf("ERRO: Nao foi possivel criar '%s'.\n", saida); exit(1); }

    printf("\n=== FASE LEXICA ===\n");

    Token t;
    do {
        t = proximo_token(arqPOR);

        if (t.tipo == ERRO_LEXICO) {
            printf("ERRO LEXICO: Caractere invalido '%s'\n", t.lexema);
            fclose(arqPOR); fclose(arqOBJ); exit(1);
        }

        int posicao = -1;
        if (t.tipo == ID) {
            posicao = inserirSimbolo(t.lexema);
        }

       
        if (posicao >= 0)
            fprintf(arqOBJ, "%d %s %d\n", t.tipo, t.lexema, posicao);
        else
            fprintf(arqOBJ, "%d %s\n", t.tipo, t.lexema);

        printf("Token: %-18s | Lexema: %-20s", nomesTokens[t.tipo], t.lexema);
        if (posicao >= 0) printf("| Tabela[%d]", posicao);
        printf("\n");

    } while (t.tipo != FIM_DE_ARQUIVO);

    printf("Tabela de simbolos (%d entradas):\n", totalSimbolos);
    for (int i = 0; i < totalSimbolos; i++)
        printf("  [%d] %s\n", i, tabelaSimbolos[i].nome);

    fclose(arqPOR);
    fclose(arqOBJ);
    printf("Arquivo '%s' gerado com sucesso.\n", saida);
}


Token tokenAtual;
FILE *arquivoSintatico;


void analisar_programa();
void analisar_declaracao();
void analisar_cmd();
void analisar_atribuicao();
void analisar_escreva();
void analisar_leia();
void analisar_se();
void analisar_para();
void analisar_expressao();
void analisar_termo();
void analisar_fator();
void analisar_exp_logica();
void analisar_op_relacional();

void match(TokenType esperado) {
    if (tokenAtual.tipo == esperado) {
        printf("  [SINT] Match OK -> %-10s '%s'\n", nomesTokens[esperado], tokenAtual.lexema);
        tokenAtual = proximo_token(arquivoSintatico);
    } else {
        printf("ERRO SINTATICO: Esperava '%s' mas encontrou '%s' ('%s')\n",
               nomesTokens[esperado], nomesTokens[tokenAtual.tipo], tokenAtual.lexema);
        exit(1);
    }
}


void analisar_expressao() {
    analisar_termo();
    while (tokenAtual.tipo == OPMAIS || tokenAtual.tipo == OPMENOS) {
        tokenAtual = proximo_token(arquivoSintatico);
        analisar_termo();
    }
}


void analisar_termo() {
    analisar_fator();
    while (tokenAtual.tipo == OPMULTI || tokenAtual.tipo == OPDIVI) {
        tokenAtual = proximo_token(arquivoSintatico);
        analisar_fator();
    }
}


void analisar_fator() {
    if (tokenAtual.tipo == NUMINT) {
        match(NUMINT);
    } else if (tokenAtual.tipo == ID) {
        match(ID);
    } else if (tokenAtual.tipo == PARAB) {
        match(PARAB);
        analisar_expressao();
        match(PARFE);
    } else {
        printf("ERRO SINTATICO: Fator invalido '%s'\n", tokenAtual.lexema);
        exit(1);
    }
}


int eh_op_relacional() {
    return tokenAtual.tipo == LOGMAIOR   || tokenAtual.tipo == LOGMENOR   ||
           tokenAtual.tipo == LOGMAIORIGUAL || tokenAtual.tipo == LOGMENORIGUAL ||
           tokenAtual.tipo == LOGIGUAL   || tokenAtual.tipo == LOGDIFF;
}


void analisar_exp_logica() {
    if (tokenAtual.tipo == NAO) {
        match(NAO);
        analisar_exp_logica();
        return;
    }
    analisar_expressao();
    if (eh_op_relacional()) {
        tokenAtual = proximo_token(arquivoSintatico); 
        analisar_expressao();
    }
    while (tokenAtual.tipo == E || tokenAtual.tipo == OU) {
        tokenAtual = proximo_token(arquivoSintatico);
        analisar_exp_logica();
    }
}


void analisar_declaracao() {
    match(TIPO);
    match(DOISP);
    match(ID);
    match(PVIR);
}


void analisar_atribuicao() {
    match(ID);
    match(ATR);
    analisar_expressao();
    match(PVIR);
}


void analisar_escreva() {
    match(ESCREVA);
    match(PARAB);
    if (tokenAtual.tipo == STRING) {
        match(STRING);
    } else {
        analisar_expressao();
    }
    match(PARFE);
    match(PVIR);
}


void analisar_leia() {
    match(LEIA);
    match(PARAB);
    match(ID);
    match(PARFE);
    match(PVIR);
}


void analisar_lista_cmd() {
    
    while (tokenAtual.tipo == ID     || tokenAtual.tipo == ESCREVA ||
           tokenAtual.tipo == LEIA   || tokenAtual.tipo == SE      ||
           tokenAtual.tipo == PARA   || tokenAtual.tipo == TIPO) {
        analisar_cmd();
    }
}


void analisar_se() {
    match(SE);
    analisar_exp_logica();
    match(ENTAO);
    analisar_lista_cmd();
    if (tokenAtual.tipo == SENAO) {
        match(SENAO);
        analisar_lista_cmd();
    }
    match(FIMSE);
}


void analisar_para() {
    match(PARA);
    match(ID);
    match(ATR);
    analisar_expressao();
    match(ATE);
    analisar_expressao();
    if (tokenAtual.tipo == PASSO) {
        match(PASSO);
        analisar_expressao();
    }
    analisar_lista_cmd();
    match(FIMPARA);
}


void analisar_cmd() {
    switch (tokenAtual.tipo) {
        case TIPO:    analisar_declaracao(); break;
        case ID:      analisar_atribuicao(); break;
        case ESCREVA: analisar_escreva();    break;
        case LEIA:    analisar_leia();       break;
        case SE:      analisar_se();         break;
        case PARA:    analisar_para();       break;
        default:
            printf("ERRO SINTATICO: Comando inesperado '%s'\n", tokenAtual.lexema);
            exit(1);
    }
}

void analisar_programa() {
    while (tokenAtual.tipo != FIM_DE_ARQUIVO) {
        analisar_cmd();
    }
}

void fase_sintatica(const char *entrada) {
    arquivoSintatico = fopen(entrada, "r");
    if (!arquivoSintatico) { printf("ERRO: Nao foi possivel abrir '%s'.\n", entrada); exit(1); }

    printf("\n=== FASE SINTATICA ===\n");
    tokenAtual = proximo_token(arquivoSintatico);
    analisar_programa();
    printf("Analise Sintatica concluida com sucesso!\n");

    fclose(arquivoSintatico);
}


void fase_semantica(const char *arqOBJ, const char *arqFIM) {
    FILE *fobj = fopen(arqOBJ, "r");
    if (!fobj) { printf("ERRO: Nao foi possivel abrir '%s'.\n", arqOBJ); exit(1); }

    FILE *ffim = fopen(arqFIM, "w");
    if (!ffim) { printf("ERRO: Nao foi possivel criar '%s'.\n", arqFIM); exit(1); }

    printf("\n=== FASE SEMANTICA ===\n");

 
    char declaradas[MAX_SIMBOLOS][100];
    int totalDeclaradas = 0;

    int erros = 0;


    char linha[256];
    int codigoAnterior = -1;
    int doisPontosVisto = 0; 

    while (fgets(linha, sizeof(linha), fobj)) {
        int codigo;
        char lexema[100];
        int pos = -1;

        int lidos = sscanf(linha, "%d %s %d", &codigo, lexema, &pos);
        if (lidos < 2) continue;

        fprintf(ffim, "%s", linha); 

        
        if (codigo == TIPO) {
            doisPontosVisto = 1; 
        } else if (codigo == DOISP && doisPontosVisto) {
            doisPontosVisto = 2; 
        } else if (codigo == ID) {
            if (doisPontosVisto == 2) {
                
                int jaExiste = 0;
                for (int i = 0; i < totalDeclaradas; i++) {
                    if (strcmp(declaradas[i], lexema) == 0) { jaExiste = 1; break; }
                }
                if (!jaExiste) {
                    strcpy(declaradas[totalDeclaradas++], lexema);
                    printf("  [SEM] Declarada variavel: %s\n", lexema);
                } else {
                    printf("  [SEM] AVISO: Variavel '%s' ja declarada.\n", lexema);
                }
                doisPontosVisto = 0;
            } else {
              
                doisPontosVisto = 0;
                int encontrado = 0;
                for (int i = 0; i < totalDeclaradas; i++) {
                    if (strcmp(declaradas[i], lexema) == 0) { encontrado = 1; break; }
                }
                if (!encontrado) {
                    printf("  [SEM] ERRO SEMANTICO: Variavel '%s' usada sem declaracao!\n", lexema);
                    erros++;
                } else {
                    printf("  [SEM] Uso OK: %s\n", lexema);
                }
            }
        } else {
            doisPontosVisto = 0;
        }

        codigoAnterior = codigo;
    }

    fclose(fobj);
    fclose(ffim);

    if (erros == 0)
        printf("Analise Semantica concluida sem erros. Arquivo '%s' gerado.\n", arqFIM);
    else
        printf("Analise Semantica concluida com %d erro(s).\n", erros);
}


int main() {
    const char *arquivoPOR = "teste.POR";
    const char *arquivoOBJ = "saida.OBJ";
    const char *arquivoFIM = "saida.FIM";

    
    fase_lexica(arquivoPOR, arquivoOBJ);

    fase_sintatica(arquivoPOR);

    fase_semantica(arquivoOBJ, arquivoFIM);

    printf("\n=== COMPILACAO CONCLUIDA ===\n");
    printf("  Entrada : %s\n", arquivoPOR);
    printf("  Tokens  : %s\n", arquivoOBJ);
    printf("  Saida   : %s\n", arquivoFIM);

    return 0;
}