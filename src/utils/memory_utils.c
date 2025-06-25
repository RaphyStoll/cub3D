/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:35:54 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:35:54 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"


void	safe_free(void **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
}

void	free_2d_array(char ***array)
{
	int	i;

	if (!array || !*array)
		return ;

	i = 0;
	while ((*array)[i])
	{
		free((*array)[i]);
		(*array)[i] = NULL;
		i++;
	}
	free(*array);
	*array = NULL;
}

void	*safe_malloc(size_t size, t_data *data)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
	{
		if (data)
			cleanup(data);
		write(2, ERROR_MALLOC, ft_strlen(ERROR_MALLOC));
		exit(EXIT_FAILURE);
	}
	return (ptr);
}

void	check_alloc(void *ptr, t_data *data)
{
	if (!ptr)
	{
		if (data)
			cleanup(data);
		write(2, ERROR_MALLOC, ft_strlen(ERROR_MALLOC));
		exit(EXIT_FAILURE);
	}
}

void	*safe_malloc_array(size_t nmemb, size_t size, t_data *data)
{
	void	*ptr;
	size_t	total_size;

	if (nmemb == 0 || size == 0)
		return (malloc(0));
	if (size > 0 && nmemb > SIZE_MAX / size)
	{
		if (data)
			cleanup(data);
		write(2, "Error: Memory allocation would overflow\n", 39);
		exit(EXIT_FAILURE);
	}
	total_size = nmemb * size;
	ptr = malloc(total_size);
	if (!ptr)
	{
		if (data)
			cleanup(data);
		write(2, ERROR_MALLOC, ft_strlen(ERROR_MALLOC));
		exit(EXIT_FAILURE);
	}
	ft_memset(ptr, 0, total_size);
	return (ptr);
}
