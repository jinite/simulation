#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

void method_1(SETTINGS s_temp);

SETTINGS start_simulation(SETTINGS s_temp)
{
	switch (s_temp.sample_method)
	{
	case 1:
		printf("method 1 : E-field after total time steps\n");
		method_1(s_temp);
		break;

	case 2:
		printf("method 2");
		break;

	case 3:
		printf("method 3");
		break;

	case 4:
		printf("method 4");
		break;

	case 5:
		printf("method 5");
		break;

	default:
		printf("unknown method");
	}

	return s_temp;

}