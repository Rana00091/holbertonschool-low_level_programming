#include "hash_tables.h"

/**
 * key_index - gets the array index of a key
 * @key: the key
 * @size: the size of the array, greater than 0
 *
 * Return: the index where the key belongs
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	return (hash_djb2(key) % size);
}
