/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 14:48:48 by dfridlun          #+#    #+#             */
/*   Updated: 2025/05/19 15:22:10 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/get_next_line_bonus.h"

size_t	gnl_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

// char	*ft_strchr(const char *s, int c)
// {
// 	char	*str;

// 	if (!s)
// 		return (NULL);
// 	str = (char *)s;
// 	while (*str)
// 	{
// 		if (*str == (char)c)
// 			return (str);
// 		str++;
// 	}
// 	if (*str == (char)c)
// 		return (str);
// 	return (NULL);
// }

// static void	ft_bzero(void *s, size_t len)
// {
// 	size_t			i;
// 	unsigned char	*c;

// 	if (!s)
// 		return ;
// 	i = 0;
// 	c = (unsigned char *)s;
// 	while (i < len)
// 	{
// 		c[i] = 0;
// 		i++;
// 	}
// }

void	*gnl_calloc(size_t nmemb, size_t size)
{
	void	*p;

	if (nmemb == 0 || size == 0)
		return (malloc(1));
	p = malloc (nmemb * size);
	if (!p)
		return (NULL);
	ft_bzero(p, nmemb * size);
	return (p);
}

// void	*ft_memcpy(void *dest, const void *src, size_t len)
// {
// 	size_t			i;
// 	unsigned char	*src_char;
// 	unsigned char	*dest_char;

// 	i = 0;
// 	if (!dest && !src)
// 		return (dest);
// 	src_char = (unsigned char *) src;
// 	dest_char = (unsigned char *) dest;
// 	while (i < len)
// 	{
// 		dest_char[i] = src_char[i];
// 		i++;
// 	}
// 	return (dest);
// }
