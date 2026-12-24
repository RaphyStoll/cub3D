/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state_machine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 13:46:38 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 15:37:55 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// TODO: printf -> print_debug
// TODO: verifier les potentiel bugs
// TODO: normer
// TODO: add les son dans chaque state

static void	print_state(t_data *data);
static bool	state_machine_next(t_data *data);

bool	state_machine(t_data *data)
{
	if (!data)
		return (false);
	if (DEBUG_MODE == 1)
		print_state(data);
	if (data->state == MENU)
	{
		if (!prosses_menu(data))
			return (false);
		return (true);
	}
	else if (data->state == GAME)
	{
		if (!prosses_game(data))
			return (false);
		return (true);
	}
	else if (data->state == OPTION)
	{
		if (!prosses_option(data))
			return (false);
		return (true);
	}
	state_machine_next(data);
	return (false);
}

static bool	state_machine_next(t_data *data)
{
	if (data->state == DEAD)
	{
		if (!prosses_dead(data))
			return (false);
		return (true);
	}
	else if (data->state == SELECT)
		return (prosses_select(data));
	else if (data->state == WON)
		return (prosses_won(data));
	else if (data->state == WAITED)
		return (prosses_waited(data));
	else if (data->state == EXIT)
	{
		if (prosses_exit(data))
			return (false);
		return (true);
	}
	return (false);
}

static void	print_state(t_data *data)
{
	if (!data)
		return ;
	if (data->state == MENU)
		print_debug("State: MENU\n");
	else if (data->state == GAME)
		print_debug("State: GAME\n");
	else if (data->state == OPTION)
		print_debug("State: OPTION\n");
	else if (data->state == EXIT)
		print_debug("State: EXIT\n");
	else if (data->state == DEAD)
		print_debug("State: DEAD\n");
	else if (data->state == SELECT)
		print_debug("State: SELECT\n");
	else if (data->state == WON)
		print_debug("State: WON\n");
	else if (data->state == WAITED)
		print_debug("State: WAITED\n");
	else
		print_debug("State: UNKNOWN\n");
}
