/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bguhty <bguhty@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 15:08:09 by bguhty            #+#    #+#             */
/*   Updated: 2026/05/03 18:10:40 by bguhty           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>

#define BUFFER_SIZE 42

int     ft_strlen(char *s)
{
    int i;
    
    i = 0;
    if (!s)
        return (i);
    while (s[i])
        i++;
    return (i);
}

char    *ft_strchr(char *s)
{
    int i;
    int j;
    char    *new_string;
    
    if (!s)
        return (NULL);
    if (s[ft_strlen(s) - 1] == '\n')
        return (free(s), NULL);
    i = 0;
    j = 0;
    while (s[i] != '\n')
        i++;
    new_string = calloc(sizeof(char), (ft_strlen(s) - i));
    while (s[++i])
        new_string[j++] = s[i];
    free(s);
    new_string[j] = 0;
    return (new_string);
}

int     first_check(char    **my_static, int bytes)
{
    int     i;
    int     flag;
    
    i = 0;
    flag = 0;
    if (!*my_static)
        return (0);
    while ((*my_static)[i])
    {
        if ((*my_static)[i] == '\n')
            flag = 1;
        i++;
    }
    if (flag || bytes == 0)
    {
        i = 0;
        while ((*my_static)[i])
        {
            write(1, &(*my_static)[i], 1);
            if ((*my_static)[i] == '\n')
                return (*my_static = ft_strchr(*my_static), 1);
            i++;
        }
        if (bytes == 0)
        {
            if ((*my_static)[i - 1] != '\n')
                write(1, "\n", 1);
            free(*my_static);
            *my_static = NULL;
            return (1);
        }
    }
    return (0);
}

char    *string_append(char *my_static, char *buffer)
{
    char    *new_string;
    int     i;
    int     j;
    
    i = 0;
    j = 0;
    new_string = calloc(sizeof(char), (ft_strlen(my_static) + ft_strlen(buffer) + 1));
    if (!new_string)
        return (NULL);
    if (my_static)
    {
        while (my_static[i])
        {
            new_string[i] = my_static[i];
            i++;
        }
        free(my_static);
        my_static = NULL;
    }
    while (buffer[j])
        new_string[i++] = buffer[j++];
    new_string[i] = 0;
    return (new_string);
    
}

int     second_check(char **my_static, int fd)
{
    char    *buffer;
    int     bytes;
    int     i;
    
    i = 0;
    while (1)
    {
        buffer = calloc(sizeof(char), (43));
        while (bytes = read(fd, buffer, 42) > 0)
        {
            *my_static = string_append(*my_static, buffer);
            if (first_check(my_static, 1))
                return (free(buffer), 1);
        }
        free(buffer);
        if (ft_strlen(*my_static) != 0 && bytes == 0)
        {
            first_check(my_static, 0);
            return (1);
        }
        return (0);
    }
    return (0);
}

void    get_next_line(int fd)
{
    int         i;
    static char *my_static = NULL;    
    
    i = 0;
    if (first_check(&my_static, 2))
        return ;
    if (second_check(&my_static, fd) == 2)
        return ;
    return ;
}

int main(void)
{
    int fd;

    fd = open("file.txt", O_RDONLY);
    get_next_line(fd);
    get_next_line(fd);
    get_next_line(fd);
    get_next_line(fd);
    return (0);
}