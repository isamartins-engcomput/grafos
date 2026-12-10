/*
isadora_martins_circuito_caminho.c
Teoria dos Grafos - Trabalho 1 - Partes 1 e 2 (itens 1 a 15)
Grafo nao direcionado em lista de adjacencia dinamica.
Entrada: t1_b1_circuito_caminho.entrada (linhas no formato V1,e1,V2)
Saida: isadora_martins_t1_b1_circuito_caminho.saida (e terminal)
Convencao: um laco gera DUAS entradas na lista de adjacencia do
proprio vertice, portanto o tamanho da lista e o grau (laco conta 2).

Trabalho de Grafos - Exercicios de 1 a 15
Estudante: Isadora Martins
Entrada: t1_b1_circuito_caminho.entrada (linhas no formato V1,e1,V2)
Saida: isadora_martins_t1_b1_circuito_caminho.saida (e terminal)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MODO_PASSEIO 1
#define MODO_TRILHA 2
#define MODO_CIRCUITO 3
#define MODO_CAMINHO 4
#define MODO_CICLO 5

#define ACEITAR_CICLO_DE_DUAS_ARESTAS 0

struct aresta_adj {
  int destino;
  int indice_aresta;
  struct aresta_adj *proxima;
};

struct vertice {
  char *identificador;
};

struct aresta {
  char *identificador;
  int origem;
  int destino;
};

struct grafo {
  int ordem;
  int capacidade_vertices;
  struct vertice **vertices;
  struct aresta_adj **cabeca_adj;
  int quantidade_arestas;
  int capacidade_arestas;
  struct aresta **arestas;
};

struct busca {
  const struct grafo *grafo;
  FILE *saida;
  int modo;
  int limite;
  int inicio;
  int *vertices_percurso;
  int *arestas_percurso;
  int *vertice_usado;
  int *aresta_usada;
  long total;
};

void
erro_memoria(void)
{
  fprintf(stderr, "Erro: memoria insuficiente.\n");
  exit(1);
}

char *
copiar_texto(const char *texto)
{
  char *copia;

  copia = malloc(strlen(texto) + 1);
  if (copia == NULL) {
    erro_memoria();
  }
  strcpy(copia, texto);
  return copia;
}

int
eh_espaco(char c)
{
  return c == ' ' || c == '\r' || c == '\n' || c == 9 || c == 11 || c == 12;
}

char *
aparar_texto(char *texto)
{
  char *fim;

  while (*texto != '\0' && eh_espaco(*texto)) {
    texto++;
  }
  fim = texto + strlen(texto);
  while (fim > texto && eh_espaco(*(fim - 1))) {
    fim--;
  }
  *fim = '\0';
  return texto;
}

char *
ler_linha(FILE *arquivo)
{
  char *linha;
  char *nova;
  size_t tamanho;
  size_t capacidade;
  int caractere;

  capacidade = 64;
  tamanho = 0;
  linha = malloc(capacidade);
  if (linha == NULL) {
    erro_memoria();
  }
  while ((caractere = fgetc(arquivo)) != EOF && caractere != '\n') {
    if (tamanho + 1 >= capacidade) {
      capacidade = capacidade * 2;
      nova = realloc(linha, capacidade);
      if (nova == NULL) {
        free(linha);
        erro_memoria();
      }
      linha = nova;
    }
    linha[tamanho] = (char) caractere;
    tamanho++;
  }
  if (caractere == EOF && tamanho == 0) {
    free(linha);
    return NULL;
  }
  linha[tamanho] = '\0';
  return linha;
}

struct grafo *
criar_grafo(void)
{
  struct grafo *g;

  g = malloc(sizeof(struct grafo));
  if (g == NULL) {
    erro_memoria();
  }
  g->ordem = 0;
  g->capacidade_vertices = 0;
  g->vertices = NULL;
  g->cabeca_adj = NULL;
  g->quantidade_arestas = 0;
  g->capacidade_arestas = 0;
  g->arestas = NULL;
  return g;
}

int
buscar_vertice(const struct grafo *g, const char *identificador)
{
  int i;

  for (i = 0; i < g->ordem; i++) {
    if (strcmp(g->vertices[i]->identificador, identificador) == 0) {
      return i;
    }
  }
  return -1;
}

int
inserir_vertice(struct grafo *g, const char *identificador)
{
  int indice;
  int nova_capacidade;
  struct vertice **novos_vertices;
  struct aresta_adj **nova_adj;

  indice = buscar_vertice(g, identificador);
  if (indice >= 0) {
    return indice;
  }
  if (g->ordem == g->capacidade_vertices) {
    nova_capacidade = (g->capacidade_vertices == 0) ? 8 : g->capacidade_vertices * 2;
    novos_vertices = realloc(g->vertices,
        (size_t) nova_capacidade * sizeof(struct vertice *));
    if (novos_vertices == NULL) {
      erro_memoria();
    }
    g->vertices = novos_vertices;
    nova_adj = realloc(g->cabeca_adj,
        (size_t) nova_capacidade * sizeof(struct aresta_adj *));
    if (nova_adj == NULL) {
      erro_memoria();
    }
    g->cabeca_adj = nova_adj;
    g->capacidade_vertices = nova_capacidade;
  }
  g->vertices[g->ordem] = malloc(sizeof(struct vertice));
  if (g->vertices[g->ordem] == NULL) {
    erro_memoria();
  }
  g->vertices[g->ordem]->identificador = copiar_texto(identificador);
  g->cabeca_adj[g->ordem] = NULL;
  g->ordem++;
  return g->ordem - 1;
}

void
inserir_adjacencia(struct grafo *g, int origem, int destino, int indice_aresta)
{
  struct aresta_adj *nova;

  nova = malloc(sizeof(struct aresta_adj));
  if (nova == NULL) {
    erro_memoria();
  }
  nova->destino = destino;
  nova->indice_aresta = indice_aresta;
  nova->proxima = g->cabeca_adj[origem];
  g->cabeca_adj[origem] = nova;
}

void
inserir_aresta(struct grafo *g, const char *id_origem, const char *id_aresta,
    const char *id_destino)
{
  int origem;
  int destino;
  int nova_capacidade;
  struct aresta **novas_arestas;
  struct aresta *nova_aresta;

  origem = inserir_vertice(g, id_origem);
  destino = inserir_vertice(g, id_destino);
  if (g->quantidade_arestas == g->capacidade_arestas) {
    nova_capacidade = (g->capacidade_arestas == 0) ? 8 : g->capacidade_arestas * 2;
    novas_arestas = realloc(g->arestas,
        (size_t) nova_capacidade * sizeof(struct aresta *));
    if (novas_arestas == NULL) {
      erro_memoria();
    }
    g->arestas = novas_arestas;
    g->capacidade_arestas = nova_capacidade;
  }
  nova_aresta = malloc(sizeof(struct aresta));
  if (nova_aresta == NULL) {
    erro_memoria();
  }
  nova_aresta->identificador = copiar_texto(id_aresta);
  nova_aresta->origem = origem;
  nova_aresta->destino = destino;
  g->arestas[g->quantidade_arestas] = nova_aresta;
  /* nao direcionado: duas entradas (no laco, ambas na mesma lista) */
  inserir_adjacencia(g, origem, destino, g->quantidade_arestas);
  inserir_adjacencia(g, destino, origem, g->quantidade_arestas);
  g->quantidade_arestas++;
}

