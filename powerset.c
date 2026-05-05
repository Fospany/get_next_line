/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   powerset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bguhty <bguhty@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 22:22:17 by bguhty            #+#    #+#             */
/*   Updated: 2026/05/03 23:04:49 by bguhty           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

int *array_creation(int args, char **argv)
{
    int i;
    int *array;
    
    i = 0;
    array = malloc(sizeof(int) * (args - 2));
    while (i < args - 2)
    {
        array[i] = atoi(argv[i + 2]);
        i++;
    }
    return (array);
}

void    printf_sub_array(int *array, int array_size)
{
    int i;
    
    i = 0;
    while (i < array_size)
        printf("%i ", array[i++]);
    printf("\n");
}

int    calculation(int *array, int array_size, int *sub_array, int sub_array_size, int index, int sum, int target)
{
    if (index == array_size)
    {
        if (sum == target)
            printf_sub_array(sub_array, sub_array_size);
        return (1);
    }
    
    calculation(array, array_size, sub_array, sub_array_size, index + 1, sum, target);
    sub_array[sub_array_size] = array[index];
    calculation(array, array_size, sub_array, sub_array_size + 1, index + 1, sum + array[index], target);
    return (0);
}

int main(void)
{
    int args = 5;
    char *argv[5] = {"okcso", "5", "6", "2", "3"};
    int *array;
    int *sub_array;
    int res_num;
    int i;
    
    i = 0;
    res_num = atoi(argv[1]);
    array = array_creation(args, argv);
    sub_array = malloc(sizeof(int) * (args - 2));
    calculation(array, args - 2, sub_array, 0, 0, 0, res_num);
    return (0);
}