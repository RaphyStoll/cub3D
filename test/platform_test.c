/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform_test.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:54:07 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:55:48 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/platform.h"
#include <stdio.h>
#include <stdlib.h>

#if OS_MAC
# include "../minilibx_opengl/mlx.h"
#else
# include "../minilibx-linux/mlx.h"
#endif

typedef struct s_data
{
	void	*mlx;
	void	*win;
}	t_data;

int	key_hook(int keycode, t_data *data)
{
	printf("Keycode pressed: %d\n", keycode);
	if (keycode == KEY_ESC)
	{
		mlx_destroy_window(data->mlx, data->win);
		mlx_destroy_display(data->mlx);
		exit(0);
	}
	return (0);
}

int	close_hook(t_data *data)
{
	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	exit(0);
}

int	main(void)
{
	t_data	data;

	data.mlx = mlx_init();
	if (!data.mlx)
	{
		printf("Error: Failed to initialize MLX\n");
		return (1);
	}

	data.win = mlx_new_window(data.mlx, 800, 600, "Test MLX - Press keys to see keycodes");
	if (!data.win)
	{
		printf("Error: Failed to create window\n");
		return (1);
	}

#if OS_MAC
	printf("Platform: macOS\n");
#else
	printf("Platform: Linux\n");
#endif

	printf("MLX window opened successfully! :)\n");
	printf("Press any key to see its keycode.\n");
	printf("Press ESC to quit!!\n");

	mlx_key_hook(data.win, key_hook, &data);
	mlx_hook(data.win, 17, 0, close_hook, &data);

	mlx_loop(data.mlx);

	return (0);
}
