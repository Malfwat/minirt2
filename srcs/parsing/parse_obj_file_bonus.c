/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_obj_file_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 23:39:06 by me                #+#    #+#             */
/*   Updated: 2026/12/01 01:09:36 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_error.h"
#include "rt_struct.h"
#include "rt_gnl.h"
#include "rt_parsing.h"
#include "str.h"

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

enum e_objfile_comp
{
	v,
	vt,
	vn,
	f,
	none_count
};

enum e_objfile_comp get_type(char *str)
{
	if (!ft_strcmp(str, "v"))
		return (v);
	if (!ft_strcmp(str, "vt"))
		return (vt);
	if (!ft_strcmp(str, "vn"))
		return (vn);
	if (!ft_strcmp(str, "f"))
		return (f);
	return (none_count);
}

typedef struct s_objfile_comp
{
	t_vec3	pos;
	struct s_objfile_comp *next;
}	t_objfile_comp;


static size_t	pass_wspace(char *str)
{
	size_t	index;

	index = 0;
	while (ft_strchr(RT_WSPACE, str[index]) && str[index])
		index++;
	return (index);
}


static int	ft_count_word(char const *s, char const *charset)
{
	unsigned int	i;
	unsigned int	x;

	x = 0;
	i = -1;
	while (s && s[++i])
		if ((!ft_strchr(charset, s[i]) && ft_strchr(charset, s[i + 1]))
		|| (!ft_strchr(charset, s[i]) && s[i + 1] == 0))
			x++;
	return (x);
}

t_err	get_objfile_comp_coordinate(char *str, t_objfile_comp *node, int nb_column)
{
	t_objfile_comp	a;
	
	null_terminate_component(str);
	if (!ft_atof(str, 10, &node->pos.x))
		return (invalid_double_value);
	str = str + ft_strlen(str) + 1;
	str += pass_wspace(str);
	null_terminate_component(str);
	if (!ft_atof(str, 10, &node->pos.y))
		return (invalid_double_value);
	if (nb_column == 2)
		return (ok);
	str = str + ft_strlen(str) + 1;
	str += pass_wspace(str);
	null_terminate_component(str);
	if (!ft_atof(str, 10, &node->pos.z))
		return (invalid_double_value);
	return (ok);
}

void	free_objfile_comp_tab(t_objfile_comp **tab)
{
	int				i;
	void			*ptr;
	t_objfile_comp	*lst;

	i = 0;
	while (i < 3)
	{
		lst = tab[i];
		while (lst)
		{
			ptr = lst;
			lst = lst->next;
			free(ptr);
		}
		i++;
	}
}

t_objfile_comp	*apex_lst_to_tab(t_objfile_comp **head, int size)
{
	t_objfile_comp	*tab;
	t_objfile_comp	*lst;
	void	*ptr;

	tab = malloc(sizeof(t_objfile_comp) * size);
	if (!tab)
		return (NULL);
	lst = *head;
	while (--size >= 0)
	{
		tab[size] = *lst;
		ptr = lst;
		lst = lst->next;
		free(ptr);
	}
	*head = NULL;
	return (tab);
}

t_err	add_comp(char *str, t_objfile_comp **head, enum e_objfile_comp comp)
{
	t_objfile_comp	*new_node;
	t_objfile_comp	value;
	t_err		err;
	int			expected;

	str += pass_wspace(str);
	expected = 2;
	if (comp == v || comp == vn)
		expected = 3;
	if (ft_count_word(str, RT_WSPACE) != expected)
		return (false);
	err = get_objfile_comp_coordinate(str, &value, expected);
	if (err != ok)
		return (err);
	new_node = malloc(sizeof(t_objfile_comp));
	if (!new_node)
		return (syscall_err);
	*new_node = value;
	new_node->next = *head;
	*head = new_node;
	return (ok);
}

t_err	get_comp_tab(t_fd fd, t_objfile_comp *tab[3], int count[4])
{
	enum e_objfile_comp	type;
	void				*garbage;
	char		 		*str;
	t_err				err;

	str = gnl(fd);
	while (str)
	{
		garbage = str;
		str += pass_wspace(str);
		null_terminate_component(str);
		type = get_type(str + pass_wspace(str));
		if (type != none_count)
		{
			count[type]++;
			err = add_comp(str + ft_strlen(str) + 1, &tab[type], type);
			if (err != ok)
				return (free_objfile_comp_tab(tab), err);
		}
		free(garbage);
		str = gnl(fd);
	}
	return (ok);
}

t_err	parse_obj_file(t_fd	fd)
{
	t_objfile_comp	*lsts[3];
	t_objfile_comp	*tab[3];
	int				count[4];

	ft_bzero(lsts, sizeof(t_objfile_comp *) * 3);
	ft_bzero(tab, sizeof(t_objfile_comp *) * 3);
	ft_bzero(count, sizeof(int) * 4);

	if (get_comp_tab(fd, lsts, count) != ok)
		return (1);
	tab[v] = apex_lst_to_tab(&lsts[v], count[v]);
	if (!tab[v])
		return (free_objfile_comp_tab(lsts), free_objfile_comp_tab(tab), 0);	
	return (free_objfile_comp_tab(lsts), free_objfile_comp_tab(tab), 0);
}
