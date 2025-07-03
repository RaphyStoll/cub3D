/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_debug.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 17:19:55 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 20:24:50 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @file ft_debug.c
 * @brief Debugging utility functions for logging and synchronization.
 * 
 * This file provides functions to facilitate debugging by logging messages
 * to a file or standard output. It includes thread-safe logging using
 * semaphores and supports formatted output.supports formatted output.
 * 
 * Features:features include:
 * - Initialization of a debug logging system with optional file output.
 * - Thread-safe logging using named semaphores.
 * - Custom implementations of formatted output functions.(`ft_dprintf` and `ft_vdprintf`).
 * - Graceful cleanup of resources during shutdown.
 * 
 * Usage:
 * 1. Call `init_debug()` to initialize the logging system.
 * 2. Use `print_debug()` or `printf_debug()` to log messages.
 * 3. Call `close_debug_fd()` to clean up resources when done.
 * 
 * Global Variables:
 * - `g_debug_fd`: File descriptor for the debug log file.
 * - `g_debug_mode`: Debug mode flag (set based on `DEBUG_MODE` macro).
 * - `g_sem_write`: Semaphore for synchronizing debug output.
 * 
 * Dependencies:
 * - `<stdarg.h>` for variadic functions.
 * - `<semaphore.h>` for semaphore operations.
 * - `<fcntl.h>` and `<unistd.h>` for file operations.
 * - `<sys/stat.h>` for file permissions.
 * 
 * Note:
 * Ensure that the `DEBUG_FILE` and `SEM_NAME_WRITE` macros are defined
 * appropriately in the project to specify the debug log file path and
 * semaphore name, respectively.
 */

#include "ft_debug.h"

int g_debug_fd = 0;
int g_debug_mode = 0;
sem_t *g_sem_write = NULL;

/**
 * @brief Alternative implementation of ft_dprintf when extended printf lib 
 * is not linked to the project.
 * 
 * This is used internally by the debug module and should not be exposed in headers.
 */
static int	debug_dprintf(int fd, const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = vdprintf(fd, format, args);
	va_end(args);
	return (ret);
}

/**
 * @brief Prints a debug message to the appropriate output.
 *
 * This function writes a debug message, prefixed with the process ID, to a 
 * specified debug file descriptor or to the standard output if the file 
 * descriptor is not valid. It also ensures thread-safe access to the output 
 * by using a semaphore if available.
 *
 * @param msg The debug message to be printed.
 *
 * The function performs the following steps:
 * 1. If a semaphore (`g_sem_write`) is available, it waits for access.
 * 2. Checks the global debug file descriptor (`g_debug_fd`):
 *    - If valid (`fd > 0`), writes the message to the file descriptor using
 *      `ft_dprintf`.
 *    - Otherwise, writes the message to the standard output using `printf`.
 * 3. If a semaphore was used, it releases the semaphore after writing.
 *
 * Global Variables:
 * - `g_sem_write`: A semaphore used to synchronize access to the output.
 * - `g_debug_fd`: A global file descriptor for debug output.
 *
 * Note:
 * Ensure that `g_sem_write` and `g_debug_fd` are properly initialized before 
 * calling this function to avoid undefined behavior.
 */
void	print_debug(char *msg)
{
	int	fd;

	if (g_sem_write)
		sem_wait(g_sem_write);
	fd = g_debug_fd;
	if (fd > 0)
		debug_dprintf(fd, "--%i-- %s\n", getpid(), msg);
	else
		printf("--%i-- %s\n", getpid(), msg);
	if (g_sem_write)
		sem_post(g_sem_write);
}

/**
 * @brief A debug printing function that writes formatted output to a file 
 * descriptor.
 * 
 * This function is used to print debug messages to a specified file descriptor.
 * It prepends the process ID to the output and supports formatted strings 
 * similar to printf. If a semaphore is provided, it ensures thread-safe access
 * to the output resource.
 * 
 * @param format The format string, similar to printf, specifying how subsequent 
 *               arguments are converted for output.
 * @param ...    Additional arguments to be formatted and printed according to 
 *               the format string.
 * 
 * @return int The total number of characters written, or a negative value if an 
 *             error occurs.
 * 
 * @note If the global file descriptor `g_debug_fd` is invalid (<= 0), the output 
 *       defaults to `STDOUT_FILENO`. Thread safety is managed using the global 
 *       semaphore `g_sem_write` if it is initialized.
 */
