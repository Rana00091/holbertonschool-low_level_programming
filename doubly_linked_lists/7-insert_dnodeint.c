#include "lists.h"

/**
 * add_dnodeint - adds a new node at any giving index
 * @h: pointer to a pointer to the head of the list
 * @idx: int to placment
 * @n: int to be inserted
 *
 * Return: address of the new node, or NULL if it fails
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *new_node;
	dlistint_t *current;

	if (idx == 0)
		return (add_dnodeint(h, n));

	if (*h == NULL)
		return (NULL);

	if (idx == dlistint_len(*h))
		return (add_dnodeint_end(h, n));

	current = get_dnodeint_at_index(*h, n);

	if (current == NULL)
		return (NULL);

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
