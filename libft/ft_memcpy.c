/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 18:04:51 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/15 14:36:31 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*p;
	const unsigned char	*p1;

	if (!dst && !src)
		return (dst);
	i = 0;
	p = (unsigned char *) dst;
	p1 = (const unsigned char *) src;
	while (i < n)
	{
		p[i] = p1[i];
		i++;
	}
	return (dst);
}
