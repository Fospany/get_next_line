/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bguhty <bguhty@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/01 13:43:30 by bguhty            #+#    #+#             */
/*   Updated: 2026/05/03 15:04:46 by bguhty           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

void    search_and_replace(char *string, char *set)
{
    int i;
    int j;
    int q;
    
    i = 0;
    while (string[i])
    {
        j = 0;
        q = 0;
        if (string[i] == set[j])
        {
            i++;
            j++;
        }
        i = i - j;
        while (q < strlen(set) && j == strlen(set))
        {
            write(1, "*", 1);
            q++;
        }
        if (q == 0)
            write(1, &string[i], 1);
        i++;
    }
}

int     ft_strlen(char *string)
{
    int i;

    i = 0;
    if (!string)
        return (i);
    while (string[i])
        i++;
    return (i);
}

void    string_append(char *final, char *buffer)
{
    int i;
    int j;

    i = 0;
    j = ft_strlen(final);
    while (buffer[i])
        final[j++] = buffer[i++];
    final[j] = 0;
}

int main(int args, char **argv)
{
    // int args = 2;
    // char *argv[2] = {"okcso", "a"};
    char    *buffer;
    char    *final;
    int     bytes;
    int     i;

    if (args != 2)
        return (1);
    final = calloc(sizeof(char), 19999);
    while (1)
    {
        i = 0;
        buffer = calloc(sizeof(char), 11);
        bytes = read(1, buffer, 10);
        if (bytes < 0)
            break;
        string_append(final, buffer);
        while (buffer[i])
        {
            if (buffer[i] == '\n')
            {
                i = -1;
                break;
            }
            i++;
        }
        if (i < 0)
            break;
        free(buffer);
        buffer = NULL;
    }
    free(buffer);
    search_and_replace(final, argv[1]);
    free(final);
    return (0);
}

