/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   int_conv.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 18:50:17 by ombilica          #+#    #+#             */
/*   Updated: 2025/09/03 18:47:38 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	int_conv(int number)
{
	char	*ptr;
	ssize_t	error_check;

	ptr = ft_itoa(number);
	if (!ptr)
		return (-1);
	error_check = ft_putstr_fd(ptr, 1);
	free (ptr);
	return (error_check);
}
