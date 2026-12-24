#include <errno.h>
#include <semaphore.h>

/* Named semaphores only guard the debug log, which falls back to running without. */
sem_t	*sem_open(const char *name, int flags, ...)
{
	(void)name;
	(void)flags;
	errno = ENOSYS;
	return (SEM_FAILED);
}

int	sem_close(sem_t *sem)
{
	(void)sem;
	return (0);
}

int	sem_unlink(const char *name)
{
	(void)name;
	return (0);
}
