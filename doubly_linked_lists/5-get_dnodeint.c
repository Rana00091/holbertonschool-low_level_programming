#include "lists.h"

/**
 * get_dnodeint_at_index - find an index in doubly linked list
 * @head: pointer to the head of the list
 * @index: int to search
 *
 * Return: node
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int count = 0;

	while (head != NULL)
	{
		if (count == index)
			return (head);

		count++;
		head = head->next;
	}
	return (NULL);
}
