/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pointer_conv.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 18:48:39 by ombilica          #+#    #+#             */
/*   Updated: 2025/09/03 18:47:42 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	pointer_hexa_conv(unsigned long number)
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

ssize_t	pointer_conv(uintptr_t *ptr)
{
	ssize_t	count;

	if (ptr == NULL)
		return (ft_putstr_fd(PTRNULL, 1));
	count = 0;
	count = ft_putstr_fd("0x", 1);
	if (count < 0)
		return (-1);
	count = count + pointer_hexa_conv((uintptr_t) ptr);
	if (count < 0)
		return (-1);
	return (count);
}
