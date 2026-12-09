#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * update_value - updates the value of an existing key in a bucket
 * @node: first node of the bucket
 * @key: the key to look for
 * @value: the new value (already duplicated)
 *
 * Return: 1 if the key was found and updated, 0 otherwise
 */
static int update_value(hash_node_t *node, const char *key, char *value)
{
	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = value;
			return (1);
		}
		node = node->next;
	}
	return (0);
}

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be an empty string
 * @value: the value associated with the key, duplicated
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *new;
	char *value_copy;
	unsigned long int index;

	if (ht == NULL || ht->array == NULL || key == NULL || key[0] == '\0' ||
	    value == NULL)
		return (0);

	value_copy = strdup(value);
	if (value_copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	if (update_value(ht->array[index], key, value_copy))
		return (1);

	new = malloc(sizeof(hash_node_t));
	if (new == NULL)
	{
		free(value_copy);
		return (0);
	}
	new->key = strdup(key);
	if (new->key == NULL)
	{
		free(value_copy);
		free(new);
		return (0);
	}
	new->value = value_copy;
	new->next = ht->array[index];
	ht->array[index] = new;

	return (1);
}
