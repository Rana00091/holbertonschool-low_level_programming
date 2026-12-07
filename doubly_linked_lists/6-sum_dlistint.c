#include "lists.h"

/**
 * sum_dlistint - sum of all data
 * @head: pointer to the head of the list
 *
 * Return: sum
 */
int sum_dlistint(dlistint_t *head)
{
	unsigned int sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}
	
	return (sum);
}
