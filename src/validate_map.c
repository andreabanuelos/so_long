/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 13:09:41 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/11 10:24:04 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_map(t_game *game)
{
	if (!check_valid_chars(game))
	{
		free_map(game->map);
		return (0);
	}
	if (!count_chars(game, 0, 0, 0))
	{
		free_map(game->map);
		return (0);
	}
	if (!check_walls(game))
	{
		free_map(game->map);
		return (0);
	}
	game->collected = 0;
	game->movements = 0;
	return (1);
}

int	check_valid_chars(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (game->map[i][j] != '1' && game->map[i][j] != '0' &&
					game->map[i][j] != 'P' && game->map[i][j] != 'C' &&
						game->map[i][j] != 'E' && game->map[i][j] != '\n')
				return (ft_printf("Error\nCaracteres no identificados\n"), 0);
			j++;
		}
		i++;
	}
	return (1);
}

int	count_chars(t_game *game, int p, int c, int e)
{
	int	i;
	int	j;

	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (game->map[i][j] == 'P')
				p++;
			else if (game->map[i][j] == 'C')
				c++;
			else if (game->map[i][j] == 'E')
				e++;
			j++;
		}
		i++;
	}
	game->collectible = c;
	if (p != 1 || c == 0 || e != 1)
		return (
			ft_printf(
				"Error\nNo hay 1 player, 1 exit, mínimo 1 collectible\n"), 0);
	return (1);
}

int	check_walls(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (j < (game->width - 1))
	{
		if (game->map[0][j] != '1' || game->map[game->lines - 1][j] != '1')
			return (
				ft_printf("Error\nEl mapa debe estar rodeado de muros\n"), 0);
		j++;
	}
	while (i < (game->lines))
	{
		if (game->map[i][0] != '1' || game->map[i][game->width - 2] != '1')
		{
			ft_printf("Error\nEl mapa debe estar rodeado de muros\n");
			return (0);
		}
		i++;
	}
	return (1);
}
