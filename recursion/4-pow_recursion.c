#include "main.h"

/**
* _pow_recursion - funtion the power of x raised to y
* @x: number to find the power of
* @y: the raised power
*
* Return: result
*/
int _pow_recursion(int x, int y)
{
	if (x == 1 || y == 0)
		return (1);

	if (y == 1)
		return (x);

	if (y < 0)
		return (-1);

	return ( x * _pow_recursion(x, y - 1));
}
