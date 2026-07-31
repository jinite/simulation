#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "text_graphics.h"

// print text point
void print_text_point(const char *ch, float x_current, float y_min, float y_max, float y_current)
{
	int i;
	int value = (y_current - y_min) * Y_SPLIT_TEXT_GRAPH / (y_max - y_min);
	printf("%8.3g |", x_current);

	if ((y_current > y_max) || (y_current < y_min))
	{
		for (i = 1; i <= Y_SPLIT_TEXT_GRAPH; i++)
		{
			printf(" ");
		}
	}
	else
	{
		for (i = 1; i <= value - 1; i++)
		{
			printf(" ");
		}
		printf("%s", ch);
		if (value == 0)
		{
			for (i = value + 2; i <= Y_SPLIT_TEXT_GRAPH; i++)
			{
				printf(" ");
			}
		}
		else
		{
			for (i = value + 1; i <= Y_SPLIT_TEXT_GRAPH; i++)
			{
				printf(" ");
			}
		}

	}
	printf("|");
	printf("\n");
}

// print axis
void print_text_axis_lower(const char *ch, float y_min, float y_max, float n_split,const char *y_axis_comment)
{
	int i;

	printf("%7s  |", " ");
	for (i = 1; i <= Y_SPLIT_TEXT_GRAPH; i++)
	{

		if (text_graph_mode_float(i, Y_SPLIT_TEXT_GRAPH / n_split) < 1)
		{
			printf("%s", ch);
			continue;
		}
		printf("-");
	}
	printf("|");
	printf("\n");
	printf("          ");
	for (i = 1; i <= Y_SPLIT_TEXT_GRAPH; i++)
	{

		if (text_graph_mode_float(i, Y_SPLIT_TEXT_GRAPH / n_split) < 1)
		{
			printf("%c%c%c%c%c", 8, 8, 8, 8, 8);
			printf("%6g", i * (y_max - y_min) / Y_SPLIT_TEXT_GRAPH + y_min);
			continue;
		}
		printf(" ");
	}
	printf("\n");


	printf("       ");
	for (i = 1; i <= Y_SPLIT_TEXT_GRAPH - 20; i++)
	{
		printf(" ");
	}
	printf("%s", y_axis_comment);
	printf("\n");

}

// print axis without number
void print_text_axis_upper(const char *ch, float n_split, const char *x_axis_comment)
{
	int i;
	float temp;
	printf("%s\n", x_axis_comment);
	printf("%7s  |", " ");
	for (i = 1; i <= Y_SPLIT_TEXT_GRAPH; i++)
	{

		if (text_graph_mode_float(i, Y_SPLIT_TEXT_GRAPH / n_split) < 1)
		{
			printf("%s", ch);
			continue;
		}
		printf("-");
	}
	printf("|");
	printf("\n");
}

// mode function for float type
float text_graph_mode_float(float a, float b)
{
	long long int c = fabsf(a / b);
	return a - b * c;
}