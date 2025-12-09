/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:48:26 by ombilica          #+#    #+#             */
/*   Updated: 2025/09/03 18:48:25 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	specifier_selection(const char *format, va_list list)
{
	if (*format == 'c')
		return (char_conv(va_arg(list, int)));
	else if (*format == 's')
		return (string_conv(va_arg(list, char *)));
	else if (*format == 'p')
		return (pointer_conv(va_arg(list, void *)));
	else if (*format == 'i' || *format == 'd')
		return (int_conv(va_arg(list, int)));
	else if (*format == 'u')
		return (unsigned_conv(va_arg(list, unsigned int)));
	else if (*format == 'x')
		return (hexa_conv(va_arg(list, unsigned int)));
	else if (*format == 'X')
		return (uppercase_hexa_conv(va_arg(list, unsigned int)));
	else if (*format == '%')
		return (ft_putchar_fd('%', 1));
	return (-1);
}

ssize_t	format_handler(va_list list, size_t i, const char *format)
{
	size_t	char_read;
	ssize_t	error_check;

	error_check = 0;
	char_read = 0;
	if (format[i] == '%')
	{
		error_check = specifier_selection(format + i + 1, list);
		i++;
		if (error_check < 0)
			return (-1);
		char_read = char_read + error_check;
	}
	else
	{
		error_check = ft_putchar_fd(format[i], 1);
		if (error_check < 0)
			return (-1);
		char_read = char_read + error_check;
		i++;
	}
	return (char_read);
}

int	ft_printf(const char *format, ...)
{
	va_list	list;
	size_t	i;
	size_t	char_read;
	ssize_t	error_check;

	i = 0;
	error_check = 0;
	char_read = 0;
	va_start(list, format);
	if (!format || !*format)
		return (0);
	while (format[i])
	{
		error_check = format_handler(list, i, format);
		if (error_check < 0)
			return (va_end(list), -1);
		char_read = char_read + error_check;
		if (format[i] == '%')
			i = i + 2;
		else
			i++;
	}
	return (va_end(list), char_read);
}

// #include <limits.h>

// int	main(void)
// {
// 	// char a[]= "Hello";
// 	// char *ptr = a;
// 	int x;
// 	x = printf("es funktioniert!!");
// 	printf("%d", x);
// 	// sleep(5);
// 	// x = ft_printf("\001\002\007\v\010\f\r\n");
// 	// printf("%d", x);
// 	// ft_printf(" %p %d  %i %x\n", a, 500, 50, 123);
// 	// printf(" %p  %d %i %x\n", a, 500, 50, 123);
// 	return (0);
// }