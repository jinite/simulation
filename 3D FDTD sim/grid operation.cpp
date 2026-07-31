#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "grid operation.h"
#include "material and csv file operation.h"


// auxiliary function for grid making
SPATIAL_INDEX cal2pure_index(SPATIAL_INDEX_C index_c) // coding finished
{
	SPATIAL_INDEX index;

	index.i = ((float)index_c.ic + 1) / 2;
	index.j = ((float)index_c.jc + 1) / 2;
	index.k = ((float)index_c.kc + 1) / 2;

	return index;
}

SPATIAL_INDEX_C pure2cal_index(SPATIAL_INDEX index) // coding finished
{
	SPATIAL_INDEX_C index_c;

	index_c.ic = (int)(2 * index.i - 1);
	index_c.jc = (int)(2 * index.j - 1);
	index_c.kc = (int)(2 * index.k - 1);

	return index_c;
}





// function for uniform grid
SPATIAL_INDEX_C g_uniform_total(SETTINGS s_temp) // coding finished
{
	SPATIAL_INDEX index;
	SPATIAL_INDEX_C index_c;

	index.i = (s_temp.f_size_2.x - s_temp.f_size_1.x) / s_temp.grid_setting.a + 1;
	index.j = (s_temp.f_size_2.y - s_temp.f_size_1.y) / s_temp.grid_setting.b + 1;
	index.k = (s_temp.f_size_2.z - s_temp.f_size_1.z) / s_temp.grid_setting.c + 1;

	return index_c = pure2cal_index(index);
}

// determine the current cooridate from index_c
CARTESIAN det_coordinate_uniform(GRID_FILE_DECLARATIVES g_dec, SPATIAL_INDEX_C index_c)
{
	CARTESIAN cor = { 0,0,0 };
	int i;

	for (i = 1; i <= (index_c.ic - 1); i++)
	{
		cor.x += g_dec.g_saparation_i[(i + 1) / 2] / 2;

	}

	for (i = 1; i <= (index_c.jc - 1); i++)
	{
		cor.y += g_dec.g_saparation_j[(i + 1) / 2] / 2;

	}

	for (i = 1; i <= (index_c.kc - 1); i++)
	{
		cor.z += g_dec.g_saparation_k[(i + 1) / 2] / 2;

	}
	
	return cor;

}

// determine the nearest and smaller index_c from coordinate
SPATIAL_INDEX_C det_near_index_c_uniform(GRID_FILE_DECLARATIVES g_dec, CARTESIAN coord)
{
	int i;
	float temp;
	SPATIAL_INDEX_C index_c;

	temp = 0;
	for (i = 1; temp <= coord.x; i++)
	{
		temp += g_dec.g_saparation_i[(i + 1) / 2] / 2;
	}
	index_c.ic = i - 1;

	temp = 0;
	for (i = 1; temp <= coord.y; i++)
	{
		temp += g_dec.g_saparation_j[(i + 1) / 2] / 2;
	}
	index_c.jc = i - 1;

	temp = 0;
	for (i = 1; temp <= coord.z; i++)
	{
		temp += g_dec.g_saparation_k[(i + 1) / 2] / 2;
	}
	index_c.kc = i - 1;

	return index_c;

}

// determine the region for cal index. 1 is TRUE, 0 is FALSE
char region_determinant(SPATIAL_INDEX_C region_start, SPATIAL_INDEX_C region_end, SPATIAL_INDEX_C point)
{
	char result = 0;

	if (region_start.ic <= point.ic && point.ic <= region_end.ic) result += 1;
	else if (region_end.ic <= point.ic && point.ic <= region_start.ic) result += 1;

	if (region_start.jc <= point.jc && point.jc <= region_end.jc) result += 1;
	else if (region_end.jc <= point.jc && point.jc <= region_start.jc) result += 1;

	if (region_start.kc <= point.kc && point.kc <= region_end.kc) result += 1;
	else if (region_end.kc <= point.kc && point.kc <= region_start.kc) result += 1;

	if (result == 3) return 1;
	else return 0;

}

// determine the region for pure index. 1 is TRUE, 0 is FALSE
char region_determinant_pure(SPATIAL_INDEX region_start, SPATIAL_INDEX region_end, SPATIAL_INDEX point)
{
	char result = 0;

	if (region_start.i <= point.i && point.i <= region_end.i) result += 1;
	else if (region_end.i <= point.i && point.i <= region_start.i) result += 1;

	if (region_start.j <= point.j && point.j <= region_end.j) result += 1;
	else if (region_end.j <= point.j && point.j <= region_start.j) result += 1;

	if (region_start.k <= point.k && point.k <= region_end.k) result += 1;
	else if (region_end.k <= point.k && point.k <= region_start.k) result += 1;

	if (result == 3) return 1;
	else return 0;

}





// determine the edge region with distance_index_c distance from the edge
EDGE_6_BBBBBB inside_edge_determinant(SPATIAL_INDEX_C region_start, SPATIAL_INDEX_C region_end, SPATIAL_INDEX_C point, int distance_index_c)
{

	EDGE_6_BBBBBB result = { 0,0,0,0,0,0 };

	if (region_start.ic <= region_end.ic)
	{
		if (abs(region_start.ic - point.ic) <= distance_index_c) result.small_ic = 1;
		if (abs(region_end.ic - point.ic) <= distance_index_c) result.big_ic = 1;
	}
	else
	{
		if (abs(region_start.ic - point.ic) <= distance_index_c) result.big_ic = 1;
		if (abs(region_end.ic - point.ic) <= distance_index_c) result.small_ic = 1;
	}

	if (region_start.jc <= region_end.jc)
	{
		if (abs(region_start.jc - point.jc) <= distance_index_c) result.small_jc = 1;
		if (abs(region_end.jc - point.jc) <= distance_index_c) result.big_jc = 1;
	}
	else
	{
		if (abs(region_start.jc - point.jc) <= distance_index_c) result.big_jc = 1;
		if (abs(region_end.jc - point.jc) <= distance_index_c) result.small_jc = 1;
	}

	if (region_start.kc <= region_end.kc)
	{
		if (abs(region_start.kc - point.kc) <= distance_index_c) result.small_kc = 1;
		if (abs(region_end.kc - point.kc) <= distance_index_c) result.big_kc = 1;
	}
	else
	{
		if (abs(region_start.kc - point.kc) <= distance_index_c) result.big_kc = 1;
		if (abs(region_end.kc - point.kc) <= distance_index_c) result.small_kc = 1;
	}

	return result;
}

