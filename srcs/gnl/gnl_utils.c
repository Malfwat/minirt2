/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 16:46:13 by admoufle          #+#    #+#             */
/*   Updated: 2026/11/29 23:27:48 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_gnl.h"
#include "str.h"

void	free_gnl(t_buf **head)
{
	t_buf	*lst;
	void	*tmp;
	int		i;


	i = 0;
	while (i < FD_MAX)
	{
		lst = head[i];
		head[i] = NULL;
		while (lst)
		{
			tmp = lst;
			free(lst->ptr);
			lst = lst->next;
			free(tmp);
		}
		i++;
	}
}

t_buf	*get_last_node(t_buf *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void	concate(char *buffer, t_buf *head)
{
	size_t	len;

	while (head)
	{
		len = ft_strlen(head->ptr);
		ft_memcpy(buffer, head->ptr, len);
		head = head->next;
		buffer += len;
	}
	*buffer = 0;
}
