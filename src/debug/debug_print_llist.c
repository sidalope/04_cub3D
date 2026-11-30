/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_print_llist.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:51:59 by abisiani          #+#    #+#             */
/*   Updated: 2026/11/24 12:23:52 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	debug_print_llist(t_list **list)
{
	t_list	*tmp;

	if (!list || !*list)
		return ;
	tmp = (*list);
	while (tmp)
	{
		printf("%s\n", (char *) tmp->content);
		tmp = tmp->next;
	}
}
