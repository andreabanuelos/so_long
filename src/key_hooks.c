/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:10:51 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/07 15:50:57 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	handle_key(int key, t_game *game)
{
	int	px;
	int	py;
	int	i;

	px = 0;
	py = 0;
	if (key == 119)
		px = -1;
	if (key == 115)
		px = 1;
	if (key == 97)
		py = -1;
	if (key == 100)
		py = 1;
	if (key == 65307)
		close_game(game);
	i = move_player(game, px, py);
	return (0);
}

int	move_player(t_game *game, int dx, int dy)
{
	int	x;
	int	y;

	x = game->px;
	y = game->py;
	if (game->map[x + dx][y + dy] == '1')
		return (1);
	if (game->map[x + dx][y + dy] == 'E')
	{
		if (!if_exit(game))
			return (1);
	}
	if (dx != 0 || dy != 0)
		ft_printf("Movimiento: %d\n", ++game->movements);
	if (game->map[x + dx][y + dy] == '0')
		return (if_floor(game, dx, dy), 1);
	if (game->map[x + dx][y + dy] == 'C')
		return (if_collectible(game, dx, dy), 1);
	return (0);
}
