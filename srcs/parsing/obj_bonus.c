/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:04:06 by me                #+#    #+#             */
/*   Updated: 2026/11/29 02:10:12 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "str.h"
#include "rt_error.h"
#include "rt_math.h"
#include "rt_parsing.h"
#include "rt_struct.h"

static t_parser	attrib_co_pars(t_obj *o, t_scene *sc)
{
	t_parser	p;

	p.required = 5;
	p.err = bad_co_config;
	p.addr[0] = &o->coordinate;
	p.addr[1] = &o->vec;
	p.addr[2] = &o->diameter;
	p.addr[3] = &o->height;
	p.addr[4] = &o->color;
	p.addr[5] = &o->intensity;
	p.addr[6] = &o->exposant;
	p.addr[7] = &o->checker_size;
	sc->tex = (t_parse_ppm){&o->texture, sc->table};
	p.addr[8] = &sc->tex;
	sc->norm = (t_parse_ppm){&o->normals, sc->table};
	p.addr[9] = &sc->norm;
	p.getting_f = get_co_getter();
	p.passing_f = get_co_passer();
	return (p);
}

t_err	get_co(char *str, t_scene *sc)
{
	t_err		err;
	t_parser	p;
	t_obj		o;

	ft_bzero(&o, sizeof(t_obj));
	p = attrib_co_pars(&o, sc);
	o.id = cone;
	err = get_comp(str, &p);
	if (err != ok)
		return (err);
	if (get_norme(o.vec) < 1e-04)
		return (vector_null);
	o.vec = normalize(o.vec);
	return (add_obj(sc, o));
}


static t_parser	attrib_tr_pars(t_obj *o, t_scene *sc)
{
	t_parser	p;

	p.required = 5;
	p.err = bad_tr_config;
	p.addr[0] = &o->tr.pos[0];
	p.addr[1] = &o->tr.pos[1];
	p.addr[2] = &o->tr.pos[2];
	p.addr[3] = &o->color;
	p.addr[4] = &o->intensity;
	p.addr[5] = &o->exposant;
	p.addr[6] = &o->checker_size;
	sc->tex = (t_parse_ppm){&o->texture, sc->table};
	p.addr[7] = &sc->tex;
	sc->norm = (t_parse_ppm){&o->normals, sc->table};
	p.addr[8] = &sc->norm;
	p.getting_f = get_tr_getter();
	p.passing_f = get_tr_passer();
	return (p);
}


t_err	get_tr(char *str, t_scene *sc)
{
	t_err		err;
	t_parser	p;
	t_obj		o;

	ft_bzero(&o, sizeof(t_obj));
	p = attrib_tr_pars(&o, sc);
	o.id = triangle;
	err = get_comp(str, &p);
	if (err != ok)
		return (err);
	o.tr.e1 = sub(o.tr.pos[1], o.tr.pos[0]);
	o.tr.e2 = sub(o.tr.pos[2], o.tr.pos[0]);
	o.vec = cross(o.tr.e1, o.tr.e2);
	if (get_norme(o.vec) < 1e-04)
		return (vector_null);
	o.vec = normalize(o.vec);
	return (add_obj(sc, o));
}
