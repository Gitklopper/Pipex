/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_string_conv.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 18:48:29 by ombilica          #+#    #+#             */
/*   Updated: 2025/09/03 18:47:18 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	char_conv(char c)
{
	return (ft_putchar_fd(c, 1));
}

ssize_t	string_conv(char *str)
{
	if (str == NULL)
		return (ft_putstr_fd("(null)", 1));
	return (ft_putstr_fd(str, 1));
}
