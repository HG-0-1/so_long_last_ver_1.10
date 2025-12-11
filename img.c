/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   img.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 18:24:40 by helfayez          #+#    #+#             */
/*   Updated: 2025/12/11 18:39:47 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	load_img(t_game *game)
{
	game -> wall = mlx_xpm_file_to_image(game->mlx, "./images/wall.xpm",
			&game->img_w, &game->img_h);
	game -> player = mlx_xpm_file_to_image(game->mlx, "./images/player.xpm",
			&game->img_w, &game->img_h);
	game -> collectible = mlx_xpm_file_to_image(game->mlx,
			"./images/collectible.xpm", &game->img_w, &game->img_h);
	game->exit = mlx_xpm_file_to_image(game->mlx, "./images/exit.xpm",
			&game->img_w, &game->img_h);
	game->floor = mlx_xpm_file_to_image(game->mlx, "./images/floor.xpm",
			&game->img_w, &game->img_h);
}

void	img_map_in_map(t_game *game, int i, int j)
{
	char	c;

	while (j < game->width)
	{
		c = game->map[i][j];
		if (c == '1')
			mlx_put_image_to_window(game->mlx, game->win, game->wall, j * 60,
				i * 60);
		else if (c == '0')
			mlx_put_image_to_window(game->mlx, game->win, game->floor, j * 60,
				i * 60);
		else if (c == 'E')
			mlx_put_image_to_window(game->mlx, game->win, game->exit, j * 60,
				i * 60);
		else if (c == 'C')
			mlx_put_image_to_window(game->mlx, game->win, game->collectible,
				j * 60, i * 60);
		else if (c == 'P')
			mlx_put_image_to_window(game->mlx, game->win, game->player, j * 60,
				i * 60);
		j++;
	}
}

void	img_in_map(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < game->height)
	{
		j = 0;
		img_map_in_map(game, i, j);
		i++;
	}
}

void	flood_fill(char **map, int x, int y)
{
	if (y < 0 || x < 0 || !map[y] || !map[y][x])
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F')
		return ;
	map[y][x] = 'F';
	flood_fill(map, x + 1, y);
	flood_fill(map, x - 1, y);
	flood_fill(map, x, y + 1);
	flood_fill(map, x, y - 1);
}

int	my_path_istrue(t_game *game)
{
	int		x;
	int		y;
	char	**temp;

	find_my_man(game);
	x = game->player_x;
	y = game->player_y;
	temp = copy_map(game);
	if (!temp)
	{
		ft_printf("error: in copy map(my_path_istrue)");
		return (0);
	}
	flood_fill(temp, x, y);
	if (!find_my_ce(temp))
	{
		free_map(temp);
		ft_printf("error in path(close in wall)");
		return (0);
	}
	free_map(temp);
	return (1);
}