// calculate distance between edge and current point in index_c scale (on the edge, value is 0)
EDGE_6_BBBBBB edge_offset(SPATIAL_INDEX_C region_start, SPATIAL_INDEX_C region_end, SPATIAL_INDEX_C point)
{
	EDGE_6_BBBBBB result = { 0,0,0,0,0,0 };

	if (region_start.ic <= region_end.ic)
	{
		result.big_ic = abs(region_end.ic - point.ic);
		result.small_ic = abs(region_start.ic - point.ic);
	}
	else
	{
		result.big_ic = abs(region_start.ic - point.ic);
		result.small_ic = abs(region_end.ic - point.ic);
	}

	if (region_start.jc <= region_end.jc)
	{
		result.big_jc = abs(region_end.jc - point.jc);
		result.small_jc = abs(region_start.jc - point.jc);
	}
	else
	{
		result.big_jc = abs(region_start.jc - point.jc);
		result.small_jc = abs(region_end.jc - point.jc);
	}

	if (region_start.kc <= region_end.kc)
	{
		result.big_kc = abs(region_end.kc - point.kc);
		result.small_kc = abs(region_start.kc - point.kc);
	}
	else
	{
		result.big_kc = abs(region_start.kc - point.kc);
		result.small_kc = abs(region_end.kc - point.kc);
	}

	return result;
}




char g_source_checker_uniform(GRID_FILE_DECLARATIVES g_dec, SETTINGS s_temp, SPATIAL_INDEX_C index_c) // not stored in any file. only calculation in simulation part
{
	char result;

	return result; // 1 for true, 0 for false
}

char g_total_field_checker_uniform(GRID_FILE_DECLARATIVES g_dec, SETTINGS s_temp, SPATIAL_INDEX_C index_c) // not stored in any file. only calculation in simulation part
{
	char result;

	return result; // 1 for true, 0 for false
}

char g_scat_field_checker_uniform(GRID_FILE_DECLARATIVES g_dec, SETTINGS s_temp, SPATIAL_INDEX_C index_c) // not stored in any file. only calculation in simulation part
{
	char result;

	return result; // 1 for true, 0 for false
}






char g_material_field_checker_uniform(GRID_FILE_DECLARATIVES g_dec, LAYER_SETTINGS l_temp, SPATIAL_INDEX_C index_c) // stored in grid file
{
	char result;
	


	return result; // 1 for true, 0 for false
}






void g_layer_accumulator_uniform(GRID_FILE_DECLARATIVES g_dec, SPATIAL_INDEX_C index_c) // accumulation of material number into spatial index in the grid file
{

	return;
}





// ambient for uniform grid
char g_ambient_uniform(GRID_FILE_DECLARATIVES g_dec, LAYER_SETTINGS l_temp, SPATIAL_INDEX_C index_c) // coding finished
{
	char result;
	if (l_temp.o_type == 0)// object type is 0 for ambient
	{
		result = 1;
	}
	else
	{
		result = 0;
	}

	return result; // 1 for true, 0 for false
}

// ellipsoid for uniform grid
char g_ellipsoid_uniform(GRID_FILE_DECLARATIVES g_dec, LAYER_SETTINGS l_temp, SPATIAL_INDEX_C index_c)
{
	char result; // return value (1=TRUE, 0=FALSE, -1=ERROR)
	float formula_result;
	CARTESIAN cor; // save currnt coordinate from index_c

	if (l_temp.o_type == 1)// object type is 1 for ellipsoid
	{
		// determine the current coordinate from index_c

		cor = det_coordinate_uniform(g_dec, index_c);

		// formula calculation
		formula_result = powf(cor.x - l_temp.offset.x, 2) / powf(l_temp.a, 2) + powf(cor.y - l_temp.offset.y, 2) / powf(l_temp.b, 2) + powf(cor.z - l_temp.offset.z, 2) / powf(l_temp.c, 2);
		if (formula_result <= 1)
		{
			result = 1;
		}
		else
		{
			result = 0;
		}

	}
	else
	{
		result = -1;
	}

	return result; // 1 for true, 0 for false, -1 for error
}


// elliptic cylinder for uniform grid
char g_elliptic_cylinder_uniform(GRID_FILE_DECLARATIVES g_dec, LAYER_SETTINGS l_temp, SPATIAL_INDEX_C index_c)
{
	char result; // return value (1=TRUE, 0=FALSE, -1=ERROR)
	float formula_result1, formula_result2;
	CARTESIAN cor; // save currnt coordinate from index_c

	if (l_temp.o_type == 2) // object type is 2 for elliptic cylinder
	{
		// determine the current coordinate from index_c
		cor = det_coordinate_uniform(g_dec, index_c);

		// formula calculation
		formula_result1 = powf(cor.x - l_temp.offset.x, 2) / powf(l_temp.a, 2) + powf(cor.y - l_temp.offset.y, 2) / powf(l_temp.b, 2);
		formula_result2 = fabs(2 * (cor.z - l_temp.offset.z) / l_temp.c);
		if (formula_result1 <= 1 && formula_result2 <= 1)
		{
			result = 1;
		}
		else
		{
			result = 0;
		}

	}
	else
	{
		result = -1;
	}

	return result; // 1 for true, 0 for false, -1 for error
}




// counter clockwise region (left side of arrow direction is TRUE, and right side of arrow direction is FALSE) for faceted cylinder
char counter_clockwise_region(float x1, float y1, float x2, float y2, float x, float y)
{
	float p, a, b;

	//x1 != x2
	if (x1 == x2)
	{
		if (y2 == y1) return 1;
		else if (y2 > y1)
		{
			if (x <= x1) return 1;
			else return 0;
		}
		else
		{
			if (x >= x1) return 1;
			else return 0;
		}

	}
	else
	{
		p = (x2 - x1) / fabs(x2 - x1);
		a = (y1 - y2) / (x1 - x2);
		b = y1 - x1 * a;
		if (p * y >= p * (a * x + b))
		{
			return 1;
		}
		else
		{
			return 0;
		}
	}
}





