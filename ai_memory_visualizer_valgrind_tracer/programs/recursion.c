#include <stdio.h>

int fact(int n)
{
	int local = n;

	printf("n=%d &n=%p &local=%p\n", n, (void *)&n, (void *)&local);
	if (n <= 1)
		return (1);
	return (n * fact(n - 1));
}

int main(void)
{
	printf("result=%d\n", fact(3));
	return (0);
}
