/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_tr_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:06:55 by me                #+#    #+#             */
/*   Updated: 2026/11/29 01:46:49 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_parsing.h"

t_getter	*get_tr_getter(void)
{
	static t_getter	tab[10] = {
		get_vec3,
		get_vec3,
		get_vec3,
		get_color,
		get_intensity,
		get_exposant,
		get_checker_size,
		get_ppm,
		get_ppm,
		(void *)0
	};

	return (tab);
}

t_pass	*get_tr_passer(void)
{
	static t_pass	tab[10] = {
		pass_component,
		pass_component,
		pass_component,
		pass_color,
		pass_component,
		pass_component,
		pass_component,
		pass_component,
		pass_component,
	};

	return (tab);
}
