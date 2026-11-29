#include <stdio.h>

int *bad(void)
{
	int x = 7;

	printf("&x in bad = %p\n", (void *)&x);
	return (&x);
}

int main(void)
{
	int *p = bad();

	printf("p in main = %p\n", (void *)p);
	return (0);
}
