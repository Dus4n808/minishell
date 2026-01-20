/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 09:37:57 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:28:25 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** > Cette fonction supprime les caractères de set au début et à la fin de s1.
** - Elle avance le pointeur tant que le début contient des caractères de set.
** - Puis elle recule depuis la fin pour retirer aussi ceux de set.
** - Elle calcule la longueur utile restante et extrait cette partie
** - avec ft_substr. Elle renvoie la nouvelle chaîne nettoyée.
*/

#include "libft.h"

char	*ft_strtrim(const char *s1, const char *set)
{
	char	*dst;
	size_t	start;
	size_t	end;
	size_t	newlen;

	if (!s1)
		return (ft_calloc(1, 1));
	start = 0;
	end = ft_strlen(s1);
	while (s1[start] && ft_strchr(set, s1[start]))
		start++;
	while (end > start && ft_strchr(set, s1[end - 1]))
		end--;
	newlen = end - start;
	dst = ft_substr(s1, start, newlen);
	return (dst);
}
