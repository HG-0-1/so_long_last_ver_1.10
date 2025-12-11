/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 12:04:44 by helfayez          #+#    #+#             */
/*   Updated: 2025/12/07 15:54:44 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	destroy_img(t_game *game)
{
	if (!game || !game->mlx)
		return ;
	if (game->wall)
		mlx_destroy_image(game->mlx, game->wall);
	if (game->floor)
		mlx_destroy_image(game->mlx, game->floor);
	if (game->player)
		mlx_destroy_image(game->mlx, game->player);
	if (game->collectible)
		mlx_destroy_image(game->mlx, game->collectible);
	if (game->exit)
		mlx_destroy_image(game->mlx, game->exit);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	if (game->map)
		free_map(game->map);
}

void	close_window_free(t_game *game)
{
	if (!game)
		exit(0);
	destroy_img(game);
	if (game->win)
	{
		game->win = NULL;
	}
	if (game->mlx)
	{
		game->mlx = NULL;
	}
	if (game->map)
	{
		game->map = NULL;
	}
	exit(0);
}

int	close_window(t_game *param)
{
	close_window_free(param);
	return (0);
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

int	ch_img(t_game *game)
{
	if (!game->wall || !game->floor || !game->exit || !game->player
		|| !game->collectible)
	{
		ft_printf("Error: failed to load one or more images\n");
		destroy_img(game);
		return (1);
	}
	return (0);
}
