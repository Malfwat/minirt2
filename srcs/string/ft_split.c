/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: me <me@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/08 20:33:18 by amouflet          #+#    #+#             */
/*   Updated: 2026/11/30 00:00:27 by me               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

#include "str.h"

static int	ft_count_word(char const *s, char const *charset)
{
	unsigned int	i;
	unsigned int	x;

	x = 0;
	i = -1;
	while (s && s[++i])
		if ((!ft_strchr(charset, s[i]) && ft_strchr(charset, s[i + 1]))
		|| (!ft_strchr(charset, s[i]) && s[i + 1] == 0))
			x++;
	return (x);
}

static void	*ft_free(char **tab, unsigned int x)
{
	unsigned int	i;

	i = 0;
	while (x > i)
		free(tab[i++]);
	free(tab);
	return (NULL);
}

static int	ft_fill_tab(char **t, char const *s, unsigned int *i, char const *c)
{
	int	j;
	int	len;

	while (s && ft_strchr(c, s[(*i)]) && s[(*i)] != 0)
		(*i)++;
	j = 0;
	len = 0;
	while (s && s[(*i + len)] && !ft_strchr(c, s[(*i) + len]))
		len++;
	*t = malloc(sizeof(char) * (len + 1));
	if (*t == NULL)
		return (1);
	while (s && s[(*i)] && !ft_strchr(c, s[(*i)]))
		(*t)[j++] = s[(*i)++];
	(*t)[j] = 0;
	while (s && ft_strchr(c, s[(*i)]) && s[(*i)] != 0)
		(*i)++;
	return (0);
}

char	**ft_split_charset(char const *s, char const *charset)
{
	unsigned int	count;
	unsigned int	i;
	int				len;
	unsigned int	x;
	char			**tab;

	count = ft_count_word(s, charset);
	tab = malloc(sizeof(char *) * (count + 1));
	if (tab == NULL)
		return (NULL);
	tab[count] = NULL;
	i = 0;
	x = 0;
	while (s && s[i] && x != count)
	{
		len = 0;
		while (!ft_strchr(charset, s[i + len]) && s[i + len] != 0)
			len++;
		if (ft_fill_tab(&(tab[x]), s, &i, charset) == 1)
			return (ft_free(tab, x));
		x++;
	}
	return (tab);
}
