/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:32:28 by marguima          #+#    #+#             */
/*   Updated: 2025/09/21 14:56:03 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Parcourt la chaîne 's' pour chercher la première occurrence du caractère 'c'.
** - Si 'c' est trouvé, renvoie un pointeur vers sa position dans 's'.
** - Si 'c' est '\0', renvoie un pointeur vers la fin de la chaîne.
** - Si 'c' n'est pas trouvé, renvoie NULL.
*/

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char) c)
			return ((char *) s);
		s++;
	}
	if ((char) c == '\0')
		return ((char *) s);
	return (NULL);
}
