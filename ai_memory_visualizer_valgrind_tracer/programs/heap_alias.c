#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int *p = malloc(sizeof(int));
	int *q;

	*p = 42;
	q = p;
	printf("p=%p q=%p &p=%p\n", (void *)p, (void *)q, (void *)&p);
	free(p);
	printf("after free: p=%p q=%p\n", (void *)p, (void *)q);
	return (0);
}
