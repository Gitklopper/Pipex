/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hexa_conv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 18:50:42 by ombilica          #+#    #+#             */
/*   Updated: 2025/09/03 18:47:35 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	hexa_conv(unsigned int number)
{
	char		hexa[32];
	const char	hexa_base[] = "0123456789abcdef";
	size_t		index;
	char		tmp;
	size_t		i;

	index = 0;
	if (number == 0)
		return (ft_putchar_fd('0', 1));
	while (number != 0)
	{
		hexa[index++] = hexa_base[number % 16];
		number = number / 16;
	}
	i = 0;
	while (i < index / 2)
	{
		tmp = hexa[i];
		hexa[i] = hexa[index - i - 1];
		hexa[index - i++ - 1] = tmp;
	}
	hexa[index] = '\0';
	return (ft_putstr_fd(hexa, 1));
}

// #include <stdio.h>

// int	main(void)
// {
// 	int	number = 5016278;
// 	hexa_conv(number);
// 	// printf("\n%ld", hexa_conv(number));
// 	return (0);
// }