/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putendl_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marudlof <marudlof@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:24:10 by marudlof          #+#    #+#             */
/*   Updated: 2025/10/20 23:53:48 by marudlof         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putendl_fd(char *s, int fd)
{
	int	i;
	int	size;

	size = 0;
	if (!s)
		return (size);
	i = 0;
	while (s[i])
		i++;
	size += write(fd, s, i);
	size += write(fd, "\n", 1);
	return (size);
}
