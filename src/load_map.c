/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 18:46:09 by abanuelo          #+#    #+#             */
/*   Updated: 2025/11/12 11:06:45 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	load_map(t_game *s_game)
{
	s_game->fd = open(s_game->map_path, O_RDONLY);
	if (s_game->fd < 0)
		return ;
	else
		close(s_game->fd);
	open_close(1, s_game);
	open_close(2, s_game);
	s_game->map = malloc (sizeof(char *) * (s_game->lines + 1));
	if (!s_game->map)
		return ;
	open_close(3, s_game);
	s_game->map[s_game->lines] = NULL;
}

int	count_lines(int fd)
{
	size_t	i;
	char	*line;

	i = 0;
	line = get_next_line(fd);
	while (line != NULL)
	{
		free(line);
		line = get_next_line(fd);
		i++;
	}
	free(line);
	return ((int)i);
}

int	count_width(int fd, t_game *s_game, size_t i, char *line)
{
	int		j;

	j = 1;
	while (j < s_game->lines)
	{
		free(line);
		line = get_next_line(fd);
		if (line && j == s_game->lines - 1 && i != ft_strlen(line) + 1)
		{
			free(line);
			return (-1);
		}
		else if (line && j == s_game->lines - 1)
			break ;
		if (line && i != ft_strlen(line))
		{
			free(line);
			return (-1);
		}
		j++;
	}
	free(line);
	return ((int)i);
}

void	read_map(int fd, t_game *s_game)
{
	int	i;

	i = 0;
	while (i < s_game->lines)
	{
		s_game->map[i] = get_next_line(fd);
		if (!s_game->map[i])
			break ;
		i++;
	}
}

void	open_close(int i, t_game *s_game)
{
	size_t	j;
	char	*line;

	s_game->fd = open(s_game->map_path, O_RDONLY);
	if (i == 1)
		s_game->lines = count_lines(s_game->fd);
	else if (i == 2)
	{
		line = get_next_line(s_game->fd);
		if (!line)
			return ;
		j = ft_strlen(line);
		s_game->width = count_width(s_game->fd, s_game, j, line);
	}
	else if (i == 3)
		read_map(s_game->fd, s_game);
	get_next_line(-1);
	close (s_game->fd);
}