struct grafo *
ler_grafo_do_arquivo(const char *nome_arquivo)
{
  FILE *arquivo;
  struct grafo *g;
  char *linha;
  char *texto;
  char *primeira_virgula;
  char *segunda_virgula;
  char *campo_v1;
  char *campo_e;
  char *campo_v2;
  int numero_linha;

  arquivo = fopen(nome_arquivo, "r");
  if (arquivo == NULL) {
    return NULL;
  }
  g = criar_grafo();
  numero_linha = 0;
  while ((linha = ler_linha(arquivo)) != NULL) {
    numero_linha++;
    texto = linha;
    /* ignora BOM de UTF-8 no inicio do arquivo, se existir */
    if (numero_linha == 1 && (unsigned char) texto[0] == 0xEF
        && (unsigned char) texto[1] == 0xBB && (unsigned char) texto[2] == 0xBF) {
      texto = texto + 3;
    }
    texto = aparar_texto(texto);
    if (*texto != '\0') {
      primeira_virgula = strchr(texto, ',');
      segunda_virgula = NULL;
      if (primeira_virgula != NULL) {
        segunda_virgula = strchr(primeira_virgula + 1, ',');
      }
      if (primeira_virgula == NULL || segunda_virgula == NULL
          || strchr(segunda_virgula + 1, ',') != NULL) {
        fprintf(stderr, "Aviso: linha %d ignorada (formato invalido).\n",
            numero_linha);
      } else {
        *primeira_virgula = '\0';
        *segunda_virgula = '\0';
        campo_v1 = aparar_texto(texto);
        campo_e = aparar_texto(primeira_virgula + 1);
        campo_v2 = aparar_texto(segunda_virgula + 1);
        if (*campo_v1 == '\0' || *campo_e == '\0' || *campo_v2 == '\0') {
          fprintf(stderr, "Aviso: linha %d ignorada (campo vazio).\n",
              numero_linha);
        } else {
          inserir_aresta(g, campo_v1, campo_e, campo_v2);
        }
      }
    }
    free(linha);
  }
  fclose(arquivo);
  return g;
}

