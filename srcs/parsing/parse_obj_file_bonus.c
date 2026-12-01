/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_obj_file_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 23:39:06 by me                #+#    #+#             */
/*   Updated: 2026/12/01 15:19:30 by me               ###   ########.fr       */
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

t_err	obj_to_tr(char *str, t_objfile_comp *tabs[3], t_obj **head)
{
	t_obj	tr;
	int		nb_corner;
	int		i;

	nb_corner = ft_count_word(str, RT_WSPACE);
	if (nb_corner < 3)
		return (bad_tr_config);
	i = 0;
	printf("nb_corner:%i, str:-%s-\n", nb_corner, str);
	while (i < nb_corner)
	{
		printf("%i/%i/%i\t", str[0] - '0', str[2] - '0', str[4] - '0');
		str = ft_strchr_set(str, RT_WSPACE);
		if (str)
			str += pass_wspace(str);
		i++;
	}
	printf("\n");
	return (ok);
}

t_err	get_comp_tabs(t_fd fd, t_objfile_comp *tab[3], int count[4], t_objfile_comp *ddd[3])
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
		if (!*str || *str == '#')
		{
			free(garbage);
			str = gnl(fd);
			continue ;
		}
		null_terminate_component(str);
		type = get_type(str);
		if (type == f)
			break ;
		str = str + ft_strlen(str) + 1;
		if (type != none_count && type != f)
		{
			count[type]++;
			err = add_comp(str, &tab[type], type);
			if (err != ok)
				return (free_objfile_comp_tab(tab), err);
		}
		free(garbage);
		str = gnl(fd);
	}
	if (lsts_to_tabs(tab, ddd, count) != ok)
		return (syscall_err);
	while (str)
	{
		garbage = str;
		str += pass_wspace(str);
		if (!*str || *str == '#')
		{
			free(garbage);
			str = gnl(fd);
			continue ;
		}
		null_terminate_component(str);
		type = get_type(str);
		if (type != f)
			return (gnl(FREE_GNL), bad_tr_config);
		str = str + ft_strlen(str) + 1;
		obj_to_tr(str, ddd, NULL);
		free(garbage);
		str = gnl(fd);
	}
	
	return (ok);
}

t_err	lsts_to_tabs(t_objfile_comp *lsts[3], t_objfile_comp *tabs[3], int count[4])
{
	tabs[v] = apex_lst_to_tab(&lsts[v], count[v]);
	if (!tabs[v])
		return (free_objfile_comp_tab(tabs), syscall_err);
	tabs[vt] = apex_lst_to_tab(&lsts[vt], count[vt]);
	if (!tabs[vt])
		return (free_objfile_comp_tab(tabs), syscall_err);
	tabs[vn] = apex_lst_to_tab(&lsts[vn], count[vn]);
	if (!tabs[vn])
		return (free_objfile_comp_tab(tabs), syscall_err);
	return (ok);
}

t_err	parse_obj_file(t_fd	fd, t_obj **tr_lst)
{
	t_objfile_comp	*lsts[3];
	t_objfile_comp	*tab[3];
	int				count[4];
	t_err			err;

	ft_bzero(lsts, sizeof(t_objfile_comp *) * 3);
	ft_bzero(tab, sizeof(t_objfile_comp *) * 3);
	ft_bzero(count, sizeof(int) * 4);

	(void)tr_lst;
	err = get_comp_tabs(fd, lsts, count, tab);
	close(fd);
	if (err != ok)
		return (err);
	//err = lsts_to_tabs(lsts, tab, count);
	//if (err != ok)
		//return (free_objfile_comp_tab(lsts), err);
	return (free_objfile_comp_tab(tab), ok);
}
