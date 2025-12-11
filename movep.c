/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movep.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:01:06 by helfayez          #+#    #+#             */
/*   Updated: 2025/12/11 18:38:38 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_hand(t_game *game, int new_x, int new_y)
{
	game->player_x = new_x;
	game->player_y = new_y;
	game->moves++;
	update_game(game);
}

char	ft_free1(void *ptr)
{
	free(ptr);
	return (0);
}
