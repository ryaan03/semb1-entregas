int g_a = 10;
int g_b;
int g_c;
const int g_d = 20;
const char *g_msg = "ola";

int add(int x, int y)
{
  static int calls;
  calls++;
  return x + y;
}

int main(void)
{
  int local = 5;
  g_c = add(g_a, g_b) + local + g_d;
  while (1)
  {
  }
  return 0;
}
