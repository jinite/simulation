#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "material and csv file operation.h"
#include "grid operation.h"

void method_1(SETTINGS s_temp)
{
	// variable declaration
	GRID_FILE_DECLARATIVES g_dec;
	float *m_reader = NULL; // reading variables
	float *nm_reader = NULL;
	char *g_reader = NULL;
	float *E_reader = NULL;
	float *H_reader = NULL;

	float *D_reader = NULL; // for auxiliary field PML
	float *B_reader = NULL; // for auxiliary field PML

	T_SAMPLING *t_reader = NULL; // for time-resolved sampling

	int n_sampling_mat_data = 0;// the number of sampling wavelength
	int length_mat; // the length of material information memory field
	int length_grid; // size of grid field
	int wavelength_number; // defined wavelength number in material array

	int wavelength_mode; // determine specific wavelength or full wavelength
	int max_wavelength_calculation_loop;
	int wavelength_calculation_loop_counter;
	int picked_wave;
	float wavelength; // current wavelength


	int i, j; // loop counter
	float delta_t; // CFL condtion for time step
	SPATIAL_INDEX_C field_start;
	SPATIAL_INDEX_C field_end;

	EDGE_6_BBBBBB edge_distinguish;

	SPATIAL_INDEX current_point; // current calculation point in pure index
	SPATIAL_INDEX_C current_point_c; // current calculation point in index_c
	SPATIAL_INDEX test_point_source_position = { 25,25,25 }; // test_point_source_position

	int answer_t, answer_t_field, answer_s, answer_s_field; // sampling method
	int size_sampling_field; // size of sampling field in pure index
	int t_field_counter = 0; // address counter for successive input to t_reader
	char field_determinant;
	void(*p_t_fnt[20])(GRID_FILE_DECLARATIVES *, T_SAMPLING *, float *, float, SPATIAL_INDEX); // function pointer array for fast access of t-resolved function
	SPATIAL_INDEX t_sampling_region_1, t_sampling_region_2; // sampling plane




	FILE *f;

	// 1. matirial file access and upload to RAM
	// 1) load file and make material property array for e1, e2, u1, u2
	f = fopen(MATERIAL_CONSTANT_RECONST, "rb");
	if (f == NULL)
	{
		perror("Material reconstruction file not found\n");
		printf("Quit the FDTD calculation\n");
		return;
	}
	fread(&n_sampling_mat_data, sizeof(int), 1, f);
	length_mat = n_sampling_mat_data * ((MAX_material_number + 1) * 4 + 1);
	m_reader = (float *)malloc(sizeof(float) * length_mat); // 4 means e1, e2, u1, u2, and 1 means sampled wavelength data
	fread(m_reader, sizeof(float) * length_mat, 1, f); // read material data from material reconst file
	fclose(f);

	// 2) make material property array for e, sigma, u, sigma_m
	nm_reader = (float *)malloc(sizeof(float) * length_mat);
	// make picked wavelength part
	for (i = 1; i <= n_sampling_mat_data; i++)
	{
		nm_reader[i - 1] = m_reader[i - 1];
	}
	// make picked property part e, sigma, u, sigma_m
	for (j = 0; j <= MAX_material_number; j++)
	{
		for (i = 1; i <= n_sampling_mat_data; i++)
		{
			nm_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j)] = s_temp.e0 * m_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j)]; // for e
			nm_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j) + n_sampling_mat_data] = s_temp.e0 * m_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j) + n_sampling_mat_data] * 2 * Pi * s_temp.c0 / (m_reader[i - 1] * s_temp.scalew); // for sigma
			nm_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j) + 2 * n_sampling_mat_data] = s_temp.u0 * m_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j) + 2 * n_sampling_mat_data]; // for u
			nm_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j) + 3 * n_sampling_mat_data] = s_temp.u0 * m_reader[n_sampling_mat_data + (i - 1) + (4 * n_sampling_mat_data * j) + 3 * n_sampling_mat_data] * 2 * Pi * s_temp.c0 / (m_reader[i - 1] * s_temp.scalew); // for sigma_m
		}
	}

	printf("the number of sampled wavelength : %d (from %g to %g)\n", n_sampling_mat_data, *m_reader, *(m_reader + n_sampling_mat_data - 1));
	// read result : n_sampling_mat_data, length_mat, m_reader

	
	// 2. grid file access and upload to RAM
	f = fopen(GRID_FILE, "rb");
	if (f == NULL)
	{
		perror("grid file not found\n");
		printf("Quit the FDTD calculation\n");
		return;
	}
	fread(&g_dec, sizeof(GRID_FILE_DECLARATIVES), 1, f);
	length_grid = g_dec.grid_size_c.ic * g_dec.grid_size_c.jc * g_dec.grid_size_c.kc; // number of total grid points
	g_reader = (char *)malloc(sizeof(char) * length_grid);
	fread(g_reader, sizeof(char) * length_grid, 1, f);
	fclose(f);

	printf("the number of total grid points : %d(i) * %d(j) * %d(k) = %d\n", g_dec.grid_size_c.ic, g_dec.grid_size_c.jc, g_dec.grid_size_c.kc, length_grid);
	// read result : g_dec, length_grid, g_reader


	// 3. make E, H field with float type based on grid field accessible with g_reader
	E_reader = (float *)malloc(sizeof(float) * length_grid);
	H_reader = (float *)malloc(sizeof(float) * length_grid);
	printf("E and H field defined based on grid field.\n");
	printf("The each size of E and H fields is %d Bytes.\n", sizeof(float) * length_grid);

	// 3-1 D, B field for auxiliary field PML
	D_reader = (float *)malloc(sizeof(float) * length_grid);
	B_reader = (float *)malloc(sizeof(float) * length_grid);
	// result : E_reader, H-reader , D_reader, B_reader


	// 4. define index_c of boundary
	printf("\ndefining field range in index_c...\n");
	field_start = det_near_index_c_uniform(g_dec, s_temp.f_size_1);
	field_end = det_near_index_c_uniform(g_dec, s_temp.f_size_2);
	
	printf("Simulation field start : %d %d %d\n", field_start.ic, field_start.jc, field_start.kc);
	printf("SImulation field end : %d %d %d\n", field_end.ic, field_end.jc, field_end.kc);

	// result : field_start, field_end, TF_start, TF_end, SF_start, SF_end
	
	


	// 5. determine time step by 3D CFL condtion (for uniform grid)
	delta_t = 1 / (s_temp.c0 * sqrtf(1 / powf(s_temp.scales * g_dec.g_saparation_i[1], 2) + 1 / powf(s_temp.scales * g_dec.g_saparation_j[1], 2) + 1 / powf(s_temp.scales * g_dec.g_saparation_k[1], 2)));
	printf("delta_t : %g \n", delta_t);



	// 6. check time resolved calculation
	printf("time-resolved sampling needed (enter 1(yes) or 2(no)) ? ");
	scanf("%d", &answer_t);
	if (answer_t == 1)
	{
		printf("\nYou choose Yes for time-resolved sampling.\n");
		printf("\nPlease input the sampling information.\n");
		printf("\nSet the region of sampling.\n");

		// pure index field size determination
		printf("\npure grid point start from (%g, %g, %g) to (%g, %g, %g)\n", cal2pure_index(field_start).i, cal2pure_index(field_start).j, cal2pure_index(field_start).k, cal2pure_index(field_end).i, cal2pure_index(field_end).j, cal2pure_index(field_end).k);

		printf(" sampling range i (index) from : ");
		scanf("%f", &t_sampling_region_1.i);
		printf(" sampling range j (index) from : ");
		scanf("%f", &t_sampling_region_1.j);
		printf(" sampling range k (index) from : ");
		scanf("%f", &t_sampling_region_1.k);
		printf(" sampling range i (index) to : ");
		scanf("%f", &t_sampling_region_2.i);
		printf(" sampling range j (index) to : ");
		scanf("%f", &t_sampling_region_2.j);
		printf(" sampling range k (index) to : ");
		scanf("%f", &t_sampling_region_2.k);
		printf(" What kind of field (0-Ex, 1-Ey, 2-Ez, 3-E, 4-Hx, 5-Hy, 6-Hz, 7-H) ? : ");
		scanf("%d", &answer_t_field);

		// function pointer array for fast access to function
		p_t_fnt[0] = t_sampling_Ex;
		p_t_fnt[1] = t_sampling_Ey;
		p_t_fnt[2] = t_sampling_Ez;
		p_t_fnt[3] = t_sampling_E;
		p_t_fnt[4] = t_sampling_Hx;
		p_t_fnt[5] = t_sampling_Hy;
		p_t_fnt[6] = t_sampling_Hz;
		p_t_fnt[7] = t_sampling_H;

		printf("\nYou input sampling region from (%g, %g, %g) to (%g, %g, %g)\n", t_sampling_region_1.i, t_sampling_region_1.j, t_sampling_region_1.k, t_sampling_region_2.i, t_sampling_region_2.j, t_sampling_region_2.k);

		// sampling field determinant for calculation acceleration
		if (answer_t_field == 0 || answer_t_field == 1 || answer_t_field == 2 || answer_t_field == 3)
		{
			field_determinant = 0; // 0 for E
		}
		else
		{
			field_determinant = 1; // 1 for H
		}


		// make sampling t_field in heap
		size_sampling_field = (abs((int)t_sampling_region_1.i - (int)t_sampling_region_2.i) + 1) * (abs((int)t_sampling_region_1.j - (int)t_sampling_region_2.j) + 1) * (abs((int)t_sampling_region_1.k - (int)t_sampling_region_2.k) + 1);
		t_reader = (T_SAMPLING *)malloc(sizeof(T_SAMPLING) * size_sampling_field * s_temp.t_steps);

		printf("\nsize of sampling field in pure index : %d\n", size_sampling_field);
		printf("size of sampling field memory : %d Byte\n", sizeof(T_SAMPLING) * size_sampling_field * s_temp.t_steps);
		system("pause");

	}
	else
	{
		printf("\nYou choose No for time-resolved sampling.\n");
	}
	// result : t_sampling_region_1, t_sampling_region_2, field_determinant, answer_t_field, size_sampling_field, t_reader


	// 7. check space resolved calculation --------------------------------------------------------------- after t-resolved sampling
	printf("\nspace-resolved sampling needed (enter 1(yes) or 2(no)) ? ");
	scanf("%d", &answer_s);
	if (answer_s == 1)
	{
		printf("\nYou choose Yes for time-resolved sampling.\n");
		printf(" What kind of field (0-Ex, 1-Ey, 2-Ez, 3-E, 4-Hx, 5-Hy, 6-Hz, 7-H) ? : ");
		scanf("%d", &answer_s_field);
	}
	else
	{
		printf("\nYou choose No for time-resolved sampling.\n");
	}


	// 8. pick wavelength
	// print calculatable wavelength
	printf("\n\n wavelength setting\n");
	printf("1. set full wavelength/ 2. pick specific wavelength\n");
	printf(" ? ");
	scanf("%d", &wavelength_mode);
	
	printf("\n--------------------\n");
	for (i = 1; i <= n_sampling_mat_data; i++)
	{
		printf("%02d = %8g   ", i, *(nm_reader + i - 1) * s_temp.scalew);
		if ((i % 5) == 0) printf("\n");
	}
	printf("\n--------------------\n");

	if (wavelength_mode == 1)
	{
		printf("You chose full spectrum mode\n");
		max_wavelength_calculation_loop = n_sampling_mat_data;

	}
	else
	{
		printf("You chose single wavelength mode\n");
		max_wavelength_calculation_loop = 1;
		printf("pick one wavelength (input number) : ");
		scanf("%d", &picked_wave);
	}



	for (wavelength_calculation_loop_counter = 1; wavelength_calculation_loop_counter <= max_wavelength_calculation_loop; wavelength_calculation_loop_counter++)
	{
		wavelength = *(nm_reader + wavelength_calculation_loop_counter - 1);
		if (max_wavelength_calculation_loop == 1)
		{
			wavelength = *(nm_reader + picked_wave - 1);
		}
		printf("\n\ncurrent calculating wavelength : %g (m)\n", wavelength * s_temp.scalew);

		
		// 9. Field calculation
		// 1) field initialization
		for (i = 1; i <= length_grid; i++)
		{
			H_reader[i - 1] = 0;
			E_reader[i - 1] = 0;
			D_reader[i - 1] = 0;
			B_reader[i - 1] = 0;
		}

		printf("\nfield initialization completed with 0 value\n\n");

		// 2) 3D FDTD update equation
		for (j = 1; j <= s_temp.t_steps; j++)
		{
			// 2-1) 3D FDTD update equation for E
			for (i = 1; i <= length_grid; i++)
			{
				// 1)) current point (pure index and index_c) determination from loop counter i. i - 1 is grid address
				current_point_c = addr2index_c_fast(&g_dec, i - 1);
				current_point = cal2pure_index(current_point_c);

				// 2)) if current point is half integer index, do not calculate
				if ((current_point.i != (int)current_point.i) || (current_point.j != (int)current_point.j) || (current_point.k != (int)current_point.k)) continue;

				// 2.5)) Time resolved sampling for E
				if (answer_t == 1) // 1 for TRUE of t_sampling
				{
					if (field_determinant == 0) // 0 for E
					{
						if (region_determinant_pure(t_sampling_region_1, t_sampling_region_2, current_point) == 1)
						{
							p_t_fnt[answer_t_field](&g_dec, t_reader + t_field_counter, E_reader, delta_t / 2 + (j - 2) * delta_t, current_point);
							t_field_counter++;

						}
					}
				}


				// 3)) do not calculate at the edge
				edge_distinguish = inside_edge_determinant(field_start, field_end, current_point_c, Non_calculation_edge); // edge distingiush
				if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) > 0) continue; // means if this is edge, skip the calculation
				
				// 4)) auxiliary field PML (interface) for E
				edge_distinguish = inside_edge_determinant(field_start, field_end, current_point_c, Thickness_of_PML_c_index + Non_calculation_edge); // edge distingiush
				if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) > 0)
				{
					auxPML_ExUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, D_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);
					auxPML_EyUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, D_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);
					auxPML_EzUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, D_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);
					continue;
				}
				
				
				// 5)) general E field calculation
				ExUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, current_point);
				EyUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, current_point);
				EzUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, current_point);
				

				// 6)) E wave internal light source input
				if (s_temp.source_type == 1)
				{
					if (s_temp.inter_wave_polarization == 1 || s_temp.inter_wave_polarization == 2 || s_temp.inter_wave_polarization == 3)
					{

						if (region_determinant_pure(s_temp.internal_sc_range_1, s_temp.internal_sc_range_2, current_point) == 1)
						{
							edge_distinguish = inside_edge_determinant(field_start, field_end, current_point_c, Thickness_of_PML_c_index + Non_calculation_edge + 4); // edge distingiush
							if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) == 0)
							{
								internal_source_input(&s_temp, &g_dec, E_reader, wavelength, delta_t, j - 0.5f, current_point);
							}
						}
					}
				}


				// 7)) TF/SF E input
				/* incident field input method
				*(E_reader + index_c2addr_fast(&g_dec, index_c_coordinate_offset(current_point_c, 1, 0, 0))) = TFSF_source_value(&s_temp, &g_dec, wavelength, delta_t, j - 0.5f, index_c_coordinate_offset(current_point_c, 1, 0, 0));
				*/



				


			}


			printf("E field calculation finished : time step = %d (%g s)\n", j, delta_t / 2 + (j - 1) * delta_t);

			// 2-2) 3D FDTD update equation for H
			for (i = 1; i <= length_grid; i++)
			{
				// 1)) current point (pure index and index_c) determination from loop counter i. i - 1 is grid address
				current_point_c = addr2index_c_fast(&g_dec, i - 1);
				current_point = cal2pure_index(current_point_c);

				// 2)) if current point is half integer index, do not calculate
				if ((current_point.i != (int)current_point.i) || (current_point.j != (int)current_point.j) || (current_point.k != (int)current_point.k)) continue;

				// 2.5)) Time resolved sampling for H
				if (answer_t == 1) // 1 for TRUE of t_sampling
				{
					if (field_determinant == 1) // 1 for H
					{
						if (region_determinant_pure(t_sampling_region_1, t_sampling_region_2, current_point) == 1)
						{
							p_t_fnt[answer_t_field](&g_dec, t_reader + t_field_counter, H_reader, (j - 1) * delta_t, current_point);
							t_field_counter++;

						}
					}
				}

				// 3)) do not calculate at the edge
				edge_distinguish = inside_edge_determinant(field_start, field_end, current_point_c, Non_calculation_edge); // edge distingiush
				if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) > 0) continue; // means if this is edge, skip the calculation

				// 4)) auxiliary field PML (interface) for H
				edge_distinguish = inside_edge_determinant(field_start, field_end, current_point_c, Thickness_of_PML_c_index + Non_calculation_edge); // edge distingiush
				if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) > 0)
				{
					auxPML_HxUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, B_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);
					auxPML_HyUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, B_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);
					auxPML_HzUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, B_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);
					continue;
				}
				
				
				// 5)) general E field calculation
				HxUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, current_point);
				HyUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, current_point);
				HzUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, current_point);

				// 6)) H wave internal light source input
				if (s_temp.source_type == 1)
				{
					if (s_temp.inter_wave_polarization == 4 || s_temp.inter_wave_polarization == 5 || s_temp.inter_wave_polarization == 6)
					{

						if (region_determinant_pure(s_temp.internal_sc_range_1, s_temp.internal_sc_range_2, current_point) == 1)
						{
							edge_distinguish = inside_edge_determinant(field_start, field_end, current_point_c, Thickness_of_PML_c_index + Non_calculation_edge + 4); // edge distingiush
							if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) == 0)
							{
								internal_source_input(&s_temp, &g_dec, E_reader, wavelength, delta_t, j, current_point);
							}
						}
					}
				}
	

				// 7)) TF/SF H input










			}
			printf("H field calculation finished : time step = %d (%g s)\n", j, j * delta_t);




		}


		// time resolved sampling file operation
		if (answer_t == 1)
		{
			printf("\nNow making the temporal field results...\n");
			t_field_saver(t_reader, size_sampling_field * s_temp.t_steps, wavelength * s_temp.scalew);
		}



		// space resolved sampling
		if (answer_s == 1)
		{
			printf("\nNow making the spatial field results...\n");
			field2csv(&g_dec, field_start, field_end, E_reader, H_reader, answer_s_field, wavelength * s_temp.scalew);
		}





	}










	free(m_reader); // evacuate heap region after calculation
	free(nm_reader); // evacuate heap region after calculation
	free(g_reader); // evacuate heap region after calculation
	free(H_reader); // evacuate heap region after calculation
	free(E_reader); // evacuate heap region after calculation
	free(B_reader); // evacuate heap region after calculation
	free(D_reader); // evacuate heap region after calculation
	free(t_reader); // evacuate heap region after calculation

	printf("\nCalculation finished\n");

	return;

	// simulation end


	/*

	SPATIAL_INDEX base_point = { 2,2,2 };

	SPATIAL_INDEX test_point1 = { 3,2.5,2 };
	SPATIAL_INDEX test_point2 = { 2,2.5,2 };

	SPATIAL_INDEX check_point = { 2.5,2.5,2 };

	*(E_reader + index_c2addr_fast(&g_dec, pure2cal_index(test_point1))) = 15;
	*(E_reader + index_c2addr_fast(&g_dec, pure2cal_index(test_point2))) = 27;
	*(H_reader + index_c2addr_fast(&g_dec, pure2cal_index(check_point))) = 13;
	
	printf("\n test point value = %g\n", *(H_reader + index_c2addr_fast(&g_dec, pure2cal_index(test_point1))));
		
	HzUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, nm_reader, n_sampling_mat_data, 780, delta_t, base_point);

	printf("\n check point value = %g\n", *(H_reader + index_c2addr_fast(&g_dec, pure2cal_index(check_point))));
	


	// test script


	SPATIAL_INDEX test_point1 = { 3,2.5,2 };
	SPATIAL_INDEX test_point2 = { 2,2.5,2 };

	SPATIAL_INDEX check_point = { 2.5,2.5,2 };

	edge_distinguish = { 0,0,1,0,0,0 };
	current_point = { 45,45,25 };

	*(E_reader + index_c2addr_fast(&g_dec, pure2cal_index(test_point1))) = 15;
	*(E_reader + index_c2addr_fast(&g_dec, pure2cal_index(test_point2))) = 27;
	*(H_reader + index_c2addr_fast(&g_dec, pure2cal_index(check_point))) = 13;

	auxPML_ExUpdate(&s_temp, &g_dec, g_reader, E_reader, H_reader, D_reader, nm_reader, n_sampling_mat_data, wavelength, delta_t, edge_distinguish, current_point);

	system("pause");

	//----------------



	*/

}