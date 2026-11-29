#include <stdio.h>
#include <stdlib.h>

struct node
{
	int value;
	struct node *next;
};

struct node *add(struct node *head, int v)
{
	struct node *n = malloc(sizeof(struct node));

	if (n == NULL)
		return (head);
	n->value = v;
	n->next = head;
	return (n);
}

struct node *find(struct node *head, int v)
{
	while (head != NULL)
	{
		if (head->value == v)
			return (head);
		head = head->next;
	}
	return (NULL);
}

int main(void)
{
	struct node *head = NULL;
	struct node *n;

	head = add(head, 1);
	head = add(head, 2);
	head = add(head, 3);
	n = find(head, 99);
	printf("next of 99 = %p\n", (void *)n->next);
	return (0);
}