int	printf_debug(const char *format, ...)
{
	va_list	args;
	int		ret;
	int		fd;

	ret = 0;
	if (g_sem_write)
		sem_wait(g_sem_write);
	fd = g_debug_fd;
	if (fd <= 0)
		fd = STDOUT_FILENO;
	if (PRINT_PID)
		ret = ft_dprintf(fd, "--%i-- ", getpid());
	va_start(args, format);
	ret += vdprintf(fd, format, args);
	va_end(args);
	if (g_sem_write)
		sem_post(g_sem_write);
	return (ret);
}

/**
 * close_debug_fd - Closes the debug file descriptor and cleans up resources.
 *
 * This function performs the following operations:
 * 1. Sets the permissions of the debug file to allow read, write, and execute
 *    access for the owner, group, and others.
 * 2. Closes and unlinks the semaphore used for writing if it exists.
 * 3. Closes the debug file descriptor if it is valid and not one of the standard
 *    file descriptors (STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO).
 * 4. Resets the global debug file descriptor to 0.
 *
 * Return:
 * - Returns the result of the `close` system call if the debug file descriptor
 *   was valid and closed successfully.
 * - Returns 1 if the debug file descriptor was not valid or no action was needed.
 */
int	close_debug_fd(void)
{
	int		fd;
	mode_t	permissions;

	permissions = S_IRWXU | S_IRWXG | S_IRWXO;
	chmod(DEBUG_FILE, permissions);
	fd = g_debug_fd;
	if (g_sem_write)
	{
		sem_close(g_sem_write);
		sem_unlink(SEM_NAME_WRITE);
		g_sem_write = NULL;
	}
	if (fd > 0 && fd != STDOUT_FILENO && fd != STDIN_FILENO && fd != STDERR_FILENO)
	{
		g_debug_fd = 0;
		return (close(fd));
	}
	g_debug_fd = 0;
	return (1);
}

/**
 * @brief Initialize the semaphore used for synchronizing debug output
 * 
 * This function creates a named semaphore that ensures debug messages don't
 * get interleaved when multiple processes or threads write simultaneously.
 * The semaphore is initialized with a value of 1 (available).
 * 
 * @return true if semaphore initialization succeeded
 * @return false if semaphore initialization failed
 */
bool	init_semaphore(void)
{
	sem_unlink(SEM_NAME_WRITE);
	g_sem_write = sem_open(SEM_NAME_WRITE, O_CREAT, \
		S_IRUSR | S_IWUSR, 1);
	if (g_sem_write == SEM_FAILED)
	{
		g_sem_write = NULL;
		return (false);
	}
	return (true);
}

/**
 * @brief Initialize the debug logging system
 * 
 * Sets up the debug log file and synchronization mechanisms:
 * 1. Creates the debug log file (removing any existing file)
 * 2. Opens the file with appropriate permissions
 * 3. Falls back to STDOUT if file creation fails
 * 4. Sets debug mode based on DEBUG_MODE define
 * 5. Initializes the semaphore for thread-safe logging
 * 
 * Call this function before using any other debug functions.
 * 
 * @return true if initialization was completely successful
 * @return false if there were issues (semaphore failed, etc.)
 */
bool	init_debug(void)
{
	char		*file;
	mode_t		mode;

	mode = 0644;
	if (!DEBUG_MODE)
		return (false);
	file = strdup(DEBUG_FILE);
	if (!file)
	{
		fprintf(stderr, "Error: Memory allocation failed for debug file path.\n");
		return (false);
	}
	unlink(file);
	g_debug_fd = open(file, O_CREAT | O_WRONLY, mode);
	free(file);
	if (g_debug_fd < 0)
	{
		perror("Error: Failed to open debug file");
		g_debug_fd = STDOUT_FILENO;
	}
	if (DEBUG_MODE)
		g_debug_mode = DEBUG_MODE;
	if (!init_semaphore())
	{
		fprintf(stderr, 
			"Warning: Could not initialize semaphore. Debug output may be interleaved.\n");
		return (false);
	}
	print_debug("File descriptor and semaphore initialized. Logging to file started.\n");
	return (true);
}

/* Note: ft_vdprintf est implémenté dans ft_printf.c */
extern int	ft_vdprintf(int fd, const char *format, va_list ap);