// faceted cylinder for uniform grid
char g_faceted_cylinder_uniform(GRID_FILE_DECLARATIVES g_dec, LAYER_SETTINGS l_temp, SPATIAL_INDEX_C index_c)
{
	char result; // return value (1=TRUE, 0=FALSE, -1=ERROR)
	float formula_result1;
	CARTESIAN cor; // save currnt coordinate from index_c

	if (l_temp.o_type == 3) // object type is 3 for faceted cylinder
	{
		// determine the current coordinate from index_c
		cor = det_coordinate_uniform(g_dec, index_c);

		// formula calculation
		formula_result1 = fabs(2 * (cor.z - l_temp.offset.z) / l_temp.c);
		// counter clock wise
		if (
			counter_clockwise_region(l_temp.prty[0][0] + l_temp.offset.x, l_temp.prty[0][1] + l_temp.offset.y, l_temp.prty[1][0] + l_temp.offset.x, l_temp.prty[1][1] + l_temp.offset.y, cor.x, cor.y) &&
			counter_clockwise_region(l_temp.prty[1][0] + l_temp.offset.x, l_temp.prty[1][1] + l_temp.offset.y, l_temp.prty[2][0] + l_temp.offset.x, l_temp.prty[2][1] + l_temp.offset.y, cor.x, cor.y) &&
			counter_clockwise_region(l_temp.prty[2][0] + l_temp.offset.x, l_temp.prty[2][1] + l_temp.offset.y, l_temp.prty[3][0] + l_temp.offset.x, l_temp.prty[3][1] + l_temp.offset.y, cor.x, cor.y) &&
			counter_clockwise_region(l_temp.prty[3][0] + l_temp.offset.x, l_temp.prty[3][1] + l_temp.offset.y, l_temp.prty[4][0] + l_temp.offset.x, l_temp.prty[4][1] + l_temp.offset.y, cor.x, cor.y) &&
			counter_clockwise_region(l_temp.prty[4][0] + l_temp.offset.x, l_temp.prty[4][1] + l_temp.offset.y, l_temp.prty[5][0] + l_temp.offset.x, l_temp.prty[5][1] + l_temp.offset.y, cor.x, cor.y) &&
			counter_clockwise_region(l_temp.prty[5][0] + l_temp.offset.x, l_temp.prty[5][1] + l_temp.offset.y, l_temp.prty[0][0] + l_temp.offset.x, l_temp.prty[0][1] + l_temp.offset.y, cor.x, cor.y) &&
			formula_result1 <= 1
			)
		{
			result = 1;
		}
		else
		{
			result = 0;
		}

	}
	else
	{
		result = -1;
	}

	return result; // 1 for true, 0 for false, -1 for error
}




// rectangular parallelepied for uniform grid
char g_rectangular_parallelepiped_uniform(GRID_FILE_DECLARATIVES g_dec, LAYER_SETTINGS l_temp, SPATIAL_INDEX_C index_c)
{
	char result; // return value (1=TRUE, 0=FALSE, -1=ERROR)
	float formula_result1, formula_result2, formula_result3;
	CARTESIAN cor; // save currnt coordinate from index_c

	if (l_temp.o_type == 4) // object type is 4 for rectangualr parallelepiepd
	{
		// determine the current coordinate from index_c
		cor = det_coordinate_uniform(g_dec, index_c);

		// formula calculation
		formula_result1 = fabs(2 * (cor.x - l_temp.offset.x) / l_temp.a);
		formula_result2 = fabs(2 * (cor.y - l_temp.offset.y) / l_temp.b);
		formula_result3 = fabs(2 * (cor.z - l_temp.offset.z) / l_temp.c);
		if (formula_result1 <= 1 && formula_result2 <= 1 && formula_result3 <= 1)
		{
			result = 1;
		}
		else
		{
			result = 0;
		}

	}
	else
	{
		result = -1;
	}

	return result; // 1 for true, 0 for false, -1 for error
}


// file address to index_c format -> address starts from 0
SPATIAL_INDEX_C addr2index_c(GRID_FILE_DECLARATIVES g_dec, int addr)
{
	SPATIAL_INDEX_C result;

	result.ic = (addr%g_dec.grid_size_c.ic) + 1;
	addr = addr / g_dec.grid_size_c.ic;

	result.jc = (addr%g_dec.grid_size_c.jc) + 1;
	addr = addr / g_dec.grid_size_c.jc;

	result.kc = addr + 1;

	return result;
}

// fast module address to index_c -> address starts from 0
SPATIAL_INDEX_C addr2index_c_fast(GRID_FILE_DECLARATIVES *g_dec, int addr)
{
	SPATIAL_INDEX_C result;

	result.ic = (addr % (g_dec->grid_size_c.ic)) + 1;
	addr = addr / g_dec->grid_size_c.ic;

	result.jc = (addr%(g_dec->grid_size_c.jc)) + 1;
	addr = addr / g_dec->grid_size_c.jc;

	result.kc = addr + 1;

	return result;
}



// index_c format to file address -> address starts from 0
int index_c2addr(GRID_FILE_DECLARATIVES g_dec, SPATIAL_INDEX_C index_c)
{
	int addr;
	addr = (index_c.ic - 1) + g_dec.grid_size_c.ic*(index_c.jc - 1) + g_dec.grid_size_c.ic*g_dec.grid_size_c.jc*(index_c.kc - 1);

	return addr;
}

// fast module index_c to address -> address starts from 0
int index_c2addr_fast(GRID_FILE_DECLARATIVES *g_dec, SPATIAL_INDEX_C index_c)
{
	int addr;
	addr = (index_c.ic - 1) + (g_dec->grid_size_c.ic) * (index_c.jc - 1) + (g_dec->grid_size_c.ic) * (g_dec->grid_size_c.jc) * (index_c.kc - 1);

	return addr;
}

// coordinate offset (you can get new coordinate shifted to offset)
SPATIAL_INDEX_C index_c_coordinate_offset(SPATIAL_INDEX_C base, int ic_offset, int jc_offset, int kc_offset)
{
	base.ic += ic_offset;
	base.jc += jc_offset;
	base.kc += kc_offset;

	return base;
}




