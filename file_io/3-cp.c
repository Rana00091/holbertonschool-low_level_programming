#include "main.h"

#define BUFFER_SIZE 1024

/**
 * read_error - prints a read error and exits with code 98
 * @name: name of the file that can not be read
 */
void read_error(char *name)
{
	dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", name);
	exit(98);
}

/**
 * write_error - prints a write error and exits with code 99
 * @name: name of the file that can not be written
 */
void write_error(char *name)
{
	dprintf(STDERR_FILENO, "Error: Can't write to %s\n", name);
	exit(99);
}

/**
 * close_fd - closes a file descriptor, exits with code 100 on failure
 * @fd: file descriptor to close
 */
void close_fd(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * main - copies the content of a file to another file
 * @argc: number of arguments
 * @argv: array of arguments
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;
	ssize_t n;
	char buffer[BUFFER_SIZE];

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	/* open the source first, so a bad source never empties file_to */
	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
		read_error(argv[1]);

	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
		write_error(argv[2]);

	while ((n = read(fd_from, buffer, BUFFER_SIZE)) > 0)
	{
		if (write(fd_to, buffer, n) != n)
			write_error(argv[2]);
	}
	if (n == -1)
		read_error(argv[1]);

	close_fd(fd_from);
	close_fd(fd_to);
	return (0);
}
