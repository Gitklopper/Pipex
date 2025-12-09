/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unsigned_conv.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 18:50:28 by ombilica          #+#    #+#             */
/*   Updated: 2025/09/03 18:47:46 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	unsigned_conv(unsigned int number)
{
	ssize_t	count;
	ssize_t	check;

	count = 0;
	check = 0;
	if (number == 0)
		return (ft_putchar_fd('0', 1));
	if (number > 9)
	{
		check = unsigned_conv(number / 10);
		if (check < 0)
			return (-1);
		count = count + check;
	}
	check = ft_putchar_fd((number % 10) + '0', 1);
	if (check < 0)
		return (-1);
	return (count + 1);
}
