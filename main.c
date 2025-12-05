#include "aluno.h"
#include "sllist.h"
#include <stdio.h>
#include <string.h>

Aluno criarAluno() {
  Aluno a;
  printf("Nome: ");
  fgets(a.nome, 30, stdin);
  strtok(a.nome, "\n");

  printf("Matricula: ");
  scanf("%d", &a.matricula);

  printf("Nota: ");
  scanf("%f", &a.nota);
  getchar();

  return a;
}

int main() {
  slList *lista =
      createList(aluno_copy, aluno_destroy, aluno_compare, aluno_print);

  Aluno a, b, c;

  strcpy(a.nome, "Lucas");
  a.matricula = 1;
  a.nota = 10.0;

  strcpy(b.nome, "Fulano");
  b.matricula = 2;
  b.nota = 9.0;

  strcpy(c.nome, "Ciclano");
  c.matricula = 3;
  c.nota = 8.0;

  addNode_right(lista, &a);
  addNode_right(lista, &b);
  addNode_right(lista, &c);

  int op;
  Aluno aluno;
  sllNode *res;

  do {
    printf("\n1 Inserir\n2 Remover\n3 Consultar\n4 Listar\n5 Esvaziar\n0 "
           "Sair\n> ");
    scanf("%d", &op);
    getchar();

    switch (op) {
    case 1:
      aluno = criarAluno();
      addNode_right(lista, &aluno);
      break;

    case 2:
      aluno = criarAluno();
      removeNode(lista, &aluno);
      break;

    case 3:
      aluno = criarAluno();
      res = searchKey(lista, &aluno);
      if (res)
        aluno_print(res->data);
      else
        printf("Não encontrado.\n");
      break;

    case 4:
      printList(lista);
      break;

    case 5:
      removeAllNodes(lista);
      printf("Lista esvaziada.\n");
      break;
    }

  } while (op != 0);

  return 0;
}
