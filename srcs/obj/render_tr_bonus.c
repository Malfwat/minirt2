/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_tr_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:51:46 by me                #+#    #+#             */
/*   Updated: 2026/11/29 02:25:06 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_math.h"
#include "rt_render.h"
#include "rt_struct.h"

bool	tr_hit(t_obj *tr, t_vec3 d, t_vec3 o, t_hit *hit)
{
	double	det;
	t_vec3	tmp;
	t_vec3	pvec;

	pvec = cross(d, tr->tr.e2);
	det = scal(tr->tr.e1, pvec);
	tmp = sub(o, tr->tr.pos[0]);


	(void)tr;(void)d;(void)o;(void)hit;return (false);
}
