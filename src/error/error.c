/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 13:30:17 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 10:55:52 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* A fatal cub3D error */
void	exit_error(t_game *game, char *context, char *error_id)
{
	ft_putstr_fd("Error\n", STDERR_FILENO);
	ft_putstr_fd(error_id, STDERR_FILENO);
	if (context)
	{
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putstr_fd(context, STDERR_FILENO);
	}
	ft_putstr_fd("\n", STDERR_FILENO);
	clean_up(game);
	exit(1);
}

/* A fatal system error */
void	exit_syserror(t_game *game, char *context, char *error_id)
{
	ft_putstr_fd("Error\n", STDERR_FILENO);
	ft_putstr_fd(error_id, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	if (context)
	{
		ft_putstr_fd(context, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
	}
	perror(NULL);
	clean_up(game);
	exit(1);
}
