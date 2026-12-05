#include "lists.h"

/**
 * list_len - count all elements of a list
 * @h: pointer to the head of the list
 *
 * Return: Length of list
 */
size_t list_len(const list_t *h)
{
	size_t count = 0;

	if (h == NULL)
		return (0);

	while (h != NULL)
	{
		h = h->next;
		count++;
	}

	return (count);
}
