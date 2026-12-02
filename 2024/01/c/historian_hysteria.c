#include <stdio.h>
#include <stdlib.h>

struct sorted_array {
  size_t size;
  size_t capacity;
  int *data;
};

int sorted_array_binary_search(int arr[], int element, int min, int max) {
  // not true binary search just trying to find last index of binary search
  // to figure out index to insert new element in O logN
  if (min > max)
    return min;

  int mid = (min + max) / 2;

  if (arr[mid] == element) {
    return mid;
  } else if (arr[mid] > element) {
    return sorted_array_binary_search(arr, element, min, mid - 1);
  } else if (arr[mid] < element) {
    return sorted_array_binary_search(arr, element, mid + 1, max);
  } else {
    return -1;
  }
}

void sorted_array_insert(struct sorted_array *arr, int element) {

  if (arr->data == NULL) {
    arr->data = malloc(sizeof(int) * arr->capacity);
    if (arr->data == NULL) {
      perror("malloc");
      exit(EXIT_FAILURE);
    }
  } else if (arr->size == arr->capacity) {
    int *temp = NULL;
    temp = realloc(arr->data, sizeof(int) * arr->capacity * 2);
    if (temp == NULL) {
      perror("realloc");
      free(arr->data);
      exit(EXIT_FAILURE);
    }
    arr->data = temp;
  }

  int *temp = malloc(sizeof(int) * (arr->size + 1));

  if (temp == NULL) {
    perror("malloc");
    free(arr->data);
    exit(EXIT_FAILURE);
  }

  int insertion_spot =
      sorted_array_binary_search(arr->data, element, 0, arr->size - 1);

  // I feel like there should be better way to copy over array to another array
  // kind of ruins of the whole point of using an array versus linked list.
  // thought I was being smart because I could use binary search to figure out
  // where new elements need to be inserted. I almost think it would be better
  // off to just add all the elements in a the list and then use qsort versus
  // keeping the list sorted on insert.
  for (int i = 0; i < arr->size + 1; i++) {
    if (i < insertion_spot) {
      temp[i] = arr->data[i];
    } else if (i == insertion_spot) {
      temp[i] = element;
    } else {
      temp[i] = arr->data[i - 1];
    }
  }

  arr->data = temp;
  arr->size++;
}

void sorted_array_print(struct sorted_array *arr) {
  for (int i = 0; i < arr->size; i++) {
    printf("%d ", arr->data[i]);
  }
  printf("\n");
}

void sorted_array_test(void) {
  int size = 0;
  int cap = 64;

  int *temp = malloc(sizeof(int) * cap);

  if (temp == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  struct sorted_array arr = {
      .size = 0,
      .capacity = cap,
      .data = temp,
  };
}

void main_loop(char *path) {
  FILE *fp = fopen(path, "r");

  //   int capacity = 64;

  //   int left[capacity] = NULL
  //   int right[capacity] = NULL

  //   if (fp == NULL) {
  //     perror("fopen");
  //     exit(EXIT_FAILURE);
  //   }

  //   char *line = NULL;
  //   size_t size = 0;
  //   ssize_t nread = 0;

  //   while ((nread = getline(&line, &size, fp)) != -1) {
  //     printf("%s", line);
  //   }

  fclose(fp);
}