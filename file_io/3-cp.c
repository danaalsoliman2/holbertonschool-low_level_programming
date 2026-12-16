#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

/**
 * err_msg - writes a message to standard error
 * @msg: null-terminated error string
 */
static void err_msg(const char *msg)
{
	int len = 0;

	while (msg[len] != '\0')
		len++;
	write(STDERR_FILENO, msg, len);
}

/**
 * err_file - prints an error with a filename and exits with given code
 * @prefix: error message before filename
 * @name: file name argument
 * @code: exit status code
 */
static void err_file(const char *prefix, const char *name, int code)
{
	err_msg(prefix);
	err_msg(name);
	err_msg("\n");
	exit(code);
}

/**
 * close_fd - closes a file descriptor or exits with code 100
 * @fd: file descriptor number
 */
static void close_fd(int fd)
{
	char buf[16];
	int i = 0, tmp;

	if (close(fd) != -1)
		return;

	err_msg("Error: Can't close fd ");
	if (fd < 0)
	{
		write(STDERR_FILENO, "-", 1);
		tmp = fd;
		while (tmp != 0)
		{
			buf[i++] = -(tmp % 10) + '0';
			tmp /= 10;
		}
	}
	else if (fd == 0)
		buf[i++] = '0';
	else
	{
		tmp = fd;
		while (tmp > 0)
		{
			buf[i++] = (tmp % 10) + '0';
			tmp /= 10;
		}
	}
	while (i > 0)
		write(STDERR_FILENO, &buf[--i], 1);
	write(STDERR_FILENO, "\n", 1);
	exit(100);
}

/**
 * copy_loop - reads 1024-byte chunks from fd_from and writes to fd_to
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @argv: argument vector for error messages
 */
static void copy_loop(int fd_from, int fd_to, char *argv[])
{
	char buf[BUF_SIZE];
	ssize_t r, w, sent;

	while ((r = read(fd_from, buf, BUF_SIZE)) > 0)
	{
		sent = 0;
		while (sent < r)
		{
			w = write(fd_to, buf + sent, r - sent);
			if (w == -1)
			{
				close(fd_from);
				close(fd_to);
				err_file("Error: Can't write to ", argv[2], 99);
			}
			sent += w;
		}
	}
	if (r == -1)
	{
		close(fd_from);
		close(fd_to);
		err_file("Error: Can't read from file ", argv[1], 98);
	}
}

/**
 * main - copies file_from to file_to
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;

	if (argc != 3)
	{
		err_msg("Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
		err_file("Error: Can't read from file ", argv[1], 98);

	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		close(fd_from);
		err_file("Error: Can't write to ", argv[2], 99);
	}

	copy_loop(fd_from, fd_to, argv);
	close_fd(fd_from);
	close_fd(fd_to);
	return (0);
}
