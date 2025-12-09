/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 18:24:42 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/15 14:36:35 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char		*p;
	const unsigned char	*p1;
	size_t				i;

	i = 0;
	p = (unsigned char *) dst;
	p1 = (const unsigned char *) src;
	if (p1 == p || len == 0)
		return (dst);
	if (p > p1)
	{
		while (len--)
			p[len] = p1[len];
	}
	else
	{
		while (i < len)
		{
			p[i] = p1[i];
			i++;
		}
	}
	return (dst);
}
