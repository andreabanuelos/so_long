/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movements.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 19:13:28 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/10 20:24:06 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	if_floor(t_game *game, int dx, int dy)
{
	int	x;
	int	y;

	x = game->px;
	y = game->py;
	mlx_put_image_to_window(game->mlx, game->win, game->img_floor.img,
		y * 32, x * 32);
	mlx_put_image_to_window(game->mlx, game->win, game->img_player.img,
		(y + dy) * 32, (x + dx) * 32);
	game->map[x][y] = '0';
	game->map[x + dx][y + dy] = 'P';
	game->px = x + dx;
	game->py = y + dy;
}

void	if_collectible(t_game *game, int dx, int dy)
{
	int	x;
	int	y;

	x = game->px;
	y = game->py;
	mlx_put_image_to_window(game->mlx, game->win, game->img_floor.img,
		y * 32, x * 32);
	mlx_put_image_to_window(game->mlx, game->win, game->img_player.img,
		(y + dy) * 32, (x + dx) * 32);
	game->collected++;
	game->map[x][y] = '0';
	game->map[x + dx][y + dy] = 'P';
	game->px = x + dx;
	game->py = y + dy;
}

int	if_exit(t_game *game)
{
	int	x;
	int	y;

	x = game->px;
	y = game->py;
	if (game->collected < game->collectible)
		return (0);
	ft_printf("Movimiento: %d\n", ++game->movements);
	close_game(game);
	return (1);
}
