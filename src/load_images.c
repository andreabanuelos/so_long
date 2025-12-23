/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_images.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 15:30:48 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/12 11:36:17 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	load_images(t_game *game)
{
	game->img_floor.img = mlx_xpm_file_to_image(game->mlx, "assets/floor.xpm",
			&game->img_floor.width, &game->img_floor.height);
	if (!game->img_floor.img)
		return (ft_printf("Error\nNo se puede cargar floor.xpm\n"), 1);
	game->img_floor.addr = mlx_get_data_addr(game->img_floor.img,
			&game->img_floor.bpp, &game->img_floor.ll, &game->img_floor.endian);
	if (!game->img_floor.img || !game->img_floor.addr)
		return (printf("Error\nNo se puede obtener addr de floor.xpm\n"), 1);
	if (load_wall(game) || load_player(game) || load_collectible(game)
		|| load_exit(game))
		return (1);
	return (0);
}

int	load_wall(t_game *game)
{
	game->img_wall.img = mlx_xpm_file_to_image(game->mlx, "assets/wall.xpm",
			&game->img_wall.width, &game->img_wall.height);
	if (!game->img_wall.img)
		return (ft_printf("Error\nNo se puede cargar wall.xpm\n"), 1);
	game->img_wall.addr = mlx_get_data_addr(game->img_wall.img,
			&game->img_wall.bpp, &game->img_wall.ll, &game->img_wall.endian);
	if (!game->img_wall.img || !game->img_wall.addr)
		return (printf("Error\nNo se puede obtener addr de wall.xpm\n"), 1);
	return (0);
}

int	load_player(t_game *game)
{
	game->img_player.img = mlx_xpm_file_to_image(game->mlx,
			"assets/player.xpm", &game->img_player.width,
			&game->img_player.height);
	if (!game->img_player.img)
		return (ft_printf("Error\nNo se puede cargar player.xpm\n"), 1);
	game->img_player.addr = mlx_get_data_addr(game->img_player.img,
			&game->img_player.bpp, &game->img_player.ll,
			&game->img_player.endian);
	if (!game->img_player.img || !game->img_player.addr)
		return (printf("Error\nNo se puede obtener addr de player.xpm\n"), 1);
	return (0);
}

int	load_collectible(t_game *game)
{
	game->img_collectible.img = mlx_xpm_file_to_image(game->mlx,
			"assets/collectible.xpm", &game->img_collectible.width,
			&game->img_collectible.height);
	if (!game->img_collectible.img)
		return (ft_printf("Error\nNo se puede cargar collectible.xpm\n"), 1);
	game->img_collectible.addr = mlx_get_data_addr(game->img_collectible.img,
			&game->img_collectible.bpp, &game->img_collectible.ll,
			&game->img_collectible.endian);
	if (!game->img_collectible.img || !game->img_collectible.addr)
		return (
			printf("Error\nNo se puede obtener addr de collectible.xpm\n"), 1);
	return (0);
}

int	load_exit(t_game *game)
{
	game->img_exit.img = mlx_xpm_file_to_image(game->mlx, "assets/exit.xpm",
			&game->img_exit.width, &game->img_exit.height);
	if (!game->img_exit.img)
		return (ft_printf("Error\nNo se puede cargar exit.xpm\n"), 1);
	game->img_exit.addr = mlx_get_data_addr(game->img_exit.img,
			&game->img_exit.bpp, &game->img_exit.ll, &game->img_exit.endian);
	if (!game->img_exit.img || !game->img_exit.addr)
		return (printf("Error\nNo se puede obtener addr de exit.xpm\n"), 1);
	return (0);
}
