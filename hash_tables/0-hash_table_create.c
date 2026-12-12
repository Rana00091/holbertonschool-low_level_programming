#include "hash_tables.h"
 
/**
 * hash_table_create - creates a hash table
 * @size: the size of the array
 *
 * Return: a pointer to the new hash table, or NULL on failure
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *ht;
	unsigned long int i;
 
	if (size == 0 || size > (size_t)-1 / sizeof(hash_node_t *))
		return (NULL);
 
	ht = malloc(sizeof(*ht));
	if (ht == NULL)
		return (NULL);
 
	ht->array = malloc(sizeof(*ht->array) * size);
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}
 
	for (i = 0; i < size; i++)
		ht->array[i] = NULL;
	ht->size = size;
 
	return (ht);
}
