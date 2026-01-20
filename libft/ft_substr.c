/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 15:18:07 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:29:30 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** >Crée une nouvelle chaîne à partir d’une portion d’une chaîne existante.
** >La sous-chaîne commence à l’index 'start' et contient au maximum len char.
** - Si la chaîne source n’existe pas, on renvoie NULL.
** - On calcule la taille de la chaîne source.
** - Si 'start' est plus grand que la taille, on renvoie une chaîne vide.
** - Si 'len' dépasse la fin de la chaîne on réduit pr pas sortir des limites.
** - On alloue la mémoire pour 'len' caractères + le '\0'.
** - On copie la portion de la chaîne source avec ft_strlcpy.
** - On renvoie la nouvelle sous-chaîne.
** Retourne une nouvelle chaîne allouée avec malloc, NULL si malloc échoue.
*/

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*dst;
	size_t	slen;

	if (!s)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
	{
		dst = malloc(1);
		if (!dst)
			return (NULL);
		dst[0] = '\0';
		return (dst);
	}
	if (len > slen - start)
		len = slen - start;
	dst = malloc((len + 1) * sizeof(char));
	if (!dst)
		return (NULL);
	ft_strlcpy(dst, s + start, len + 1);
	return (dst);
}
