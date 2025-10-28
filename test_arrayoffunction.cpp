#include <stdlib.h>

typedef int (*functype)(void *a, void *);

functype funcs[100];  // static array

functype *moreFuncs; // dynamic array

int main() {
  int capacity = 16;  // initial capacity
  int n = 0;          // initial size
  moreFuncs = (functype*)malloc(capacity*sizeof(functype));  // heap dynamic array

  // ...

  // adding element and need more space
  if (n >= capacity) {
     capacity *= 2;
     moreFuncs = (functype*)realloc(moreFuncs, capacity);
     moreFuncs[n++] = <address of new function>;
  }
}
