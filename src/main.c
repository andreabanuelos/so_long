/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 17:05:21 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/12 11:36:52 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2 || !check_extension(argv[1]))
		return (
			ft_printf("Error\nForma correcta: ./so_long maps/(mapa.ber)\n"), 1);
	game.map_path = argv[1];
	load_map(&game);
	if (!check_errors(&game))
		return (1);
	game.mlx = mlx_init();
	if (!load_mlx(&game))
		return (1);
	instructions(&game);
	mlx_loop(game.mlx);
	free_map(game.map);
	return (0);
}

void	instructions(t_game	*game)
{
	render_map(game, 0);
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_key_hook(game->win, handle_key, game);
}

int	check_errors(t_game *game)
{
	if (game->fd == -1)
		return (ft_printf("Error\nNo se pudo abrir el archivo\n"), 0);
	init_all(game);
	if (!game->map || !game->map[0])
	{
		close_on_error(game);
		return (ft_printf("Error\nNo se puede cargar el mapa\n"), 0);
	}
	if (game->width == -1)
	{
		close_on_error(game);
		return (ft_printf("Error\nEl mapa debe ser rectangular\n"), 0);
	}
	if (!validate_map(game))
		return (0);
	if (!validate_path(game))
		return (0);
	return (1);
}

int	load_mlx(t_game *game)
{
	if (load_images(game))
	{
		close_on_error(game);
		return (0);
	}
	if (!game->mlx)
	{
		free_map(game->map);
		return (printf("Error\nNo se pudo iniciar MLX\n"), 0);
	}
	game->win = mlx_new_window(game->mlx, 32 * (game->width - 1),
			32 * game->lines, "so_long - test");
	if (!game->win)
	{
		free_map(game->map);
		return (printf("Error\nNo se pudo crear la ventana\n"), 0);
	}
	return (1);
}

int	check_extension(const char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	if (filename [len - 4] == '.' && filename [len - 3] == 'b'
		&& filename [len - 2] == 'e' && filename [len - 1] == 'r')
		return (1);
	return (0);
}
