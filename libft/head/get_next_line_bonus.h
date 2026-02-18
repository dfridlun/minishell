/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 18:56:37 by dfridlun          #+#    #+#             */
/*   Updated: 2025/05/19 15:21:12 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H
# ifdef BUFFER_SIZE
#  if BUFFER_SIZE > 2147483646 || BUFFER_SIZE < 0
#   define MAX_OR_MIN_ERROR "BUFFER_SIZE is outside of 0 or 2147483646. "
#   define FALLBACK_MSG "Setting BUFFER_SIZE to fallback value, 42"
#   pragma message MAX_OR_MIN_ERROR FALLBACK_MSG
#   undef BUFFER_SIZE
#   define BUFFER_SIZE 42
#  endif
# else
#  define BUFFER_SIZE 42
# endif
# define MAX_FD 1025
# include <stdlib.h>
# include <unistd.h>
# include "libft.h"

char	*get_next_line(int fd);
// char	*ft_strchr(const char *s, int c);

void	*gnl_calloc(size_t nmemb, size_t size);
// void	*ft_memcpy(void *dest, const void *src, size_t len);

size_t	gnl_strlen(const char *s);

#endif