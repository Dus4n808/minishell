/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:32:28 by marguima          #+#    #+#             */
/*   Updated: 2025/09/23 21:20:26 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Concatène deux chaînes avec gestion de la taille du buffer dst.
** Ajoute 'src' à la suite de 'dst' en s'assurant que le résultat
** final tienne dans 'dstsize' caractères (dont 1 réservé pour le '\0').
** Return la longueur totale que la chaîne finale aurait eue si
** le buffer avait été assez grand (longueur de dst + longueur de src).
*/

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	srcsize;
	size_t	dstinitial;
	size_t	i;

	srcsize = ft_strlen(src);
	dstinitial = ft_strlen(dst);
	i = 0;
	if (dstsize <= dstinitial)
		return (dstsize + srcsize);
	while (src[i] && dstinitial + i < dstsize - 1)
	{
		dst[dstinitial + i] = src[i];
		i++;
	}
	dst[dstinitial + i] = '\0';
	return (dstinitial + srcsize);
}
