/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 22:43:12 by marguima          #+#    #+#             */
/*   Updated: 2025/12/30 21:35:27 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Divise la chaîne 's' en sous-chaînes séparées par le caractère 'c'.
 *
 * - Utilise ft_nbword pour compter le nombre de mots et ft_wordlen pour la
 *   longueur de chaque mot.
 * - Alloue un tableau de pointeurs (ft_calloc) de taille nb_words + 1.
 * - Pour chaque mot trouvé, crée une sous-chaîne avec ft_substr et la stocke
 *   dans le tableau.
 * - En cas d'échec d'allocation, libère les éléments déjà alloués via
 *   ft_freetab et retourne NULL.
 *
 * Retourne un tableau de chaînes (terminé par NULL) alloué dynamiquement que
 * ou NULL en cas d'erreur ou si s == NULL.
 */

#include "libft.h"

size_t	ft_nbword(char const *s, char c)
{
	size_t	i;
	int		word;

	i = 0;
	word = 0;
	while (s[i])
	{
		if ((i == 0 && s[i] != c) || (s[i] != c && s[i - 1] == c))
			word++;
		i++;
	}
	return (word);
}

size_t	ft_wordlen(char const *s, char c)
{
	size_t	i;

	i = 0;
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

char	**ft_freetab(char **split)
{
	size_t	i;

	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**dst;
	size_t	i;
	size_t	j;

	if (!s)
		return (NULL);
	i = 0;
	j = 0;
	dst = ft_calloc(ft_nbword(s, c) + 1, sizeof(char *));
	if (!dst)
		return (NULL);
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i] && s[i] != c)
		{
			dst[j] = ft_substr(s, i, ft_wordlen(s + i, c));
			if (!dst[j])
				return (ft_freetab(dst));
			j++;
			i = i + ft_wordlen(s + i, c);
		}
	}
	return (dst);
}
