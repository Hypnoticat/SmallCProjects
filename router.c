#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SIZE 4

int queue[MAX_SIZE];
int head = 0;

bool full();
bool empty();
int  dequeue();
void enqueue(int data);
void print();

bool full(){
    for(int i = 0; i < MAX_SIZE; i++){
        if(queue[(head + i) % MAX_SIZE] == -1){
            return 0;
        }
    }
    return 1;
}

bool empty(){
    if (head == -1){
        return 1;
    }
    return 0;
}

int dequeue(){
    if(empty()){
        return -1;
    }
    int val = queue[head];
    queue[head] = -1;
    head = head + 1 % 2;
    return val;
}

void enqueue(int data){
    int ind = head;
    while(queue[ind] != -1){
        ind = (ind + 1) % MAX_SIZE;
    }
    queue[ind] = data;
}

void print(){
    printf("[");
    for(int i = 0; i < MAX_SIZE; i++){
        int val = queue[(head + i) % MAX_SIZE];
        if (val == -1){
            printf("-");
        }
        else{
            printf("%i", val);
        }
        if (i != MAX_SIZE - 1){
            printf(", ");
        }
    }
    printf("]\n\n");
}

int main() {
  for(int i = 0; i < MAX_SIZE; i++){
    queue[i] = -1;
  }

  printf("I am Router Prime\n");
  while(1){
    int data;
    printf("Enter incoming message:");
    scanf("%d",&data);
    if(full())
      printf("Queue full...Warning: Congestion. Dropping your message. Try later\n\n");
    else {
      enqueue(data);
      print();
    }
    srand(time(NULL));   
    int numDequeues = rand()%2;
    printf("Randomly going to do %d dequeues\n",numDequeues);
    for(int i=0;i <numDequeues;i++) {
      data = dequeue();
      if(-1 == data)
	    break; //Queue empty
      else
	    printf("Dequeued and sent onward message %d\n", data);
    }
    print();
  }
}
