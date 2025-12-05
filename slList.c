#include "sllist.h"
#include <stdio.h>
#include <stdlib.h>

slList *createList(CopyFunc copy, FreeFunc destroy, CompareFunc compare,
                   PrintFunc print) {
  slList *newList = malloc(sizeof(slList));
  if (newList) {
    newList->head = NULL;
    newList->tail = NULL;
    newList->tam = 0;

    newList->compare = compare;
    newList->copy = copy;
    newList->destroy = destroy;
    newList->print = print;
    return newList;
  }
  return NULL;
}

sllNode *createNode(slList *list, void *data) {
  sllNode *newNode = malloc(sizeof(sllNode));
  if (newNode) {
    newNode->data = list->copy(data);
    newNode->next = NULL;
    return newNode;
  }
  return NULL;
}

int addNode_right(slList *list, void *data) {
  sllNode *newNode = createNode(list, data);
  if (list && newNode) {
    if (list->tam == 0) {
      list->head = newNode;
      list->tail = newNode;
    } else {
      list->tail->next = newNode;
      list->tail = newNode;
    }
    list->tam++;
    return TRUE;
  }
  return FALSE;
}

int addNode_left(slList *list, void *data) {
  sllNode *newNode = createNode(list, data);
  if (list && newNode) {
    if (list->tam == 0) {
      list->head = newNode;
      list->tail = newNode;
    } else {
      newNode->next = list->head;
      list->head = newNode;
    }
    list->tam++;
    return TRUE;
  }
  return FALSE;
}

sllNode *searchKey(slList *list, void *key) {
  for (sllNode *n = list->head; n != NULL; n = n->next) {
    if (list->compare(n->data, key) == TRUE) {
      return n;
    }
  }
  return NULL;
}

int removeNode(slList *list, void *key) {
  sllNode *prev = NULL;
  sllNode *curr = list->head;

  while (curr) {
    if (list->compare(curr->data, key) == TRUE) {
      if (prev) {
        prev->next = curr->next;
      } else {
        list->head = curr->next;
      }

      if (curr == list->tail) {
        list->tail = prev;
      }

      list->destroy(curr->data);
      free(curr);
      list->tam--;

      return TRUE;
    }
    prev = curr;
    curr = curr->next;
  }
  return FALSE;
}

void removeAllNodes(slList *list) {
  sllNode *curr = list->head;
  sllNode *next = NULL;
  while (curr) {
    next = curr->next;
    list->destroy(curr->data);
    free(curr);
    curr = next;
  }
  list->head = NULL;
  list->tail = NULL;
  list->tam = 0;
}

void printList(slList *list) {
  if (!list->print)
    return;

  if (list->tam == 0) {
    printf("Lista Vazia \n");
  }

  sllNode *curr = list->head;
  while (curr) {
    printf(" -> ");
    list->print(curr->data);
    curr = curr->next;
  }
}
