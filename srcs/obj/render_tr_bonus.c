/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_tr_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:51:46 by me                #+#    #+#             */
/*   Updated: 2026/11/29 03:02:29 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_math.h"
#include "rt_render.h"
#include "rt_struct.h"

#include <math.h>

bool	tr_hit(t_obj *tr, t_vec3 d, t_vec3 o, t_hit *hit)
{
	double	det;
	double	inv;
	t_vec3	tvec;
	t_vec3	pvec;
	t_vec3	qvec;
	t_hit	tmp;

	//if (scal(tr->vec, d) > 0)
	//	return (false);
	pvec = cross(d, tr->tr.e2);
	det = scal(tr->tr.e1, pvec);
	if (fabs(det) < 1e-4)
		return (false);
	inv = 1 / det;
	tvec = sub(o, tr->tr.pos[0]);
	tmp.u = scal(tvec, pvec) * inv;
	if (!(tmp.u >= 1e-4 && tmp.u <= 1))
		return (false);
	qvec = cross(tvec, tr->tr.e1);
	tmp.v = scal(d, qvec) * inv;
	if (tmp.v < 0 || tmp.u + tmp.v > 1)
		return (false);
	tmp.t = scal(tr->tr.e2, qvec) * inv;
	if (tmp.t < 1e-4)
		return (false);
	*hit = tmp;
	hit->obj = tr;
	hit->normal = tr->vec;
	hit->p = add(o, mult(d, hit->t));
	return (true);
}
