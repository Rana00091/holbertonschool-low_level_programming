#include "lists.h"

/**
 * dlistint_len - count all elements of a list
 * @h: pointer to the head of the list
 *
 * Return: Length of list
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t count = 0;

	while (h != NULL)
	{
		h = h->next;
		count++;
	}

	return (count);
 }