// function for transformation of material field into CSV file to visulization
void g2csv(void)
{
	FILE *f_in, *f_out;
	GRID_FILE_DECLARATIVES g_dec;
	int addr, last_addr;
	char cbuffer[20];
	char mat_num;
	CARTESIAN current_cor;
	
	f_in = fopen("grid.dat", "rb");
	if (f_in == NULL)
	{
		perror("input file grid.dat");
	}
	f_out = fopen("grid_csv.csv", "w");
	if (f_out == NULL)
	{
		perror("ouput file grid_csv.csv");
	}

	fread(&g_dec, sizeof(GRID_FILE_DECLARATIVES), 1, f_in);
	last_addr = index_c2addr(g_dec, g_dec.grid_size_c);


	fseek(f_in, sizeof(GRID_FILE_DECLARATIVES), SEEK_SET);
	for (addr = 0; addr <= last_addr; addr++)
	{		
		current_cor = det_coordinate_uniform(g_dec, addr2index_c(g_dec, addr));
		fread(&mat_num, sizeof(char), 1, f_in);

		fputs(gcvt(current_cor.x, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt(current_cor.y, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt(current_cor.z, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt(mat_num, 7, cbuffer), f_out);
		fputc('\n', f_out);
	}
	fclose(f_in);
	fclose(f_out);
}

// field export with csv (space resolved result)
void field2csv(GRID_FILE_DECLARATIVES *g_dec, SPATIAL_INDEX_C field_start, SPATIAL_INDEX_C field_end, float *E_reader, float *H_reader ,int answer_s_field, float wavelength)
{
	SPATIAL_INDEX current_point;
	CARTESIAN current_cor;
	EDGE_6_BBBBBB edge_distinguish;
	int length_grid;
	char cbuffer[20];
	float value1, value2, value3, value;
	int i; // loop counter
	FILE *f;

	char filename[255] = "space_resolved_result(";
	char sim_info[50] = {};
	char filename_end[6] = ").csv";
	int step;

	gcvt(wavelength, 7, sim_info);

	for (i = 0; sim_info[i] != '\0'; i++)
	{
		filename[22 + i] = sim_info[i];
	}
	step = i;
	for (i = 0; i <= sizeof(filename_end) - 1; i++)
	{
		filename[22 + step + i] = filename_end[i];
	}
	
	f = fopen(filename, "w");
	if (f == NULL)
	{
		perror("ouput file space_resolved_result.csv");
	}

	length_grid = g_dec->grid_size_c.ic * g_dec->grid_size_c.jc * g_dec->grid_size_c.kc;

	for (i = 1; i <= length_grid; i++)
	{
		// 1) determine current point (pure index)
		current_point = cal2pure_index(addr2index_c_fast(g_dec, i - 1));

		// 2) if current point is half integer index, do not calculate
		if ((current_point.i != (int)current_point.i) || (current_point.j != (int)current_point.j) || (current_point.k != (int)current_point.k)) continue;

		// 3) if current point is on the edge, do not calculate
		edge_distinguish = inside_edge_determinant(field_start, field_end, addr2index_c_fast(g_dec, i - 1), Non_calculation_edge); // edge distingiush
		if ((edge_distinguish.big_ic + edge_distinguish.big_jc + edge_distinguish.big_kc + edge_distinguish.small_ic + edge_distinguish.small_jc + edge_distinguish.small_kc) > 0) continue; // means if this is edge, skip the evaluation
		

		// 4) calculate the value you want
		switch (answer_s_field)
		{
		case 0: // Ex
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 0)); // current point
			value = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 0))); // Ex
			break;
		case 1: // Ey
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 0)); // current point
			value = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 0))); // Ey
			break;
		case 2: // Ez
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 1)); // current point
			value = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 1))); // Ez
			break;
		case 3: // E
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 0)); // current point
			value1 = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 0))); // Ex
			value2 = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 0))); // Ey
			value3 = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 1))); // Ez
			value = sqrtf(powf(value1, 2) + powf(value2, 2) + powf(value3, 2));
			break;
		case 4: // Hx
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 1)); // current point
			value = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 1))); // Hx
			break;
		case 5: // Hy
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 1)); // current point
			value = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 1))); // Hy
			break;
		case 6: // Hz
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 1, 0)); // current point
			value = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 1, 0))); // Hz
			break;
		case 7: // H
			current_cor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 0)); // current point
			value1 = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 1))); // Hx
			value2 = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 1))); // Hy
			value3 = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 1, 0))); // Hz
			value = sqrtf(powf(value1, 2) + powf(value2, 2) + powf(value3, 2));
			break;
		default:
			printf("\nNo such kind of calcualtion method for space.\n");
			break;
		}
		// result : value, current_cor

		

		// 5) input the values, current_cor and value variables, to the file
		fputs(gcvt(current_cor.x, 7, cbuffer), f);
		fputc(',', f);
		fputs(gcvt(current_cor.y, 7, cbuffer), f);
		fputc(',', f);
		fputs(gcvt(current_cor.z, 7, cbuffer), f);
		fputc(',', f);
		fputs(gcvt(value, 7, cbuffer), f);
		fputc('\n', f);

	}
	fclose(f);
}

// time-resolved field export with csv
void t_field_saver(T_SAMPLING *t_reader, int size_of_t_reader, float wavelength)
{
	FILE *f_out;
	int i; // loop counter
	char cbuffer[20];
	char filename[255] = "time_resolved_result(";
	char sim_info[50] = {};
	char filename_end[6] = ").csv";
	int step;
	
	gcvt(wavelength, 7, sim_info);

	for (i = 0; sim_info[i] != '\0'; i++)
	{
		filename[21 + i] = sim_info[i];
	}
	step = i;
	for (i = 0; i <= sizeof(filename_end) - 1; i++)
	{
		filename[21 + step + i] = filename_end[i];
	}


	f_out = fopen(filename, "w");
	if (f_out == NULL)
	{
		perror("ouput file time_resolved_result.csv");
	}

	// to make faster process for size_of_t_reader to final address
	size_of_t_reader--;
	for (i = 0; i <= size_of_t_reader; i++)
	{
		
		// input the values, current_cor and value variables, to the file
		fputs(gcvt((t_reader + i)->time, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt((t_reader + i)->coor.x, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt((t_reader + i)->coor.y, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt((t_reader + i)->coor.z, 7, cbuffer), f_out);
		fputc(',', f_out);
		fputs(gcvt((t_reader + i)->value, 7, cbuffer), f_out);
		fputc('\n', f_out);
	}

	fclose(f_out);
}







// time-resolved sampling function
void t_sampling_Ex(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point)
{
	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 0)); // current coordinate for Ex
	t_reader->value = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 0))); // value for Ex
}

void t_sampling_Ey(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point)
{
	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 0)); // current coordinate for Ey
	t_reader->value = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 0))); // value for Ey
}

void t_sampling_Ez(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point)
{
	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 1)); // current coordinate for Ez
	t_reader->value = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 1))); // value for Ez
}

void t_sampling_E(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point)
{
	float value1, value2, value3;

	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 0)); // current coordinate for E

	value1 = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 0))); // Ex
	value2 = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 0))); // Ey
	value3 = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 1))); // Ez

	t_reader->value = sqrtf(powf(value1, 2) + powf(value2, 2) + powf(value3, 2)); // value for E

}

void t_sampling_Hx(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point)
{
	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 1)); // current coordinate for Hx
	t_reader->value = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 1))); // value for Hx
}

void t_sampling_Hy(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point)
{
	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 1)); // current coordinate for Hy
	t_reader->value = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 1))); // value for Hy
}

void t_sampling_Hz(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point)
{
	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 1, 0)); // current coordinate for Hz
	t_reader->value = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 1, 0))); // value for Hz
}

void t_sampling_H(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point)
{
	float value1, value2, value3;

	t_reader->time = current_time; // current time
	t_reader->coor = det_coordinate_uniform(*g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 0, 0)); // current coordinate for H

	value1 = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 0, 1, 1))); // Hx
	value2 = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 0, 1))); // Hy
	value3 = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(pure2cal_index(current_point), 1, 1, 0))); // Hz

	t_reader->value = sqrtf(powf(value1, 2) + powf(value2, 2) + powf(value3, 2)); // value for H
}














