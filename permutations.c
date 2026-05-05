/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   permutations.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bguhty <bguhty@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/01 13:43:17 by bguhty            #+#    #+#             */
/*   Updated: 2026/05/03 23:48:46 by bguhty           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>


#include <stdio.h>
#include <string.h>

void swap(char *a, char *b)
{
    char temp = *a;
    *a = *b;
    *b = temp;
}

void reverse(char *str, int start, int end)
{
    while (start < end)
    {
        swap(&str[start], &str[end]);
        start++;
        end--;
    }
}

void sort_string(char *str, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (str[i] > str[j])
                swap(&str[i], &str[j]);
}

void lexicographic_permutations(char *str)
{
    int n = strlen(str);
    sort_string(str, n);

    while (1)
    {
        printf("%s\n", str);
        int i = n - 2;
        while (i >= 0 && str[i] >= str[i + 1])
            i--;
        if (i < 0)
            break;
        int j = n - 1;
        while (str[j] <= str[i])
            j--;
        swap(&str[i], &str[j]);
        reverse(str, i + 1, n - 1);
    }
}
// int ft_strlen(char *string)
// {
//     int i;
    
//     i = 0;
//     if (!string)
//         return (i);
//     while (string[i])
//         i++;
//     return (i);
// }

// int     ft_strchr(char *string, int c)
// {
//     int i;

//     i = 0;
//     while (string[i])
//     {
//         if (string[i] == c)
//             return (1);
//         i++;
//     }
//     return (0);
// }

// void    permutating(char *string, char *completion, int position)
// {
//     int i;
    
//     if (position == ft_strlen(string))
//     {
//         printf("%s\n", completion);
//         return ;
//     }
//     i = 0;
//     while (i < ft_strlen(string))
//     {
//         if (!ft_strchr(completion, string[i]))
//         {
//             completion[position] = string[i];
//             permutating(string, completion, position + 1);
//             completion[position] = 0;
//         }
//         i++;
//     } 
    
// }

// void    iterative_permutation(char *string)
// {
//     int n = ft_strlen(string);
//     int c[n]; // Számláló tömb
//     int i;
//     char temp;

//     for (i = 0; i < n; i++)
//         c[i] = 0;

//     printf("%s\n", string);

//     i = 0;
//     while (i < n)
//     {
//         if (c[i] < i)
//         {
//             if (i % 2 == 0)
//             {
//                 temp = string[0];
//                 string[0] = string[i];
//                 string[i] = temp;
//             }
//             else
//             {
//                 temp = string[c[i]];
//                 string[c[i]] = string[i];
//                 string[i] = temp;
//             }

//             printf("%s\n", string);

//             c[i]++;
//             i = 0;
//         }
//         else
//         {
//             c[i] = 0;
//             i++;
//         }
//     }
// }

// void    swap(char *s1, char *s2)
// {
//     char    temp;

//     temp = *s1;
//     *s1 = *s2;
//     *s2 = temp;
// }

// void    order(char *unordered, int len)
// {
//     char    *ordered_string;
//     int     i;
//     int     swapped;
    
//     swapped = 1;
//     while (swapped)
//     {
//         swapped = 0;
//         i = 0;
//         while (i < len - 1)
//         {
//             if (unordered[i] > unordered[i + 1])
//             {
//                 swap(&unordered[i], &unordered[i + 1]);
//                 swapped = 1;
//             }
//             i++;
//         }
//     }
//     unordered[len] = 0;
// }

int main()
{
    int args = 2;
    char *argv[2] = {"a", "abc"};
    int     i;
    char    *string;
    char    *completion;
    int     factor;
    int     length;
    
    // length = ft_strlen(argv[1]);
    string = malloc(sizeof(char) * (length + 1));
    completion = malloc(sizeof(char) * (length + 1));
    if (!string)
        return (1);
    i = 0;
    while (argv[1][i])
    {
        string[i] = argv[1][i];
        i++;
    }
    lexicographic_permutations(string);
}
