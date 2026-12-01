/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_print_configs.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:09:54 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/01 10:44:37 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	print_map(t_game *game)
{
	int		i;

	i = 0;
	printf("\n~ Map ~\n");
	printf("map height: %i\n", game->config.map_h);
	printf("map width: %i\n", game->config.map_w);
	printf("\n");
	while (game->config.map && game->config.map[i])
	{
		printf("|%s|\n", game->config.map[i]);
		i++;
	}
	printf("\n");
}

void	debug_print_configs(t_game *game)
{
	printf("\n~ Configs ~\n");
	printf("texture file 1: %s\n", game->tex[0].addr);
	printf("texture file 2: %s\n", game->tex[1].addr);
	printf("texture file 3: %s\n", game->tex[2].addr);
	printf("texture file 4: %s\n", game->tex[3].addr);
	printf("ceiling colour: %i\n", game->config.ceil_color);
	printf("floor colour: %i\n", game->config.floor_color);
	print_map(game);
	printf("spawn x: %i\n", game->config.spawn_x);
	printf("spawn y: %i\n", game->config.spawn_y);
	printf("spawn dir: %c\n", game->config.spawn_dir);
}
