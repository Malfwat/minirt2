/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_tr_parsing.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:30:00 by me                #+#    #+#             */
/*   Updated: 2026/11/29 01:30:00 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Parsing de la ligne triangle.
**
**   "x1,y1,z1  x2,y2,z2  x3,y3,z3  r,g,b"                  4 champs
**   plus [intensite] [exposant]                             6 champs
**   plus [taille_damier]                                    7 champs
**   plus [texture] [normales]                               9 champs
**
** `required` vaut 4 dans attrib_tr_pars : trois points et une couleur
** suffisent. Les optionnels vont par paliers, donc 5 champs est REFUSE — il
** tombe entre le minimum et le premier palier.
**
** Les champs optionnels se donnent par paliers, jamais un par un : get_comp
** n'accepte que `required`, puis `+ SPECULAR` (intensite ET exposant, donc
** deux champs ensemble), puis `+ CHECKER`, puis `+ BUMP`, puis `+ NORM`.
** Une ligne de six champs est donc refusee, alors que cinq et sept passent.
**
** Deux contrats distincts sont testes ici :
**   1. get_tr lue directement, sur une chaine en memoire ;
**   2. le dispatch de scene, get_elem("tr") puis get_parsefunc(triangle).
** Le second est celui qui manque le plus souvent : un parseur peut etre
** parfait et n'etre jamais appele parce que le mot-cle n'est pas reconnu.
**
** Point non tranche, volontairement non teste : trois points confondus
** donnent une normale nulle, donc des NaN au rendu. Aucune garde n'existe
** aujourd'hui ; le test ne fige donc pas ce cas.
*/

#include "rt_struct.h"
#include "rt_error.h"
#include "rt_parsing.h"
#include "rt_element.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void	free_hash_table(t_hash *table[]);
t_err	get_tr(char *str, t_scene *sc);

typedef struct s_tr_case
{
	const char	*input;
	t_err		expected_err;
	t_vec3		p0;
	t_vec3		p1;
	t_vec3		p2;
}	t_tr_case;

static int	same_vec(t_vec3 a, t_vec3 b)
{
	return (fabs(a.x - b.x) < 1e-9
		&& fabs(a.y - b.y) < 1e-9
		&& fabs(a.z - b.z) < 1e-9);
}

static int	run_case(t_tr_case c, int index)
{
	char	buf[192];
	t_scene	sc;
	t_err	err;
	int		nodes;
	int		bad;
	t_obj	*o;

	memset(&sc, 0, sizeof(sc));
	strcpy(buf, c.input);
	err = get_tr(buf, &sc);
	nodes = 0;
	o = sc.obj_lst;
	while (o)
	{
		nodes++;
		o = o->next;
	}
	bad = (err != c.expected_err);
	if (!bad && err == ok)
		bad = (nodes != 1
				|| sc.obj_lst->id != triangle
				|| !same_vec(sc.obj_lst->tr.pos[0], c.p0)
				|| !same_vec(sc.obj_lst->tr.pos[1], c.p1)
				|| !same_vec(sc.obj_lst->tr.pos[2], c.p2));
	printf("%-3d %-5s \"%-46s\" attendu=%-3d obtenu=%-3d",
		index, bad ? "FAIL" : "ok", c.input, (int)c.expected_err, (int)err);
	if (err == ok && sc.obj_lst)
		printf("  p0=(%g,%g,%g) p1=(%g,%g,%g) p2=(%g,%g,%g)",
			sc.obj_lst->tr.pos[0].x, sc.obj_lst->tr.pos[0].y, sc.obj_lst->tr.pos[0].z,
			sc.obj_lst->tr.pos[1].x, sc.obj_lst->tr.pos[1].y, sc.obj_lst->tr.pos[1].z,
			sc.obj_lst->tr.pos[2].x, sc.obj_lst->tr.pos[2].y, sc.obj_lst->tr.pos[2].z);
	printf("\n");
	free_obj(sc.obj_lst);
	if (sc.table)
		free_hash_table(sc.table);
	return (bad);
}

static int	run_dispatch(void)
{
	int	fail;

	fail = 0;
	printf("\n%-3s %-46s attendu=%-3d obtenu=%-3d\n", "D1",
		"get_elem(\"tr\")", (int)triangle, (int)get_elem("tr"));
	if (get_elem("tr") != triangle)
		fail++;
	printf("%-3s %-46s attendu=%-3s obtenu=%-3s\n", "D2",
		"get_parsefunc(triangle) == get_tr", "oui",
		get_parsefunc(triangle) == get_tr ? "oui" : "non");
	if (get_parsefunc(triangle) != get_tr)
		fail++;
	return (fail);
}

int	main(void)
{
	static const t_tr_case	cases[] = {
	{"0,0,0 1,0,0 0,1,0 255,0,0 0.5", bad_tr_config,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"0,0,0 1,0,0 0,1,0 255,0,0 0.5\n", bad_tr_config,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"-1.5,2.25,-3 4,0,0 0,0,7.5 12,34,56 1", bad_tr_config,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"0,0,0 1,0,0 0,1,0 255,0,0 0.5 60", ok,
		{0, 0, 0}, {1, 0, 0}, {0, 1, 0}},
	{"0,0,0 1,0,0 0,1,0 255,0,0 0.5 60 2", ok,
		{0, 0, 0}, {1, 0, 0}, {0, 1, 0}},
	{"0,0,0 1,0,0 0,1,0 255,0,0 0.5 60 0 assets/textures/paving_color.ppm assets/textures/paving_normal.ppm", ok,
		{0, 0, 0}, {1, 0, 0}, {0, 1, 0}},
	{"0,0,0 1,0,0 0,1,0", bad_tr_config,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"0,0,0 1,0,0 0,1,0 255,0,0", ok,
		{0, 0, 0}, {1, 0, 0}, {0, 1, 0}},
	{"0,0,x 1,0,0 0,1,0 255,0,0 0.5", invalid_double_value,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"0,0,0 1,0 0,1,0 255,0,0 0.5", bad_vec_format,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"0,0,0 1,0,0 0,1,0 300,0,0 0.5", invalid_color_value,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{"0,0,0 1,0,0 0,1,0 255,0,0 0.5 60 0 assets/textures/absent.ppm", bad_ppm_config,
		{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
	{NULL, ok, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}
	};
	int						failures;
	int						i;

	failures = 0;
	i = 0;
	while (cases[i].input)
	{
		failures += run_case(cases[i], i);
		i++;
	}
	failures += run_dispatch();
	printf("\n%d cas en echec sur %d\n", failures, i + 2);
	return (failures != 0);
}
