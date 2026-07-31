#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"



SETTINGS light_source_input_method(SETTINGS s_temp) // #2-1
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<LIGHT SOURCE INPUT METHOD (SI unit)>\n\n");

	print_source_type();

	printf(" source type : (current val.) %d -> (new val.) ", s_temp.source_type);
	scanf("%d", &s_temp.source_type);

	printf("\n\n you input the values as follows -> %d \n\n", s_temp.source_type);

	return s_temp;
}

SETTINGS internal_source_range(SETTINGS s_temp) // #2-2
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<INTERNAL SOURCE RANGE (SCALEs unit)>\n\n");

	printf(" source range i from : (current val.) %g -> (new val.) ", s_temp.internal_sc_range_1.i);
	scanf("%f", &s_temp.internal_sc_range_1.i);

	printf(" source range j from : (current val.) %g -> (new val.) ", s_temp.internal_sc_range_1.j);
	scanf("%f", &s_temp.internal_sc_range_1.j);

	printf(" source range k from : (current val.) %g -> (new val.) ", s_temp.internal_sc_range_1.k);
	scanf("%f", &s_temp.internal_sc_range_1.k);

	printf("\n");

	printf(" source range i to : (current val.) %g -> (new val.) ", s_temp.internal_sc_range_2.i);
	scanf("%f", &s_temp.internal_sc_range_2.i);

	printf(" source range j to : (current val.) %g -> (new val.) ", s_temp.internal_sc_range_2.j);
	scanf("%f", &s_temp.internal_sc_range_2.j);

	printf(" source range k to : (current val.) %g -> (new val.) ", s_temp.internal_sc_range_2.k);
	scanf("%f", &s_temp.internal_sc_range_2.k);

	printf("\n\n you input the values as follows -> %g, %g, %g, %g, %g, %g\n\n", s_temp.internal_sc_range_1.i, s_temp.internal_sc_range_1.j, s_temp.internal_sc_range_1.k, s_temp.internal_sc_range_2.i, s_temp.internal_sc_range_2.j, s_temp.internal_sc_range_2.k);

	return s_temp;
}

SETTINGS internal_wave_source_setting(SETTINGS s_temp) // #2-3
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<INTERNAL SOURCE SETTING (SCALEs unit)>\n\n");

	printf("(polarization type : 1=ExWave, 2=EyWave, 3=EzWave, 4=HxWave, 5=HyWave, 6=HzWave,\n 7=ExPulse 8=...)\n\n");

	printf(" polarization type : (current val.) %d -> (new val.) ", s_temp.inter_wave_polarization);

	scanf("%d", &s_temp.inter_wave_polarization);


	printf("\n\n you input the values as follows -> %d\n\n", s_temp.inter_wave_polarization);

	return s_temp;
}





SETTINGS total_field_setting(SETTINGS s_temp) // #2-3
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<TOTAL FIELD SETTINGS (SCALEs unit)>\n\n");

	printf(" total field i from : (current val.) %g -> (new val.) ", s_temp.TF_range_1.i);
	scanf("%f", &s_temp.TF_range_1.i);

	printf(" total field j from : (current val.) %g -> (new val.) ", s_temp.TF_range_1.j);
	scanf("%f", &s_temp.TF_range_1.j);

	printf(" total field k from : (current val.) %g -> (new val.) ", s_temp.TF_range_1.k);
	scanf("%f", &s_temp.TF_range_1.k);

	printf("\n");

	printf(" total field i to : (current val.) %g -> (new val.) ", s_temp.TF_range_2.i);
	scanf("%f", &s_temp.TF_range_2.i);

	printf(" total field j to : (current val.) %g -> (new val.) ", s_temp.TF_range_2.j);
	scanf("%f", &s_temp.TF_range_2.j);

	printf(" total field k to : (current val.) %g -> (new val.) ", s_temp.TF_range_2.k);
	scanf("%f", &s_temp.TF_range_2.k);

	printf("\n\n you input the values as follows -> %g, %g, %g, %g, %g, %g\n\n", s_temp.TF_range_1.i, s_temp.TF_range_1.j, s_temp.TF_range_1.k, s_temp.TF_range_2.i, s_temp.TF_range_2.j, s_temp.TF_range_2.k);

	return s_temp;
}




SETTINGS scattering_field_setting(SETTINGS s_temp) // #2-4
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<SCATTERING FIELD SETTINGS (SCALEs unit)>\n\n");

	printf(" scattering field i from : (current val.) %g -> (new val.) ", s_temp.SF_range_1.i);
	scanf("%f", &s_temp.SF_range_1.i);

	printf(" scattering field j from : (current val.) %g -> (new val.) ", s_temp.SF_range_1.j);
	scanf("%f", &s_temp.SF_range_1.j);

	printf(" scattering field k from : (current val.) %g -> (new val.) ", s_temp.SF_range_1.k);
	scanf("%f", &s_temp.SF_range_1.k);

	printf("\n");

	printf(" scattering field i to : (current val.) %g -> (new val.) ", s_temp.SF_range_2.i);
	scanf("%f", &s_temp.SF_range_2.i);

	printf(" scattering field j to : (current val.) %g -> (new val.) ", s_temp.SF_range_2.j);
	scanf("%f", &s_temp.SF_range_2.j);

	printf(" scattering field k to : (current val.) %g -> (new val.) ", s_temp.SF_range_2.k);
	scanf("%f", &s_temp.SF_range_2.k);

	printf("\n\n you input the values as follows -> %g, %g, %g, %g, %g, %g\n\n", s_temp.SF_range_1.i, s_temp.SF_range_1.j, s_temp.SF_range_1.k, s_temp.SF_range_2.i, s_temp.SF_range_2.j, s_temp.SF_range_2.k);
	printf("\n");

	return s_temp;
}


SETTINGS TSFS_incident_wave_setting(SETTINGS s_temp)
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<TS/FS INCIDNET WAVE SETTING (SCALEs unit)>\n\n");

	printf("(polarization type : 1=Ex, 2=Ey, 3=Ez, 4=Hx, 5=Hy, 6=Hz)\n\n");

	printf(" polarization type : (current val.) %d -> (new val.) ", s_temp.TF_SF_i_wave_polarization);
	scanf("%d", &s_temp.TF_SF_i_wave_polarization);

	printf("\n(wave propagation direction : 1=+x, 2=-x, 3=+y, 4=-y, 5=+z, 6=-z)\n\n");

	printf(" polarization type : (current val.) %d -> (new val.) ", s_temp.TF_SF_i_wave_propa_direction);
	scanf("%d", &s_temp.TF_SF_i_wave_propa_direction);

	
	printf("\n\n you input the values as follows -> %d, %d\n\n", s_temp.TF_SF_i_wave_polarization, s_temp.TF_SF_i_wave_propa_direction);
	printf("\n");

	return s_temp;
}

SETTINGS pulse_parameter_setting(SETTINGS s_temp)
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<PULSE PARAMETER SETTING (SCALEs unit)>\n\n");

	printf("Now working...");

	printf("\n");

	return s_temp;
}