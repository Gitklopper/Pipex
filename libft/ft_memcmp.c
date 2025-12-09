/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 13:09:29 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/15 14:36:27 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*p;
	const unsigned char	*p1;
	size_t				i;

	i = 0;
	p = (const unsigned char *) s1;
	p1 = (const unsigned char *) s2;
	while (i < n)
	{
		if (p[i] != p1[i])
			return (p[i] - p1[i]);
		i++;
	}
	return (0);
}