// grid making function
void grid_maker_uniform(SETTINGS s_temp) // working
{
	unsigned char quit = 0; // key to escape nested loop (0 = loop again , 1 = escape)
	int i;
	int n_layers;
	char mat; // material value
	char mat_first_layer;
	LAYER_SETTINGS l_temp;
	SPATIAL_INDEX_C index_c;
	FILE *f;
	GRID_FILE_DECLARATIVES g_dec;
	int addr; // address reader variable
	char ambient_mat = 0; // 0 is ambient material value
	int last_addr; // save last address of grid in the file

	g_dec.grid_type = s_temp.grid_setting.g_type; // input grid type
	g_dec.grid_size_c = g_uniform_total(s_temp); // input grid size
	
	for (i = 0; i <= 149; i++) // input grid saparation
	{
		g_dec.g_saparation_i[i] = s_temp.grid_setting.a;
		g_dec.g_saparation_j[i] = s_temp.grid_setting.b;
		g_dec.g_saparation_k[i] = s_temp.grid_setting.c;
	}
	
	// grid file writing
	f = fopen("grid.dat", "wb");
	if (f == NULL)
	{
		perror("We could not make the file. Please check your disk.");
	}

	fwrite(&g_dec, sizeof(GRID_FILE_DECLARATIVES), 1, f);

	// make dummy field to write material number (char)
	last_addr = index_c2addr(g_dec, g_dec.grid_size_c);
	printf("\ngrid size : %d %d %d\n", g_dec.grid_size_c.ic, g_dec.grid_size_c.jc, g_dec.grid_size_c.kc);
	for (addr = 0; addr <= last_addr; addr++)
	{
		fwrite(&ambient_mat, sizeof(char), 1, f);
	}


	n_layers = count_layers(); // count number of layers
	
	mat_first_layer = layer_loader(1).mat; // save material number of first layer
		
	for (i = 1; i <= n_layers; i++) // repeat with number of layers
	{
		l_temp = layer_loader(i); // load ith layer settings




		switch (l_temp.o_type)
		{
			case 0: // ambient
			{

				for (addr = 0; addr <= last_addr; addr++)
				{
					if (g_ambient_uniform(g_dec, l_temp, addr2index_c(g_dec, addr)) == 1)
					{
						fseek(f, sizeof(GRID_FILE_DECLARATIVES) + addr, SEEK_SET); // move active point to addr

						if (l_temp.f_type != 0)
						{
							fwrite(&l_temp.mat, sizeof(char), 1, f); // if figure type is not negative, write down the material value
						}
						else
						{
							fwrite(&ambient_mat, sizeof(char), 1, f); // else, write down the ambient value 0
						}
						
					}
					
				}

			} break;



			case 1: // ellipsoid
			{
				for (addr = 0; addr <= last_addr; addr++)
				{
					if (g_ellipsoid_uniform(g_dec, l_temp, addr2index_c(g_dec, addr)) == 1)
					{
						fseek(f, sizeof(GRID_FILE_DECLARATIVES) + addr, SEEK_SET); // move active point to addr

						if (l_temp.f_type != 0)
						{
							fwrite(&l_temp.mat, sizeof(char), 1, f); // if figure type is not negative, write down the material value
						}
						else
						{
							fwrite(&ambient_mat, sizeof(char), 1, f); // else, write down the ambient value 0
						}

					}

				}

			} break;




			case 2: // elliptic cylinder
			{
				for (addr = 0; addr <= last_addr; addr++)
				{
					if (g_elliptic_cylinder_uniform(g_dec, l_temp, addr2index_c(g_dec, addr)) == 1)
					{
						fseek(f, sizeof(GRID_FILE_DECLARATIVES) + addr, SEEK_SET); // move active point to addr

						if (l_temp.f_type != 0)
						{
							fwrite(&l_temp.mat, sizeof(char), 1, f); // if figure type is not negative, write down the material value
						}
						else
						{
							fwrite(&ambient_mat, sizeof(char), 1, f); // else, write down the ambient value 0
						}

					}

				}

			} break;





			case 3: // faceted cylinder
			{
				for (addr = 0; addr <= last_addr; addr++)
				{
					if (g_faceted_cylinder_uniform(g_dec, l_temp, addr2index_c(g_dec, addr)) == 1)
					{
						fseek(f, sizeof(GRID_FILE_DECLARATIVES) + addr, SEEK_SET); // move active point to addr

						if (l_temp.f_type != 0)
						{
							fwrite(&l_temp.mat, sizeof(char), 1, f); // if figure type is not negative, write down the material value
						}
						else
						{
							fwrite(&ambient_mat, sizeof(char), 1, f); // else, write down the ambient value 0
						}

					}

				}


			} break;

			case 4: // rectangular parallelepiped
			{
				for (addr = 0; addr <= last_addr; addr++)
				{
					if (g_rectangular_parallelepiped_uniform(g_dec, l_temp, addr2index_c(g_dec, addr)) == 1)
					{
						fseek(f, sizeof(GRID_FILE_DECLARATIVES) + addr, SEEK_SET); // move active point to addr

						if (l_temp.f_type != 0)
						{
							fwrite(&l_temp.mat, sizeof(char), 1, f); // if figure type is not negative, write down the material value
						}
						else
						{
							fwrite(&ambient_mat, sizeof(char), 1, f); // else, write down the ambient value 0
						}

					}

				}

			} break;

			default: // no matched object type
			{
				printf("There is no such kind of object. l_temp.o_type = %d\n", l_temp.o_type);
				printf("Escape the grid formation sequence.\n");
				quit = 1;
			}
		}
		if (quit == 1) break;
	}



	fclose(f);
	return;
}



// 3D FDTD update equation function for Ex
void ExUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float delta_y;
	float delta_z;
	float var_Hz_part;
	float var_Hy_part;
	char n_mat;

	//load material number from grid field
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));

	//loss term ex) mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon);
	c1_loss = (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) - delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma)) / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma));
	c2_loss = 2 * delta_t / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma));


	var_Hz_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, -1, 0)));
	delta_y = s_temp->scales * (g_dec->g_saparation_j[(int)base_coordinate.j] + g_dec->g_saparation_j[(int)base_coordinate.j - 1]) / 2;
		
	var_Hy_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, -1)));
	delta_z = s_temp->scales * (g_dec->g_saparation_k[(int)base_coordinate.k] + g_dec->g_saparation_k[(int)base_coordinate.k - 1]) / 2;

	// calculation result
	*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) = 
		c1_loss * *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) + 
		c2_loss * (var_Hz_part/delta_y - var_Hy_part/delta_z);
}

