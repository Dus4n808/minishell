/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:32:28 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:27:55 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** > Cette fonction cherche la sous-chaîne needle dans haystack, mais seulement
** > dans la limite de len caractères.
** Si needle est vide, elle renvoie haystack directement.
** Elle parcourt haystack et compare chaque portion avec needle.
** Si needle est trouvé, elle renvoie un pointeur vers cette position,
** sinon elle renvoie NULL.
*/

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t		i;
	size_t		needlen;

	i = 0;
	needlen = ft_strlen(needle);
	if (!*needle)
		return ((char *)haystack);
	if (len == 0)
		return (NULL);
	while (haystack[i] && len > i)
	{
		if (i + needlen <= len
			&& ft_strncmp(haystack + i, needle, needlen) == 0)
			return ((char *) haystack + i);
		i++;
	}
	return (NULL);
}
