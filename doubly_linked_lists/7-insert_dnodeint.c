#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a node at a given index
 * @h: pointer to a pointer to the head of the list
 * @idx: index where the node is inserted
 * @n: integer to be inserted
 *
 * Return: address of the new node, or NULL if it fails
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h,
				     unsigned int idx, int n)
{
	dlistint_t *new_node;
	dlistint_t *current;
	unsigned int count = 0;

	if (idx == 0)
		return (add_dnodeint(h, n));

	if (*h == NULL)
		return (NULL);

	current = *h;

	while (current != NULL && count < idx)
	{
		current = current->next;
		count++;
	}

	if (current == NULL)
	{
		if (count == idx)
			return (add_dnodeint_end(h, n));
		return (NULL);
	}

	new_node = malloc(sizeof(dlistint_t));
	if (new_node == NULL)
		return (NULL);

	new_node->n = n;
	new_node->prev = current->prev;
	new_node->next = current;

	current->prev->next = new_node;
	current->prev = new_node;

	return (new_node);
}