void
liberar_grafo(struct grafo *g)
{
  int i;
  struct aresta_adj *atual;
  struct aresta_adj *proxima;

  if (g == NULL) {
    return;
  }
  for (i = 0; i < g->ordem; i++) {
    atual = g->cabeca_adj[i];
    while (atual != NULL) {
      proxima = atual->proxima;
      free(atual);
      atual = proxima;
    }
    free(g->vertices[i]->identificador);
    free(g->vertices[i]);
  }
  for (i = 0; i < g->quantidade_arestas; i++) {
    free(g->arestas[i]->identificador);
    free(g->arestas[i]);
  }
  free(g->vertices);
  free(g->cabeca_adj);
  free(g->arestas);
  free(g);
}

int
calcular_grau_vertice(const struct grafo *g, int v)
{
  int grau;
  struct aresta_adj *a;

  grau = 0;
  for (a = g->cabeca_adj[v]; a != NULL; a = a->proxima) {
    grau++;
  }
  return grau;
}

void
escrever_resposta(FILE *saida, const char *descricao, int valor)
{
  fprintf(saida, "%s: %s\n", descricao, valor ? "SIM" : "NAO");
}

void
copiar_saida_para_terminal(const char *nome_arquivo)
{
  FILE *arquivo;
  int caractere;

  arquivo = fopen(nome_arquivo, "r");
  if (arquivo == NULL) {
    return;
  }
  while ((caractere = fgetc(arquivo)) != EOF) {
    fputc(caractere, stdout);
  }
  fclose(arquivo);
}

// 1- Grafo Conexo?
int
verificar_conexo(const struct grafo *g)
{
  int *visitado;
  int *fila;
  int inicio_fila;
  int fim_fila;
  int atual;
  int resultado;
  struct aresta_adj *a;

  if (g->ordem <= 1) {
    return 1;
  }
  visitado = calloc((size_t) g->ordem, sizeof(int));
  fila = malloc((size_t) g->ordem * sizeof(int));
  if (visitado == NULL || fila == NULL) {
    erro_memoria();
  }
  inicio_fila = 0;
  fim_fila = 0;
  visitado[0] = 1;
  fila[fim_fila] = 0;
  fim_fila++;
  while (inicio_fila < fim_fila) {
    atual = fila[inicio_fila];
    inicio_fila++;
    for (a = g->cabeca_adj[atual]; a != NULL; a = a->proxima) {
      if (visitado[a->destino] == 0) {
        visitado[a->destino] = 1;
        fila[fim_fila] = a->destino;
        fim_fila++;
      }
    }
  }
  resultado = (fim_fila == g->ordem);
  free(visitado);
  free(fila);
  return resultado;
}

