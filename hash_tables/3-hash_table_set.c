
#include <string.h>
#include "hash_tables.h"
 
/**
 * copy_string - duplicates a string
 * @str: the string to copy
 *
 * Return: a pointer to the copy, or NULL on failure
 */
static char *copy_string(const char *str)
{
	char *copy;
 
	copy = malloc(strlen(str) + 1);
	if (copy != NULL)
		strcpy(copy, str);
 
	return (copy);
}
 
/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, a non-empty string
 * @value: the value, which is duplicated
 *
 * Return: 1 on success, 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	char *value_copy;
	unsigned long int i;
 
	if (!ht || !ht->array || !ht->size || !key || !*key || !value)
		return (0);
 
	value_copy = copy_string(value);
	if (value_copy == NULL)
		return (0);
 
	i = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[i]; node; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = value_copy;
			return (1);
		}
	}
 
	node = malloc(sizeof(*node));
	if (node != NULL)
		node->key = copy_string(key);
	if (node == NULL || node->key == NULL)
	{
		free(node);
		free(value_copy);
		return (0);
	}
 
	node->value = value_copy;
	node->next = ht->array[i];
	ht->array[i] = node;
 
	return (1);
}
