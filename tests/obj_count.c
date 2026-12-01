/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_count.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:08:26 by me                #+#    #+#             */
/*   Updated: 2026/12/01 14:34:53 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_error.h"
#include "rt_struct.h"

#include <fcntl.h>

t_err	parse_obj_file(t_fd	fd, t_obj **tr_lst);

int main(void)
{
	t_fd	fd;

	fd = open("assets/obj/cube.obj", O_RDONLY);
	if (fd < 0)
		return (1);
	parse_obj_file(fd, (void *)0);
	close(fd);
	return (0);
}