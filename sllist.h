#ifndef SLLIST_H
#define SLLIST_H

#define TRUE 1
#define FALSE 0

typedef struct _sllNode_ {
  void *data;
  struct _sllNode_ *next;
} sllNode;

typedef void *(*CopyFunc)(void *);
typedef void (*FreeFunc)(void *);
typedef int (*CompareFunc)(void *, void *);
typedef void (*PrintFunc)(void *);

typedef struct _slList_ {
  sllNode *head;
  sllNode *tail;
  int tam;

  CopyFunc copy;
  FreeFunc destroy;
  CompareFunc compare;
  PrintFunc print;

} slList;

slList *createList(CopyFunc copy, FreeFunc destroy, CompareFunc compare,
                   PrintFunc print);
sllNode *createNode(slList *list, void *data);
int addNode_right(slList *list, void *data);
int addNode_left(slList *list, void *data);

sllNode *searchKey(slList *list, void *key);
int removeNode(slList *list, void *key);
void removeAllNodes(slList *list);
void printList(slList *list);

#endif // !SLLIST_H
