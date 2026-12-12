
#include "hash_tables.h"
 
/**
 * hash_table_delete - deletes a hash table
 * @ht: the hash table
 */
void hash_table_delete(hash_table_t *ht)
{
	hash_node_t *node, *next;
	unsigned long int i;
 
	if (!ht)
		return;
 
	for (i = 0; ht->array && i < ht->size; i++)
	{
		for (node = ht->array[i]; node; node = next)
		{
			next = node->next;
			free(node->key);
			free(node->value);
			free(node);
		}
	}
 
	free(ht->array);
	free(ht);
}
