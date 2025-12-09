/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 18:16:13 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/17 18:58:05 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static unsigned int	ft_chksize(long nbr)
{
	unsigned int	i;

	i = 0;
	if (nbr == 0)
		return (1);
	if (nbr < 0)
	{
		i++;
		nbr = nbr * -1;
	}
	while (nbr > 0)
	{
		nbr = nbr / 10;
		i++;
	}
	return (i);
}

static char	ft_fillstr(char *p, long nbr, unsigned int i, unsigned int size)
{
	if (nbr < 0)
	{
		p[0] = '-';
		nbr = nbr * -1;
	}
	if (nbr == 0)
	{
		p[i] = '0';
		p[size] = '\0';
		return (*p);
	}
	while (nbr > 0)
	{
		p[i] = nbr % 10 + '0';
		nbr = nbr / 10;
		i--;
	}
	p[size] = '\0';
	return (*p);
}

char	*ft_itoa(int n)
{
	unsigned int	size;
	unsigned int	i;
	long			nbr;
	char			*p;

	nbr = n;
	size = ft_chksize(nbr);
	i = size - 1;
	p = (char *)ft_calloc(size + 1, sizeof(char));
	if (!p)
		return (NULL);
	ft_fillstr(p, nbr, i, size);
	return (p);
}

/* 
#include <stdio.h>
#include <limits.h>

int main(void)
{
	int	i = -2147483648;
	char *p =  ft_itoa(i);
	printf("%s", p);
	free (p);
	return (0);
}
 */