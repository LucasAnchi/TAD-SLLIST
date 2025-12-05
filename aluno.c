#include "aluno.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *aluno_copy(void *data) {
  Aluno *novo = malloc(sizeof(Aluno));
  *novo = *(Aluno *)data;
  return novo;
}

void aluno_destroy(void *data) { free(data); }

int aluno_compare(void *a, void *b) {
  Aluno *x = a;
  Aluno *y = b;

  if (strcmp(x->nome, y->nome) == 0 && x->matricula == y->matricula &&
      x->nota == y->nota) {
    return TRUE;
  }
  return FALSE;
}

void aluno_print(void *data) {
  Aluno *a = data;
  printf("Nome: %s | Matricula: %d | Nota: %.2f\n", a->nome, a->matricula,
         a->nota);
}
