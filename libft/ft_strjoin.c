/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 07:56:09 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:25:12 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* > Concatene deux chaines dans une nouvelle.
** prend deux chaînes en entrée et calcule la taille necessaire.
** Elle alloue une nouvelle chaîne de la bonne taille avec calloc.
** Ensuite, elle copie d’abord s1, puis s2, dans la nouvelle chaîne.
** Elle renvoie la chaîne concaténée, ou NULL si une erreur survient.
*/

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*dst;
	size_t	dstlen;

	if (!s1 || !s2)
		return (NULL);
	dstlen = ft_strlen(s1) + ft_strlen(s2);
	dst = ft_calloc(dstlen + 1, sizeof(char));
	if (!dst)
		return (NULL);
	ft_strlcat(dst, s1, dstlen + 1);
	ft_strlcat(dst, s2, dstlen + 1);
	return (dst);
}
