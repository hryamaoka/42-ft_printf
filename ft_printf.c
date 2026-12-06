/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 22:48:56 by hyamaoka          #+#    #+#             */
/*   Updated: 2025/03/15 02:05:11 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	ft_putchar_fd(c, 1);
	return (1);
}

int	ft_putstr(char *str)
{
	if (!str)
		str = "(null)";
	write(1, str, ft_strlen(str));
	return (ft_strlen(str));
}

static int	ft_process_format(char specifier, va_list args)
{
	int	printed_chars;

	printed_chars = 0;
	if (specifier == 'c')
		printed_chars += ft_putchar(va_arg(args, int));
	else if (specifier == 's')
		printed_chars += ft_putstr(va_arg(args, char *));
	else if (specifier == 'p')
		printed_chars += ft_putptr(va_arg(args, void *));
	else if (specifier == 'd' || specifier == 'i')
		printed_chars += ft_putnbr(va_arg(args, int));
	else if (specifier == 'u')
		printed_chars += ft_putnbr_unsigned(va_arg(args, unsigned int));
	else if (specifier == 'x')
		printed_chars += ft_puthex(va_arg(args, unsigned int), 0);
	else if (specifier == 'X')
		printed_chars += ft_puthex(va_arg(args, unsigned int), 1);
	else if (specifier == '%')
		printed_chars += ft_putchar('%');
	return (printed_chars);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		printed_chars;

	printed_chars = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%' && *(format + 1))
		{
			format++;
			printed_chars += ft_process_format(*format, args);
		}
		else
			printed_chars += ft_putchar(*format);
		format++;
	}
	va_end(args);
	return (printed_chars);
}