// 2- Possui loop?
int
possui_laco(const struct grafo *g)
{
  int v;
  struct aresta_adj *a;

  for (v = 0; v < g->ordem; v++) {
    for (a = g->cabeca_adj[v]; a != NULL; a = a->proxima) {
      if (a->destino == v) {
        return 1;
      }
    }
  }
  return 0;
}

// 3- Possui arestas paralelas?
int
possui_arestas_paralelas(const struct grafo *g)
{
  int v;
  struct aresta_adj *a;
  struct aresta_adj *b;

  for (v = 0; v < g->ordem; v++) {
    for (a = g->cabeca_adj[v]; a != NULL; a = a->proxima) {
      for (b = a->proxima; b != NULL; b = b->proxima) {
        if (a->destino == b->destino && a->indice_aresta != b->indice_aresta) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// 4- Grau de cada vertice
void
calcular_graus_vertices(const struct grafo *g, FILE *saida)
{
  int v;

  fprintf(saida, "4) Grau de cada vertice:\n");
  for (v = 0; v < g->ordem; v++) {
    fprintf(saida, "   grau(%s) = %d\n", g->vertices[v]->identificador,
        calcular_grau_vertice(g, v));
  }
}

// 5- Grau minimo e maximo
void
calcular_grau_minimo_maximo(const struct grafo *g, FILE *saida)
{
  int v;
  int grau;
  int minimo;
  int maximo;

  if (g->ordem == 0) {
    fprintf(saida, "5) Grafo sem vertices: grau minimo e maximo indefinidos.\n");
    return;
  }
  minimo = calcular_grau_vertice(g, 0);
  maximo = minimo;
  for (v = 1; v < g->ordem; v++) {
    grau = calcular_grau_vertice(g, v);
    if (grau < minimo) {
      minimo = grau;
    }
    if (grau > maximo) {
      maximo = grau;
    }
  }
  fprintf(saida, "5) Grau minimo: %d\n", minimo);
  for (v = 0; v < g->ordem; v++) {
    if (calcular_grau_vertice(g, v) == minimo) {
      fprintf(saida, "   vertice com grau minimo: %s\n",
          g->vertices[v]->identificador);
    }
  }
  fprintf(saida, "   Grau maximo: %d\n", maximo);
  for (v = 0; v < g->ordem; v++) {
    if (calcular_grau_vertice(g, v) == maximo) {
      fprintf(saida, "   vertice com grau maximo: %s\n",
          g->vertices[v]->identificador);
    }
  }
}

// 6- Ordem do grafo
int
calcular_ordem(const struct grafo *g)
{
  return g->ordem;
}

// 7- Grafo simples?
int
verificar_simples(const struct grafo *g)
{
  return !possui_laco(g) && !possui_arestas_paralelas(g);
}

// 8- Multigrafo?
int
verificar_multigrafo(const struct grafo *g)
{
  return possui_laco(g) || possui_arestas_paralelas(g);
}

// 9- Grafo completo?
int
verificar_completo(const struct grafo *g)
{
  int v;

  if (!verificar_simples(g)) {
    return 0;
  }
  for (v = 0; v < g->ordem; v++) {
    if (calcular_grau_vertice(g, v) != g->ordem - 1) {
      return 0;
    }
  }
  return 1;
}

// 10- Grafo regular?
int
verificar_regular(const struct grafo *g)
{
  int v;
  int grau_referencia;

  if (g->ordem == 0) {
    return 1;
  }
  grau_referencia = calcular_grau_vertice(g, 0);
  for (v = 1; v < g->ordem; v++) {
    if (calcular_grau_vertice(g, v) != grau_referencia) {
      return 0;
    }
  }
  return 1;
}

// VERIFICACAO DE PERCURSOS (passeios, trilhas, circuitos, caminhos, ciclos)

int
eh_repeticao_de_laco(const struct grafo *g, int v, const struct aresta_adj *a)
{
  const struct aresta_adj *anterior;

  if (a->destino != v) {
    return 0;
  }
  for (anterior = g->cabeca_adj[v]; anterior != a; anterior = anterior->proxima) {
    if (anterior->indice_aresta == a->indice_aresta) {
      return 1;
    }
  }
  return 0;
}

void
imprimir_percurso(struct busca *b, int comprimento)
{
  int i;

  fprintf(b->saida, "   %s",
      b->grafo->vertices[b->vertices_percurso[0]]->identificador);
  for (i = 0; i < comprimento; i++) {
    fprintf(b->saida, " -%s-> %s",
        b->grafo->arestas[b->arestas_percurso[i]]->identificador,
        b->grafo->vertices[b->vertices_percurso[i + 1]]->identificador);
  }
  fprintf(b->saida, "\n");
  b->total++;
}

void
explorar_percurso(struct busca *b, int atual, int profundidade)
{
  const struct aresta_adj *a;
  int e;
  int w;
  int permitido;
  int fechado;
  int imprimir;
  int vertice_ja_usado;
  int aresta_ja_usada;

  if (b->modo == MODO_PASSEIO && profundidade >= b->limite) {
    return;
  }
  for (a = b->grafo->cabeca_adj[atual]; a != NULL; a = a->proxima) {
    if (eh_repeticao_de_laco(b->grafo, atual, a)) {
      continue;
    }
    e = a->indice_aresta;
    w = a->destino;
    if (b->modo == MODO_PASSEIO) {
      permitido = 1;
    } else if (b->modo == MODO_CAMINHO) {
      permitido = (b->vertice_usado[w] == 0);
    } else if (b->modo == MODO_CICLO) {
      permitido = (b->aresta_usada[e] == 0);
      if (b->vertice_usado[w] != 0 && w != b->inicio) {
        permitido = 0;
      }
    } else {
      permitido = (b->aresta_usada[e] == 0);
    }
    if (permitido) {
      vertice_ja_usado = b->vertice_usado[w];
      aresta_ja_usada = b->aresta_usada[e];
      b->vertices_percurso[profundidade + 1] = w;
      b->arestas_percurso[profundidade] = e;
      b->vertice_usado[w] = 1;
      b->aresta_usada[e] = 1;
      fechado = (w == b->inicio);
      imprimir = fechado;
      if (b->modo == MODO_PASSEIO || b->modo == MODO_TRILHA
          || b->modo == MODO_CAMINHO) {
        imprimir = 1;
      }
      if (b->modo == MODO_CICLO && profundidade + 1 == 2
          && !ACEITAR_CICLO_DE_DUAS_ARESTAS) {
        imprimir = 0;
      }
      if (imprimir) {
        imprimir_percurso(b, profundidade + 1);
      }
      if (!(b->modo == MODO_CICLO && fechado)) {
        explorar_percurso(b, w, profundidade + 1);
      }
      b->vertice_usado[w] = vertice_ja_usado;
      b->aresta_usada[e] = aresta_ja_usada;
    }
  }
}

void
executar_busca(const struct grafo *g, FILE *saida, int modo, int limite)
{
  struct busca b;
  size_t capacidade;
  int v;

  capacidade = (size_t) g->quantidade_arestas + (size_t) g->ordem + 2;
  b.grafo = g;
  b.saida = saida;
  b.modo = modo;
  b.limite = limite;
  b.inicio = 0;
  b.total = 0;
  b.vertices_percurso = malloc(capacidade * sizeof(int));
  b.arestas_percurso = malloc(capacidade * sizeof(int));
  b.vertice_usado = calloc((size_t) g->ordem + 1, sizeof(int));
  b.aresta_usada = calloc((size_t) g->quantidade_arestas + 1, sizeof(int));
  if (b.vertices_percurso == NULL || b.arestas_percurso == NULL
      || b.vertice_usado == NULL || b.aresta_usada == NULL) {
    erro_memoria();
  }
  for (v = 0; v < g->ordem; v++) {
    b.inicio = v;
    b.vertices_percurso[0] = v;
    b.vertice_usado[v] = 1;
    explorar_percurso(&b, v, 0);
    b.vertice_usado[v] = 0;
  }
  if (b.total == 0) {
    fprintf(saida, "   Nenhum encontrado.\n");
  } else {
    fprintf(saida, "   Total: %ld\n", b.total);
  }
  free(b.vertices_percurso);
  free(b.arestas_percurso);
  free(b.vertice_usado);
  free(b.aresta_usada);
}

// 11- Passeio?
void
listar_passeios(const struct grafo *g, FILE *saida)
{
  fprintf(saida, "\n11) Passeios (comprimento maximo = %d arestas):\n",
    g->quantidade_arestas);
  executar_busca(g, saida, MODO_PASSEIO, g->quantidade_arestas);
}

// 12- Trilha?
void
listar_trilhas(const struct grafo *g, FILE *saida)
{
  fprintf(saida, "\n12) Trilhas (comprimento maximo = %d arestas):\n",
    g->quantidade_arestas);
  executar_busca(g, saida, MODO_TRILHA, g->quantidade_arestas);
}

// 13- Circuito?
void
listar_circuitos(const struct grafo *g, FILE *saida)
{
  fprintf(saida, "\n13) Circuitos (comprimento maximo = %d arestas):\n",
    g->quantidade_arestas);
  executar_busca(g, saida, MODO_CIRCUITO, g->quantidade_arestas);
}

// 14- Caminho?
void
listar_caminhos(const struct grafo *g, FILE *saida)
{
  fprintf(saida, "\n14) Caminhos (comprimento maximo = %d arestas):\n",
    g->ordem -1);
  executar_busca(g, saida, MODO_CAMINHO, g->ordem - 1);
}

// 15- Ciclo?
void
listar_ciclos(const struct grafo *g, FILE *saida)
{
  fprintf(saida, "\n15) Ciclos (comprimento maximo = %d arestas):\n",
    g->quantidade_arestas);
  executar_busca(g, saida, MODO_CICLO, g->quantidade_arestas);
}

int
main(void)
{
  struct grafo *g;
  FILE *saida;

  g = ler_grafo_do_arquivo("t1_b1_circuito_caminho.entrada");
  if (g == NULL) {
    fprintf(stderr, "Erro: nao foi possivel abrir %s\n", "t1_b1_circuito_caminho.entrada");
    return 1;
  }
  saida = fopen("isadora_martins_t1_b1_circuito_caminho.saida", "w");
  if (saida == NULL) {
    fprintf(stderr, "Erro: nao foi possivel criar %s\n", "isadora_martins_t1_b1_circuito_caminho.saida");
    liberar_grafo(g);
    return 1;
  }

  fprintf(saida, "Grafo lido: %d vertices e %d arestas\n", g->ordem,
      g->quantidade_arestas);
  escrever_resposta(saida, "\n1) O grafo e conexo", verificar_conexo(g));
  printf("\n");
  escrever_resposta(saida, "\n2) O grafo possui laco", possui_laco(g));
  printf("\n");
  escrever_resposta(saida, "\n3) O grafo possui arestas paralelas",
      possui_arestas_paralelas(g));
  calcular_graus_vertices(g, saida);
  calcular_grau_minimo_maximo(g, saida);
  printf("\n");
  fprintf(saida, "\n6) Ordem do grafo: %d\n", calcular_ordem(g));
  printf("\n");
  escrever_resposta(saida, "\n7) O grafo e simples", verificar_simples(g));
  printf("\n");
  escrever_resposta(saida, "\n8) O grafo e um multigrafo", verificar_multigrafo(g));
  printf("\n");
  escrever_resposta(saida, "\n9) O grafo e completo", verificar_completo(g));
  printf("\n");
  escrever_resposta(saida, "\n10) O grafo e regular", verificar_regular(g));
  printf("\n");
  listar_passeios(g, saida);
  listar_trilhas(g, saida);
  listar_circuitos(g, saida);
  listar_caminhos(g, saida);
  listar_ciclos(g, saida);

  fclose(saida);
  copiar_saida_para_terminal("isadora_martins_t1_b1_circuito_caminho.saida");
  liberar_grafo(g);
  return 0;
}