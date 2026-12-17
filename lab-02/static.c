#include <stdio.h>

#define INITIAL_VALUE 10

int g_a = INITIAL_VALUE;

int add(int x, int y)
{
  return x + y;
}

int main(void)
{
  static int b;
  printf("g_a + b = %d\n", add(g_a, b));
  return 0;
}
