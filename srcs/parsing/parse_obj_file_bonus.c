/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_obj_file_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 23:39:06 by me                #+#    #+#             */
/*   Updated: 2026/11/30 00:29:42 by me               ###   ########.fr       */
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

enum e_count
{
	v,
	vt,
	vn,
	f,
	none_count
};

enum e_count	get_type(char *str)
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

static size_t	pass_wspace(char *str)
{
	size_t	index;

	index = 0;
	while (ft_strchr(RT_WSPACE, str[index]) && str[index])
		index++;
	return (index);
}

t_err	parse_obj_file(t_fd	fd)
{
	char		 	*str;
	int				count[4];
	enum e_count	i;

	ft_bzero(count, sizeof(int) * 4);
	str = gnl(fd);
	while (str)
	{
		null_terminate_component(str);
		i = get_type(str + pass_wspace(str));
		if (i != none_count)
			count[i]++;
		free(str);
		str = gnl(fd);
	}
	printf("v:%i, vt:%i, vn:%i, f:%i\n", count[v], count[vt], count[vn], count[f]);
	return (ok);
}

int main(void)
{
	t_fd	fd;

	fd = open("assets/obj/cube.obj", O_RDONLY);
	if (fd < 0)
		return (1);
	parse_obj_file(fd);
	close(fd);
	return (0);
}
