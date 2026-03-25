#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>

int is_valid_parse(const char *format)
{
    while (*format)
    {
       if (*format == '%')
       {
         format++;
         if ((!*format) || (!strchr("cspdiuxX%", *format)))
            return (0);
       }
       format++;
    }
    return (1);
}

void	ft_putchar(char c) {
	write(1, &c, 1);
}

void ft_putnbr(int nb) 
{
    if (nb == -2147483648)
    {
        ft_putchar('-');
        ft_putchar('2');
        ft_putnbr(147483648);
        return;
    }
    if (nb < 0)
    {
        ft_putchar('-');
        nb *= -1;
    }
    if (nb < 10) 
    {
        ft_putchar(nb + '0'); 
    } 
    else 
    {
        ft_putnbr(nb / 10); 
        ft_putchar((nb % 10) + '0'); 
    }
}

int ft_countnbr(int nb) 
{
    int counter = 0;
    if (nb == -2147483648)
    {
        counter += 11;
        return (counter);
    }
    if (nb < 0)
    {
        counter++;
        nb *= -1;
    }
    if (nb < 10) 
    {
        counter++;
    } 
    else 
    {
        counter = ft_countnbr(nb / 10) + 1;
    }
    return (counter);
}
void ft_put_unsigned(unsigned int n)
{
    if (n >= 10)
        ft_put_unsigned(n / 10);
    ft_putchar((n % 10) + '0');
}
int ft_count_unsigned(unsigned int n)
{
    int count = 0;
    if (n >= 10)
        count = ft_count_unsigned(n / 10) + 1;
    else 
        count++;
    return (count);
    
}
void putstr(char *str)
{
    if (!*str)
    {
        write(1, "(null)", 6);
        return;
    }
    while (*str)
    {
        write(1, &*str, 1);
        str++;
    }
}

int count(int n)
{
    int i = 0;
    while (n >= 16)
    {
        n = n / 16;
        i++;
    }
    return (i);
}

void upper_hex(int n)
{
    int size = count(n);
    int i = 0;
    int quotent = 0;
    char *hex = malloc((sizeof(char) * size) + 1);
    char x;

    while (n != 0)
    { 
        quotent = (n % 16);   
        n = (n / 16);
        if (quotent < 10)
        {
            hex[i] = (quotent + '0');
            i++;
        }
        if (quotent >= 10 && quotent <= 15)
        {
            hex[i] = (55 + quotent);
            i++;
        }
    }
    hex[i] = '\0';
    i = 0;
    size = strlen(hex) - 1;
    while (size > i)
    {
        x = hex[size];
        hex[size] = hex[i];
        hex[i] = x;
        i++;
        size--;
    }
    while (*hex)
    {
        write(1, &*hex, 1);
        hex++;
    }
    free(hex);
}

int count_hex(int n)
{
    int i = 0;

    while (n != 0)
    {    
        n = (n / 16);
        i++;
    }
    i++;
    return (i);
    
}

void lower_hex(int n)
{
    int size = count(n);
    int i = 0;
    int quotent = 0;
    char *hex = malloc((sizeof(char) * size) + 1);
    char x;

    while (n != 0)
    { 
        quotent = (n % 16);   
        n = (n / 16);
        if (quotent < 10)
        {
            hex[i] = (quotent + '0');
            i++;
        }
        if (quotent >= 10 && quotent <= 15)
        {
            hex[i] = (87 + quotent);
            i++;
        }
    }
    hex[i] = '\0';
    i = 0;
    size = strlen(hex) - 1;
    while (size > i)
    {
        x = hex[size];
        hex[size] = hex[i];
        hex[i] = x;
        i++;
        size--;
    }
    while (*hex)
    {
        write(1, &*hex, 1);
        hex++;
    }
    free(hex);
}

int ft_printf(const char *format, ...)
{
    int total = 0;
    if (!is_valid_parse(format))
        printf("parsing failed\n");
    va_list args;
    va_start(args, format);

    while (*format)
    {
        if (*format == '%')
        {
            format++;
            if (*format == '%')
            {
                write(1, &*format, 1);
                total++;
            }
            if (*format == 'd' || *format == 'i')
            {
                int n = va_arg(args, int);
                total += ft_countnbr(n);
                ft_putnbr(n);
            }
            if (*format == 'c')
            {
                total++;
                ft_putchar(va_arg(args, int));
            }
            if (*format == 's')
            {
                char *string = va_arg(args, char *);
                total += strlen(string);
                putstr(string);
            }
            if (*format == 'u')
            {
                unsigned int nb = va_arg(args, unsigned int);
                total += ft_count_unsigned(nb);
                ft_put_unsigned(nb);
            }
            if (*format == 'x')
            {
                int hex = va_arg(args, int);
                lower_hex(hex);
                total += count_hex(hex);
            }
            if (*format == 'X')
            {
                int hex = va_arg(args, int);
                upper_hex(hex);
                total += count_hex(hex);
            }
            format++;

        }
        else 
        {
            write(1, &(*format), 1);
            total++;
            format++;
        }
    }
    va_end(args);
    return(total);
}