#ifndef ALUNO_H
#define ALUNO_H

#define TRUE 1
#define FALSE 0

typedef struct _aluno_ {
  char nome[30];
  int matricula;
  float nota;
} Aluno;

void *aluno_copy(void *data);
void aluno_destroy(void *data);
int aluno_compare(void *a, void *b);
void aluno_print(void *data);

#endif
