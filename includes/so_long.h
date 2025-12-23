/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 17:05:26 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/11 12:03:03 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "get_next_line/get_next_line.h"
# include "mlx.h"
# include "libft/libft.h"
# include "printf/ft_printf.h"
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
	char	*addr;
	int		bpp;
	int		ll;
	int		endian;
}	t_img;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	t_img	img_floor;
	t_img	img_player;
	t_img	img_collectible;
	t_img	img_wall;
	t_img	img_exit;
	char	*map_path;
	char	**map;
	int		fd;
	int		lines;
	int		width;
	int		movements;
	int		collectible;
	int		collected;
	int		px;
	int		py;
}	t_game;

void	load_map(t_game *s_game);
void	read_map(int fd, t_game *s_game);
void	open_close(int i, t_game *s_game);
void	render_map(t_game *game, int y);
void	free_map(char **map);
void	copy_map(t_game *game, char **map);
void	flood_fill(t_game *game, char **map, int x, int y);
void	if_floor(t_game *game, int dx, int dy);
void	if_collectible(t_game *game, int dx, int dy);
void	init_all(t_game *game);
void	instructions(t_game	*game);

int		check_extension(const char *filename);
int		load_images(t_game *game);
int		load_wall(t_game *game);
int		load_player(t_game *game);
int		load_collectible(t_game *game);
int		load_exit(t_game *game);

int		count_lines(int fd);
int		count_width(int fd, t_game *s_game, size_t i, char *line);
int		validate_path(t_game *game);
int		check_reachable(char **map);
int		check_errors(t_game *game);
int		load_mlx(t_game *game);

int		validate_map(t_game *game);
int		check_valid_chars(t_game *game);
int		count_chars(t_game *game, int p, int c, int e);
int		check_walls(t_game *game);
int		handle_key(int key, t_game *game);
int		if_exit(t_game *game);
int		close_game(t_game *game);
int		move_player(t_game *game, int dx, int dy);
int		close_on_error(t_game *game);
int		check_map(t_game *game, char **map);

char	*ft_rest(char *buffer);
char	*ft_line(char *buffer);
char	*get_next_line(int fd);
char	*ft_read_fd(int fd, char *buffer);
char	*ft_free(char *buffer, char *storage);

#endif