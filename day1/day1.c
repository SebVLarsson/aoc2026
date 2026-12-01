#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  int id;
  int count;
} container;

container *containers[2012];
int container_amount;

char buffer[5];
int count = 0;
int numbers[2012];
int container_id;

void add_to_containers(int cid) {
  containers[container_amount] = malloc(sizeof(container));
  containers[container_amount]->id = cid;
  containers[container_amount++]->count = 1;
}

void swap(int a, int b){
  container* temp = containers[a];
  containers[a] = containers[b];
  containers[b] = temp;
}

void sort_containers() {
  for (int i = 0; i < container_amount; i++)
  {
    int high_index = i;
    for (int j = i; j < container_amount; j++)
    {
      if (containers[j]->count > containers[high_index]->count)
      {
        high_index = j;
      }
    }
    if (high_index != i) swap(i, high_index);
  }
}

uint64_t multiply_biggest_three(){
  uint64_t sum = 1;
  for (int i = 0; i < 3; i++)
  {
    sum *= (uint64_t)containers[i]->id;
  }
  return sum;
}

uint64_t multiply_smallest_three() {
  uint64_t sum = 1;
  for (int i = container_amount - 3; i < container_amount; i++)
  {
    sum *= (uint64_t)containers[i]->id;
  }
  return sum;
}

int main() {
  FILE *file = fopen("day1input.txt", "r");
  
  while(fgets(buffer, sizeof(buffer), file) != NULL) {
    numbers[count++] = atoi(buffer);
  }

  for (int i = 0; i < count; i++){
    int found = 0;
    container_id = numbers[i];
    for (int j = 0; j < container_amount; j++){
      if (container_id == containers[j]->id){
        containers[j]->count++;
        found = 1;
        break;
      }
    }
    if (found != 1) add_to_containers(container_id);
  }
  sort_containers();

  if (file != NULL) {
    fclose(file);
  }
  for (int i = 0; i < container_amount; i++)
  {
    printf("%d: %d\n", containers[i]->id, containers[i]->count);
  }
  uint64_t big_three = multiply_biggest_three();
  printf("Part 1: %llu\n", big_three);

  uint64_t small_three = multiply_smallest_three();
  printf("Part 2: %llu\n", small_three);


  for (int i = 0; i < container_amount; i++) {
    free(containers[i]);
  }
  return 0;
}