// 3D FDTD update equation function for Ey
void EyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float delta_z;
	float delta_x;
	float var_Hx_part;
	float var_Hz_part;
	char n_mat;

	//load material number from grid field
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));
	
	//loss term ex) mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon);
	c1_loss = (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) - delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma)) / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma));
	c2_loss = 2 * delta_t / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma));


	var_Hx_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, -1)));
	delta_z = s_temp->scales * (g_dec->g_saparation_k[(int)base_coordinate.k] + g_dec->g_saparation_k[(int)base_coordinate.k - 1]) / 2;

	var_Hz_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, -1, 1, 0)));
	delta_x = s_temp->scales * (g_dec->g_saparation_i[(int)base_coordinate.i] + g_dec->g_saparation_i[(int)base_coordinate.i - 1]) / 2;
	

	// calculation result
	*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) =
		c1_loss * *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) +
		c2_loss * (var_Hx_part / delta_z - var_Hz_part / delta_x);
}

// 3D FDTD update equation function for Ez
void EzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float delta_x;
	float delta_y;
	float var_Hy_part;
	float var_Hx_part;
	char n_mat;

	//load material number from grid field
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));

	//loss term ex) mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon);
	c1_loss = (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) - delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma)) / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma));
	c2_loss = 2 * delta_t / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma));
	

	var_Hy_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, -1, 0, 1)));
	delta_x = s_temp->scales * (g_dec->g_saparation_i[(int)base_coordinate.i] + g_dec->g_saparation_i[(int)base_coordinate.i - 1]) / 2;

	var_Hx_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, -1, 1)));
	delta_y = s_temp->scales * (g_dec->g_saparation_j[(int)base_coordinate.j] + g_dec->g_saparation_j[(int)base_coordinate.j - 1]) / 2;

	// calculation result
	*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) =
		c1_loss * *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) +
		c2_loss * (var_Hy_part / delta_x - var_Hx_part / delta_y);
}


// 3D FDTD update equation function for Hx
void HxUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float delta_z;
	float delta_y;
	float var_Ey_part;
	float var_Ez_part;
	char n_mat;

	//load material number from grid field
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1)));

	//loss term ex) mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon);
	c1_loss = (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) - delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m)) / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m));
	c2_loss = 2 * delta_t / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m));


	var_Ey_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 2))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));
	delta_z = s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k];
	
	var_Ez_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 2, 1))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));
	delta_y = s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j];

	// calculation result
	*(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) =
		c1_loss * *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) +
		c2_loss * (var_Ey_part / delta_z - var_Ez_part / delta_y);

}

// 3D FDTD update equation function for Hy
void HyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float delta_x;
	float delta_z;
	float var_Ez_part;
	float var_Ex_part;
	char n_mat;

	//load material number from grid field
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1)));

	//loss term ex) mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon);
	c1_loss = (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) - delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m)) / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m));
	c2_loss = 2 * delta_t / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m));


	var_Ez_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 2, 0, 1))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));
	delta_x = s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i];

	var_Ex_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 2))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));
	delta_z = s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k];

	// calculation result
	*(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) =
		c1_loss * *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) +
		c2_loss * (var_Ez_part / delta_x - var_Ex_part / delta_z);
}

// 3D FDTD update equation function for Hz
void HzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float delta_y;
	float delta_x;
	float var_Ex_part;
	float var_Ey_part;
	char n_mat;

	//load material number from grid field
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0)));

	//loss term ex) mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon);
	c1_loss = (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) - delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m)) / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m));
	c2_loss = 2 * delta_t / (2 * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) + delta_t * mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Sigma_m));


	var_Ex_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 2, 0))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));
	delta_y = s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j];

	var_Ey_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 2, 1, 0))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));
	delta_x = s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i];

	// calculation result
	*(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) =
		c1_loss * *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) +
		c2_loss * (var_Ex_part / delta_y - var_Ey_part / delta_x);
}


// 3D FDTD update equation function of Ex for auxiliary field PML
void auxPML_ExUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *D_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);
	
	float c1_loss;
	float c2_loss;
	float c3_loss;
	float c4_loss;
	float c5_loss;

	float sigma_x = 0;
	float sigma_y = 0;
	float sigma_z = 0;
	float sigma_max;

	char n_mat;
	float var_Hz_part;
	float var_Hy_part;
	float delta_y;
	float delta_z;

	float new_D;
	
	// 1. load material number from grid field (finished) (you can copy after modyfying offset)
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));

	// 2. Edge determination and applying PML condition (finished) (you can just copy)
	// 1) x=max (the situation where current point is near x=min plain)
	if (edge_distinguish.big_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;
	
	}
	// 2) x=min
	if (edge_distinguish.small_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 3) y=max
	if (edge_distinguish.big_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 4) y=min
	if (edge_distinguish.small_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 5) z=max
	if (edge_distinguish.big_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 6) z=min
	if (edge_distinguish.small_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	
	// 3. loss term (you can copy this to Hx)
	c1_loss = (2 * s_temp->e0 - sigma_y * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c2_loss = (2 * s_temp->e0 * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c3_loss = (2 * s_temp->e0 - sigma_z * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c4_loss = (2 * s_temp->e0 + sigma_x * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c5_loss = (2 * s_temp->e0 - sigma_x * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);

	// 4. field difference (from normal update equation)
	var_Hz_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, -1, 0)));
	delta_y = s_temp->scales * (g_dec->g_saparation_j[(int)base_coordinate.j] + g_dec->g_saparation_j[(int)base_coordinate.j - 1]) / 2;

	var_Hy_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, -1)));
	delta_z = s_temp->scales * (g_dec->g_saparation_k[(int)base_coordinate.k] + g_dec->g_saparation_k[(int)base_coordinate.k - 1]) / 2;

	// 4. D field result
	new_D = c1_loss * *(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) + c2_loss * (var_Hz_part / delta_y - var_Hy_part / delta_z);
	
	// 5. E field result
	*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) = c3_loss * *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) + (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * c4_loss * new_D - (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * c5_loss * *(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));

	// 6. new D save
	*(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) = new_D;
	
}


// 3D FDTD update equation function of Ey for auxiliary field PML
void auxPML_EyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *D_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float c3_loss;
	float c4_loss;
	float c5_loss;

	float sigma_x = 0;
	float sigma_y = 0;
	float sigma_z = 0;
	float sigma_max;

	char n_mat;
	float delta_z;
	float delta_x;
	float var_Hx_part;
	float var_Hz_part;

	float new_D;

	// 1. load material number from grid field (finished) (you can copy after modyfying offset)
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));

	// 2. Edge determination and applying PML condition (finished) (you can just copy)
	// 1) x=max (the situation where current point is near x=min plain)
	if (edge_distinguish.big_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 2) x=min
	if (edge_distinguish.small_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 3) y=max
	if (edge_distinguish.big_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 4) y=min
	if (edge_distinguish.small_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 5) z=max
	if (edge_distinguish.big_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 6) z=min
	if (edge_distinguish.small_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 3. loss term (you can copy this to Hy)
	c1_loss = (2 * s_temp->e0 - sigma_z * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c2_loss = (2 * s_temp->e0 * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c3_loss = (2 * s_temp->e0 - sigma_x * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c4_loss = (2 * s_temp->e0 + sigma_y * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c5_loss = (2 * s_temp->e0 - sigma_y * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);

	// 4. field difference (from normal update equation)
	var_Hx_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, -1)));
	delta_z = s_temp->scales * (g_dec->g_saparation_k[(int)base_coordinate.k] + g_dec->g_saparation_k[(int)base_coordinate.k - 1]) / 2;

	var_Hz_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, -1, 1, 0)));
	delta_x = s_temp->scales * (g_dec->g_saparation_i[(int)base_coordinate.i] + g_dec->g_saparation_i[(int)base_coordinate.i - 1]) / 2;

	// 4. D field result
	new_D = c1_loss * *(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) + c2_loss * (var_Hx_part / delta_z - var_Hz_part / delta_x);

	// 5. E field result
	*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) = c3_loss * *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) + (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * c4_loss * new_D - (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * c5_loss * *(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));

	// 6. new D save
	*(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) = new_D;

}

