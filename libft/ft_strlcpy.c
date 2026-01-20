/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:32:28 by marguima          #+#    #+#             */
/*   Updated: 2025/09/21 17:57:14 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Copie la chaîne 'src' dans 'dst' avec une taille limitée.
** - Copie au maximum dstsize - 1 caractères et ajoute toujours un '\0'
**   si dstsize > 0.
** - Si dstsize == 0, ne copie rien.
** - Renvoie toujours la longueur totale de 'src', même si la copie est tronquée.
*/

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	srcsize;

	srcsize = ft_strlen(src);
	if (dstsize == 0)
		return (srcsize);
	while (*src && dstsize > 1)
	{
		*dst++ = *src++;
		dstsize--;
	}
	*dst = '\0';
	return (srcsize);
}
