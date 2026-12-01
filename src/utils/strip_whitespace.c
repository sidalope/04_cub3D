/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strip_whitespace.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:34:21 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/01 12:47:26 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	strip_space_and_newl(char *str)
{
	if (!str)
		return ;
	strip_newline(str);
	str = skip_whitespace(str);
	while (*str && !is_whitespace(*str))
		str++;
	*str = 0;
}
