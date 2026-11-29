#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
	int c = (argc > 1) ? atoi(argv[1]) : 0;
	char *s;
	int *a, *u;

	if (c == 1)
	{
		s = malloc(100);
		s = malloc(50);
		free(s);
	}
	else if (c == 2)
	{
		a = malloc(3 * sizeof(int));
		a[3] = 1;
		free(a);
	}
	else if (c == 3)
	{
		a = malloc(sizeof(int));
		*a = 5;
		free(a);
		printf("%d\n", *a);
	}
	else if (c == 4)
	{
		u = malloc(sizeof(int));
		if (*u > 0)
			puts("positive");
		free(u);
	}
	else if (c == 5)
	{
		a = malloc(sizeof(int));
		free(a);
		free(a);
	}
	return (0);
}
