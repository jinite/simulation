#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

SETTINGS sampling_method(SETTINGS s_temp) // #3-1
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<SAMPLING METHOD>\n\n");

	print_sampling_method();

	printf(" sampling method : (current val.) %d -> (new val.) ", s_temp.sample_method);
	scanf("%d", &s_temp.sample_method);

	return s_temp;
}

SETTINGS total_time_step(SETTINGS s_temp) // #3-2
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<TOTAL TIME STEPS (CFL condition unit)>\n\n");

	printf(" total time steps : (current val.) %d -> (new val.) ", s_temp.t_steps);
	scanf("%d", &s_temp.t_steps);

	return s_temp;
}

SETTINGS sampling_plane(SETTINGS s_temp) // #3-3
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<SAMPLING PLANE SETTINGS (SCALEs unit)>\n\n");

	printf(" Sampling Plane i from : (current val.) %g -> (new val.) ", s_temp.sampling_plane_1.i);
	scanf("%f", &s_temp.sampling_plane_1.i);

	printf(" Sampling Plane j from : (current val.) %g -> (new val.) ", s_temp.sampling_plane_1.j);
	scanf("%f", &s_temp.sampling_plane_1.j);

	printf(" Sampling Plane k from : (current val.) %g -> (new val.) ", s_temp.sampling_plane_1.k);
	scanf("%f", &s_temp.sampling_plane_1.k);

	printf("\n");

	printf(" Sampling Plane i to : (current val.) %g -> (new val.) ", s_temp.sampling_plane_2.i);
	scanf("%f", &s_temp.sampling_plane_2.i);

	printf(" Sampling Plane j to : (current val.) %g -> (new val.) ", s_temp.sampling_plane_2.j);
	scanf("%f", &s_temp.sampling_plane_2.j);

	printf(" Sampling Plane k to : (current val.) %g -> (new val.) ", s_temp.sampling_plane_2.k);
	scanf("%f", &s_temp.sampling_plane_2.k);

	printf("\n\n you input the values as follows -> %g, %g, %g, %g, %g, %g\n\n", s_temp.sampling_plane_1.i, s_temp.sampling_plane_1.j, s_temp.sampling_plane_1.k, s_temp.sampling_plane_2.i, s_temp.sampling_plane_2.j, s_temp.sampling_plane_2.k);
	return s_temp;
}
