/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_tr_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:51:46 by me                #+#    #+#             */
/*   Updated: 2026/11/29 02:43:12 by me               ###   ########.fr       */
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
	double	u;
	double	v;
	t_vec3	tvec;
	t_vec3	pvec;
	t_vec3	qvec;

	pvec = cross(d, tr->tr.e2);
	det = scal(tr->tr.e1, pvec);
	if (fabs(det) < 1e-4)
		return (false);
	inv = 1 / det;
	tvec = sub(o, tr->tr.pos[0]);
	u = scal(tvec, pvec) * inv;
	qvec = cross(tvec, tr->tr.e1);
	v = scal(d, qvec) * inv;
	if (!(u >= 0 && u <= 1) || v < 0 || u + v > 1)
		return (false);
	hit->t = scal(tr->tr.e2, qvec) * inv;
	hit->obj = tr;
	hit->normal = tr->vec;
	hit->p = add(o, mult(d, hit->t));
	return (true);
}
