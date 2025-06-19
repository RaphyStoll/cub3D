#include "ft_debug.h"

int	ft_vdprintf(int fd, const char *format, va_list ap)
{
	return (vdprintf(fd, format, ap));
}
