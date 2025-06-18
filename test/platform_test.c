/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform_test.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:57:15 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:57:32 by blucken          ###   ########.fr       */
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
	int		last_keycode;
	char	keycode_str[50];
}	t_data;

int	key_hook(int keycode, t_data *data)
{
	data->last_keycode = keycode;
	snprintf(data->keycode_str, sizeof(data->keycode_str), "Last key pressed: %d", keycode);
	
	// Effacer la fenêtre (remplir en noir)
	mlx_clear_window(data->mlx, data->win);
	
	// Afficher le texte dans la fenêtre
	mlx_string_put(data->mlx, data->win, 50, 50, 0xFFFFFF, "Press any key to see its keycode");
	mlx_string_put(data->mlx, data->win, 50, 80, 0xFFFFFF, "Press ESC to quit");
	mlx_string_put(data->mlx, data->win, 50, 120, 0x00FF00, data->keycode_str);
	
#if OS_MAC
	mlx_string_put(data->mlx, data->win, 50, 150, 0xFFFF00, "Platform: macOS");
#else
	mlx_string_put(data->mlx, data->win, 50, 150, 0xFFFF00, "Platform: Linux");
#endif

	if (keycode == KEY_ESC)
	{
		mlx_destroy_window(data->mlx, data->win);
#if !OS_MAC
		mlx_destroy_display(data->mlx);
#endif
		exit(0);
	}
	return (0);
}

int	close_hook(t_data *data)
{
	mlx_destroy_window(data->mlx, data->win);
#if !OS_MAC
	mlx_destroy_display(data->mlx);
#endif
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

	data.last_keycode = -1;
	snprintf(data.keycode_str, sizeof(data.keycode_str), "No key pressed yet");

	// Affichage initial
	mlx_string_put(data.mlx, data.win, 50, 50, 0xFFFFFF, "Press any key to see its keycode");
	mlx_string_put(data.mlx, data.win, 50, 80, 0xFFFFFF, "Press ESC to quit");
	mlx_string_put(data.mlx, data.win, 50, 120, 0x00FF00, data.keycode_str);

#if OS_MAC
	mlx_string_put(data.mlx, data.win, 50, 150, 0xFFFF00, "Platform: macOS");
#else
	mlx_string_put(data.mlx, data.win, 50, 150, 0xFFFF00, "Platform: Linux");
#endif

	mlx_key_hook(data.win, key_hook, &data);
	mlx_hook(data.win, 17, 0, close_hook, &data);

	mlx_loop(data.mlx);

	return (0);
}
