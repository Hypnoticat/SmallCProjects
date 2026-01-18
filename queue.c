#include<stdio.h>
#include <stdlib.h>

struct element {
  int data;
  struct element *next;
};

struct element *head = NULL;

void enqueue(int data);
int dequeue();
void printQueue();

//free(el);
int dequeue() {
  if(head != NULL){
    struct element *oldHead = head;
    if((*head).next == NULL){
        head = NULL;
    }
    else{
        head = (*head).next;
    }
    free(oldHead);
    return 0;
  }
  else{
    return -1;
  }
}

//struct element *el = (struct element*)malloc(sizeof(struct element));
void enqueue(int data) {
  struct element *newEl = malloc(sizeof(struct element));
    (*newEl).data = data;
  if (head == NULL){
    (*newEl).next = NULL;
  }
  else{
    (*newEl).next = head;
  }
  head = newEl;
}

void printQueue(){
  struct element *tmp = head;
  printf("The resulting queue is...");
  while(NULL!=tmp) {
    printf("%d...",tmp->data);
    tmp = tmp->next;
  }
  printf("\n");
}

int main() {
  while(1){
    printf("\n Enter operation: 1 for enqueue, 2 for dequeue...");
    int op;
    scanf("%d", &op);
    switch(op){
    case 1:
      printf("\n Enter data...");
      int data;
      scanf("%d", &data);
      enqueue(data);
      printQueue();
      break;
    case 2:
      data = dequeue();
      if(-1 != data)
	printf("Dequeued %d\n", data);
      else
	printf("Queue empty\n");
      printQueue();
      break;
    default:
      return 0;
    }
  }
}
