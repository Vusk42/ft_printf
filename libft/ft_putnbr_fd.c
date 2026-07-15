/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marudlof <marudlof@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:24:46 by marudlof          #+#    #+#             */
/*   Updated: 2025/10/21 13:00:38 by marudlof         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putnbr_fd(int n, int fd)
{
	const char	*base = "0123456789";
	int			size;

	size = 0;
	if (n == INT_MIN)
		return (write(fd, "-2147483648", 11));
	if (n < 0)
	{
		size += write(fd, "-", 1);
		size += ft_putnbr_fd(-n, fd);
	}
	else if (n >= 10)
	{
		size += ft_putnbr_fd((n / 10), fd);
		size += ft_putnbr_fd((n % 10), fd);
	}
	else
		size += write(fd, &base[n], 1);
	return (size);
}
