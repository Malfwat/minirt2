/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_tr_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:51:46 by me                #+#    #+#             */
/*   Updated: 2026/11/29 04:07:53 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt_math.h"
#include "rt_render.h"
#include "rt_struct.h"

#include <math.h>

#include <stdio.h>

static t_vec3	vec_product(t_vec3 a, t_vec3 b)
{
	t_vec3	res;

	res.x = a.y * b.z - a.z * b.y;
	res.y = a.z * b.x - a.x * b.z;
	res.z = a.x * b.y - a.y * b.x;
	return (res);
}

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
	pvec = vec_product(d, tr->tr.e2);
	det = scal(tr->tr.e1, pvec);
	if (fabs(det) < 1e-4)
		return (false);
	inv = 1.0 / det;
	tvec = sub(o, tr->tr.pos[0]);
	tmp.u = scal(tvec, pvec) * inv;
	if (!(tmp.u >= 1e-4 && tmp.u <= 1))
		return (false);
	qvec = vec_product(tvec, tr->tr.e1);
	tmp.v = scal(d, qvec) * inv;
	if (tmp.v < 0 || 1 - 1e-4 < tmp.u + tmp.v)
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
