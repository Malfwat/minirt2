/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_split.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 00:10:00 by me                #+#    #+#             */
/*   Updated: 2026/11/30 00:10:00 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "str.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	**ft_split_charset(char const *s, char const *charset);

/*
** Le resultat attendu est ecrit avec des '|' entre les mots : "a|b" pour
** deux mots, "" pour un tableau vide.
*/

typedef struct s_split_case
{
	const char	*input;
	const char	*charset;
	const char	*expected;
}	t_split_case;

static void	join(char **tab, char *buf, size_t size)
{
	size_t	len;
	int		i;

	buf[0] = 0;
	i = 0;
	while (tab && tab[i])
	{
		len = strlen(buf);
		if (len + 1 < size)
		{
			if (i)
				strncat(buf, "|", size - len - 1);
			strncat(buf, tab[i], size - strlen(buf) - 1);
		}
		i++;
	}
}

static void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab && tab[i])
		free(tab[i++]);
	free(tab);
}

static int	run_case(t_split_case c, int index)
{
	char	**tab;
	char	buf[256];
	int		bad;

	tab = ft_split_charset(c.input, c.charset);
	join(tab, buf, sizeof(buf));
	bad = (strcmp(buf, c.expected) != 0);
	printf("%-3d %-5s \"%-14s\" sep=%-4s attendu=\"%s\" obtenu=\"%s\"\n",
		index, bad ? "FAIL" : "ok", c.input ? c.input : "NULL",
		c.charset, c.expected, buf);
	free_tab(tab);
	return (bad);
}

int	main(void)
{
	static const t_split_case	cases[] = {
	{"abc", " ", "abc"},
	{"a b c", " ", "a|b|c"},
	{"0,1,2", ",", "0|1|2"},
	{"0,0,0", ",", "0|0|0"},
	{"255,255,255", ",", "255|255|255"},
	{"  a  bb  ", " ", "a|bb"},
	{"a ,b;c", " ,;", "a|b|c"},
	{"x", ",", "x"},
	{"salut", ",", "salut"},
	{"a,", ",", "a"},
	{",a", ",", "a"},
	{"", ",", ""},
	{",,,", ",", ""},
	{NULL, ",", ""},
	{NULL, NULL, NULL}
	};
	int					failures;
	int					i;

	failures = 0;
	i = 0;
	while (cases[i].expected)
	{
		failures += run_case(cases[i], i);
		i++;
	}
	printf("\n%d cas en echec sur %d\n", failures, i);
	return (failures != 0);
}
