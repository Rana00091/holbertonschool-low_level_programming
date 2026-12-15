#include "main.h"

/**
*factorial - factorial of any number
* @n: the number to find factorial
*
* Return: the lenth of the string
*/
int factorial(int n)
{
	if (n == 1 || n == 0)
		return (1);

	if (n < 0)
		return (-1);

	return (n * factorial(n - 1));
}