// 3D FDTD update equation function of Ez for auxiliary field PML
void auxPML_EzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *D_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float c3_loss;
	float c4_loss;
	float c5_loss;

	float sigma_x = 0;
	float sigma_y = 0;
	float sigma_z = 0;
	float sigma_max;

	char n_mat;
	float delta_x;
	float delta_y;
	float var_Hy_part;
	float var_Hx_part;

	float new_D;

	// 1. load material number from grid field (finished) (you can copy after modyfying offset)
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));

	// 2. Edge determination and applying PML condition (finished) (you can just copy)
	// 1) x=max (the situation where current point is near x=min plain)
	if (edge_distinguish.big_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 2) x=min
	if (edge_distinguish.small_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 3) y=max
	if (edge_distinguish.big_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 4) y=min
	if (edge_distinguish.small_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 5) z=max
	if (edge_distinguish.big_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 6) z=min
	if (edge_distinguish.small_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 3. loss term (you can copy this to Hz)
	c1_loss = (2 * s_temp->e0 - sigma_x * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c2_loss = (2 * s_temp->e0 * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c3_loss = (2 * s_temp->e0 - sigma_y * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c4_loss = (2 * s_temp->e0 + sigma_z * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c5_loss = (2 * s_temp->e0 - sigma_z * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);

	// 4. field difference (from normal update equation)
	var_Hy_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, -1, 0, 1)));
	delta_x = s_temp->scales * (g_dec->g_saparation_i[(int)base_coordinate.i] + g_dec->g_saparation_i[(int)base_coordinate.i - 1]) / 2;

	var_Hx_part = *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) - *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, -1, 1)));
	delta_y = s_temp->scales * (g_dec->g_saparation_j[(int)base_coordinate.j] + g_dec->g_saparation_j[(int)base_coordinate.j - 1]) / 2;

	// 4. D field result
	new_D = c1_loss * *(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) + c2_loss * (var_Hy_part / delta_x - var_Hx_part / delta_y);

	// 5. E field result
	*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) = c3_loss * *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) + (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * c4_loss * new_D - (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * c5_loss * *(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));

	// 6. new D save
	*(D_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) = new_D;

}

// 3D FDTD update equation function of Hx for auxiliary field PML
void auxPML_HxUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *B_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float c3_loss;
	float c4_loss;
	float c5_loss;

	float sigma_x = 0;
	float sigma_y = 0;
	float sigma_z = 0;
	float sigma_max;

	char n_mat;
	float delta_z;
	float delta_y;
	float var_Ey_part;
	float var_Ez_part;

	float new_B;

	// 1. load material number from grid field (finished) (you can copy after modyfying offset)
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1)));

	// 2. Edge determination and applying PML condition (finished) (you can just copy)
	// 1) x=max (the situation where current point is near x=min plain)
	if (edge_distinguish.big_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 2) x=min
	if (edge_distinguish.small_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 3) y=max
	if (edge_distinguish.big_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 4) y=min
	if (edge_distinguish.small_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 5) z=max
	if (edge_distinguish.big_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 6) z=min
	if (edge_distinguish.small_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 3. loss term (you can copy this to Hx)
	c1_loss = (2 * s_temp->e0 - sigma_y * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c2_loss = (2 * s_temp->e0 * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c3_loss = (2 * s_temp->e0 - sigma_z * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c4_loss = (2 * s_temp->e0 + sigma_x * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c5_loss = (2 * s_temp->e0 - sigma_x * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);

	// 4. field difference (from normal update equation)
	var_Ey_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 2))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));
	delta_z = s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k];

	var_Ez_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 2, 1))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));
	delta_y = s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j];

	// 4. B field result
	new_B = c1_loss * *(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) + c2_loss * (var_Ey_part / delta_z - var_Ez_part / delta_y);

	// 5. H field result
	*(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) = c3_loss * *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) + (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu)) * c4_loss * new_B - (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu)) * c5_loss * *(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1)));

	// 6. new D save
	*(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) = new_B;

}

// 3D FDTD update equation function of Hy for auxiliary field PML
void auxPML_HyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *B_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float c3_loss;
	float c4_loss;
	float c5_loss;

	float sigma_x = 0;
	float sigma_y = 0;
	float sigma_z = 0;
	float sigma_max;

	char n_mat;
	float delta_x;
	float delta_z;
	float var_Ez_part;
	float var_Ex_part;

	float new_B;

	// 1. load material number from grid field (finished) (you can copy after modyfying offset)
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1)));

	// 2. Edge determination and applying PML condition (finished) (you can just copy)
	// 1) x=max (the situation where current point is near x=min plain)
	if (edge_distinguish.big_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 2) x=min
	if (edge_distinguish.small_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 3) y=max
	if (edge_distinguish.big_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 4) y=min
	if (edge_distinguish.small_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 5) z=max
	if (edge_distinguish.big_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 6) z=min
	if (edge_distinguish.small_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 3. loss term (you can copy this to Hy)
	c1_loss = (2 * s_temp->e0 - sigma_z * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c2_loss = (2 * s_temp->e0 * delta_t) / (2 * s_temp->e0 + sigma_z * delta_t);
	c3_loss = (2 * s_temp->e0 - sigma_x * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c4_loss = (2 * s_temp->e0 + sigma_y * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c5_loss = (2 * s_temp->e0 - sigma_y * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);

	// 4. field difference (from normal update equation)
	var_Ez_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 2, 0, 1))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1)));
	delta_x = s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i];

	var_Ex_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 2))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));
	delta_z = s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k];

	// 4. B field result
	new_B = c1_loss * *(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) + c2_loss * (var_Ez_part / delta_x - var_Ex_part / delta_z);

	// 5. H field result
	*(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) = c3_loss * *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) + (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu)) * c4_loss * new_B - (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu)) * c5_loss * *(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1)));

	// 6. new D save
	*(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) = new_B;

}

