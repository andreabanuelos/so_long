/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 19:00:13 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/10 20:22:19 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_path(t_game *game)
{
	int		i;
	char	**map;

	i = 0;
	map = malloc(sizeof(char *) * (game->lines + 1));
	if (!map)
		return (0);
	while (i < (game->lines))
	{
		map[i] = malloc(sizeof(char) * game->width + 1);
		if (!map[i])
		{
			while (i-- > 0)
				free(map[i]);
			free(map);
			return (0);
		}
		i++;
	}
	map[i] = NULL;
	return (check_map(game, map));
}

int	check_map(t_game *game, char **map)
{
	copy_map(game, map);
	flood_fill(game, map, game->px, game->py);
	if (!check_reachable(map))
	{
		free_map(map);
		free_map(game->map);
		ft_printf("Error\n");
		ft_printf("Imposible recoger todos los coleccionables y salir\n");
		return (0);
	}
	free_map(map);
	return (1);
}

void	copy_map(t_game *game, char **map)
{
	int		i;
	int		j;

	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			map[i][j] = game->map[i][j];
			if (map[i][j] == 'P')
			{
				game->px = i;
				game->py = j;
			}
			j++;
		}
		map[i][j] = '\0';
		i++;
	}
}

void	flood_fill(t_game *game, char **map, int i, int j)
{
	if (i < game->lines && i >= 0 && j < (game->width - 1) && j >= 0)
	{
		if (map[i][j] == '1' || map[i][j] == 'F')
			return ;
		if (map[i][j] == 'E')
			map[i][j] = '1';
		else
		{
			map[i][j] = 'F';
			flood_fill(game, map, i + 1, j);
			flood_fill(game, map, i - 1, j);
			flood_fill(game, map, i, j + 1);
			flood_fill(game, map, i, j - 1);
		}
	}
}

int	check_reachable(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'E' || map[i][j] == 'C')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}
