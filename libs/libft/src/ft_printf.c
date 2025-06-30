/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:39:55 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:39:56 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <unistd.h>

#include "libft.h"
#include "t_spec.h"
#include "free_spec.h"
#include "parse_format_str.h"
#include "split_format_str.h"

extern int	ft_vdprintf(int fd, const char *format, va_list ap);

int	write_output(int fd, t_spec_list *specs, va_list args)
{
	int	written_bytes;
	int	total_written_bytes;

	total_written_bytes = 0;
	while (1)
	{
		written_bytes = output_conversions(fd, specs->content, args);
		if (written_bytes == -1)
			return (-1);
		total_written_bytes += written_bytes;
		if (!specs->next)
			break ;
		else
			specs = specs->next;
	}
	return (total_written_bytes);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = ft_vdprintf(STDOUT_FILENO, format, args);
	va_end(args);
	return (ret);
}

int	ft_eprintf(const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = ft_vdprintf(STDERR_FILENO, format, args);
	va_end(args);
	return (ret);
}

int	ft_vdprintf(int fd, const char *format, va_list args)
{
	t_spec_list	*specs;
	int			written_bytes;

	specs = NULL;
	if (!get_specs_str_from_format_str(format, &specs))
		return (-1);
	ft_lstiter((t_list *)specs, &parse_spec);
	written_bytes = write_output(fd, specs, args);
	free_specs(&specs);
	return (written_bytes);
}


int	ft_dprintf(int fd, const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = ft_vdprintf(fd, format, args);
	va_end(args);
	return (ret);
}