// 3D FDTD update equation function of Hz for auxiliary field PML
void auxPML_HzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *B_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);

	float c1_loss;
	float c2_loss;
	float c3_loss;
	float c4_loss;
	float c5_loss;

	float sigma_x = 0;
	float sigma_y = 0;
	float sigma_z = 0;
	float sigma_max;

	char n_mat;
	float delta_y;
	float delta_x;
	float var_Ex_part;
	float var_Ey_part;

	float new_B;

	// 1. load material number from grid field (finished) (you can copy after modyfying offset)
	n_mat = *(g_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0)));

	// 2. Edge determination and applying PML condition (finished) (you can just copy)
	// 1) x=max (the situation where current point is near x=min plain)
	if (edge_distinguish.big_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 2) x=min
	if (edge_distinguish.small_ic)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i]);
		sigma_x = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_ic) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 3) y=max
	if (edge_distinguish.big_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}
	// 4) y=min
	if (edge_distinguish.small_jc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j]);
		sigma_y = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_jc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 5) z=max
	if (edge_distinguish.big_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).big_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 6) z=min
	if (edge_distinguish.small_kc)
	{
		sigma_max = -(PML_grading_order + 1) * logf(PML_reflection_factor) / (2 * sqrtf(mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu) / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Epsilon)) * Thickness_of_PML_pure_index * s_temp->scales * g_dec->g_saparation_k[(int)base_coordinate.k]);
		sigma_z = powf(0.5*(Thickness_of_PML_c_index + Non_calculation_edge - edge_offset(det_near_index_c_uniform(*g_dec, s_temp->f_size_1), det_near_index_c_uniform(*g_dec, s_temp->f_size_2), base_coordinate_c).small_kc) / Thickness_of_PML_pure_index, PML_grading_order) * sigma_max;

	}

	// 3. loss term (you can copy this to Hz)
	c1_loss = (2 * s_temp->e0 - sigma_x * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c2_loss = (2 * s_temp->e0 * delta_t) / (2 * s_temp->e0 + sigma_x * delta_t);
	c3_loss = (2 * s_temp->e0 - sigma_y * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c4_loss = (2 * s_temp->e0 + sigma_z * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);
	c5_loss = (2 * s_temp->e0 - sigma_z * delta_t) / (2 * s_temp->e0 + sigma_y * delta_t);

	// 4. field difference (from normal update equation)
	var_Ex_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 2, 0))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0)));
	delta_y = s_temp->scales * g_dec->g_saparation_j[(int)base_coordinate.j];

	var_Ey_part = *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 2, 1, 0))) - *(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0)));
	delta_x = s_temp->scales * g_dec->g_saparation_i[(int)base_coordinate.i];

	// 4. B field result
	new_B = c1_loss * *(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) + c2_loss * (var_Ex_part / delta_y - var_Ey_part / delta_x);

	// 5. H field result
	*(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) = c3_loss * *(H_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) + (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu)) * c4_loss * new_B - (1 / mat_const_loader(nm_reader, n_sampling_mat_data, n_mat, wavelength_number_loader(nm_reader, n_sampling_mat_data, wavelength), Mu)) * c5_loss * *(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0)));

	// 6. new D save
	*(B_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) = new_B;

}



// test sine Ex field point source
void internal_source_input(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, float *E_reader, float wavelength, float delta_t, float current_t_step ,SPATIAL_INDEX base_coordinate)
{
	SPATIAL_INDEX_C base_coordinate_c = pure2cal_index(base_coordinate);
	
	switch (s_temp->inter_wave_polarization)
	{
	case 1: // ExWave
		*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 0))) += (1E-20)*sinf(2 * Pi * s_temp->c0 * delta_t * current_t_step / (wavelength * s_temp->scalew));
		break;

	case 2: // EyWave
		*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 0))) += (1E-20)*sinf(2 * Pi * s_temp->c0 * delta_t * current_t_step / (wavelength * s_temp->scalew));
		break;

	case 3: // EzWave
		*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 0, 1))) += (1E-20)*sinf(2 * Pi * s_temp->c0 * delta_t * current_t_step / (wavelength * s_temp->scalew));
		break;

	case 4: // HxWave
		*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 0, 1, 1))) += (1E-20)*sinf(2 * Pi * s_temp->c0 * delta_t * current_t_step / (wavelength * s_temp->scalew));
		break;

	case 5: // HyWave
		*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 0, 1))) += (1E-20)*sinf(2 * Pi * s_temp->c0 * delta_t * current_t_step / (wavelength * s_temp->scalew));
		break;

	case 6: // HzWave
		*(E_reader + index_c2addr_fast(g_dec, index_c_coordinate_offset(base_coordinate_c, 1, 1, 0))) += (1E-20)*sinf(2 * Pi * s_temp->c0 * delta_t * current_t_step / (wavelength * s_temp->scalew));
		break;

	case 7: // ExPulse
		break;

	default:
		break;

	}
	
}


// This is just directional plane wave. This is not the Ex or Ey or Hx wave.
float TFSF_source_value(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, float wavelength, float delta_t, float current_t_step, SPATIAL_INDEX_C accurate_coordinate)
{
	CARTESIAN temp_coor = det_coordinate_uniform(*g_dec, accurate_coordinate);
	
	switch (s_temp->TF_SF_i_wave_propa_direction)
	{
	case 1: // +x direction
		return (1E-20) * sinf(2 * Pi * (temp_coor.x * s_temp->scales - s_temp->c0 * current_t_step * delta_t) / (wavelength * s_temp->scalew));
		break;

	case 2: // -x direction
		return (1E-20) * sinf(2 * Pi * (temp_coor.x * s_temp->scales + s_temp->c0 * current_t_step * delta_t) / (wavelength * s_temp->scalew));
		break;

	case 3: // +y direction
		return (1E-20) * sinf(2 * Pi * (temp_coor.y * s_temp->scales - s_temp->c0 * current_t_step * delta_t) / (wavelength * s_temp->scalew));
		break;

	case 4: // -y direction
		return (1E-20) * sinf(2 * Pi * (temp_coor.y * s_temp->scales + s_temp->c0 * current_t_step * delta_t) / (wavelength * s_temp->scalew));
		break;

	case 5: // +z direction
		return (1E-20) * sinf(2 * Pi * (temp_coor.z * s_temp->scales - s_temp->c0 * current_t_step * delta_t) / (wavelength * s_temp->scalew));
		break;

	case 6: // -z direction
		return (1E-20) * sinf(2 * Pi * (temp_coor.z * s_temp->scales + s_temp->c0 * current_t_step * delta_t) / (wavelength * s_temp->scalew));
		break;

	default:
		return 0;
		break;
	}
}












