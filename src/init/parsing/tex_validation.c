/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tex_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:10:38 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/01 13:28:45 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	validate_textures(t_game *game)
{
	int 	i;
	int		len;
	char	*tex;

	i = 0 ;
	len = 0;
	tex = game->config.tex[i];
	while (i < 4)
	{
		printf("bang\n");
		printf("%s\n", tex);
		len = ft_strlen(tex);
		if (len < 5)
			exit_error(game, "Invalid texture definition", ERR_INVALID_CUB);
		if(!ft_strnstr(&tex[len - 4], ".xpm", 4))
			exit_error(game, "Invalid texture definition", ERR_INVALID_CUB);
		tex = game->config.tex[++i];
	}
}
