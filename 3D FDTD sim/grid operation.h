// This defines various grid operations

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

// 'g' means grid operation


// auxiliary function for grid making
SPATIAL_INDEX cal2pure_index(SPATIAL_INDEX_C);
SPATIAL_INDEX_C pure2cal_index(SPATIAL_INDEX);

// function for uniform grid
SPATIAL_INDEX_C g_uniform_total(SETTINGS); // the function which can calculate total number of grid points for uniform grid
CARTESIAN det_coordinate_uniform(GRID_FILE_DECLARATIVES, SPATIAL_INDEX_C);

// determine the nearest and smaller index_c from coordinate
SPATIAL_INDEX_C det_near_index_c_uniform(GRID_FILE_DECLARATIVES g_dec, CARTESIAN coord);

// determine the region. 1 is TRUE, 0 is FALSE
char region_determinant(SPATIAL_INDEX_C region_start, SPATIAL_INDEX_C region_end, SPATIAL_INDEX_C point);

// determine the region for pure index. 1 is TRUE, 0 is FALSE
char region_determinant_pure(SPATIAL_INDEX region_start, SPATIAL_INDEX region_end, SPATIAL_INDEX point);

// determine the edge region with distance_index_c distance from the edge
EDGE_6_BBBBBB inside_edge_determinant(SPATIAL_INDEX_C region_start, SPATIAL_INDEX_C region_end, SPATIAL_INDEX_C point, int distance_index_c);

// calculate distance between edge and current point (on the edge, value is 0)
EDGE_6_BBBBBB edge_offset(SPATIAL_INDEX_C region_start, SPATIAL_INDEX_C region_end, SPATIAL_INDEX_C point);


char g_source_checker_uniform(GRID_FILE_DECLARATIVES, SETTINGS, SPATIAL_INDEX_C);
char g_total_field_checker_uniform(GRID_FILE_DECLARATIVES, SETTINGS, SPATIAL_INDEX_C);
char g_scat_field_checker_uniform(GRID_FILE_DECLARATIVES, SETTINGS, SPATIAL_INDEX_C);
char g_material_field_checker_uniform(GRID_FILE_DECLARATIVES, LAYER_SETTINGS, SPATIAL_INDEX_C);
void g_layer_accumulator_uniform(GRID_FILE_DECLARATIVES, SPATIAL_INDEX_C);


char g_ambient_uniform(GRID_FILE_DECLARATIVES, LAYER_SETTINGS, SPATIAL_INDEX_C);
char g_ellipsoid_uniform(GRID_FILE_DECLARATIVES, LAYER_SETTINGS, SPATIAL_INDEX_C);
char g_elliptic_cylinder_uniform(GRID_FILE_DECLARATIVES, LAYER_SETTINGS, SPATIAL_INDEX_C);

char counter_clockwise_region(float x1, float y1, float x2, float y2, float x, float y);// counter clockwise region (left side of arrow direction is TRUE, and right side of arrow direction is FALSE) for faceted cylinder
char g_faceted_cylinder_uniform(GRID_FILE_DECLARATIVES, LAYER_SETTINGS, SPATIAL_INDEX_C);

char g_rectangular_parallelepiped_uniform(GRID_FILE_DECLARATIVES, LAYER_SETTINGS, SPATIAL_INDEX_C);


SPATIAL_INDEX_C addr2index_c(GRID_FILE_DECLARATIVES, int);

// fast module address to index_c -> address starts from 0
SPATIAL_INDEX_C addr2index_c_fast(GRID_FILE_DECLARATIVES *g_dec, int addr);

int index_c2addr(GRID_FILE_DECLARATIVES, SPATIAL_INDEX_C);

// fast module index_c to address -> address starts from 0
int index_c2addr_fast(GRID_FILE_DECLARATIVES *g_dec, SPATIAL_INDEX_C index_c);

// coordinate offset (you can get new coordinate shifted to offset)
SPATIAL_INDEX_C index_c_coordinate_offset(SPATIAL_INDEX_C base, int ic_offset, int jc_offset, int kc_offset);


// function for transformation of material field into CSV file to visulization
void g2csv(void);

// time-resolved field export with csv
void t_field_saver(T_SAMPLING *t_reader, int size_of_t_reader, float wavelength);


// field export with csv (space resolved result)
void field2csv(GRID_FILE_DECLARATIVES *g_dec, SPATIAL_INDEX_C field_start, SPATIAL_INDEX_C field_end, float *E_reader, float *H_reader, int answer_s_field, float wavelength);

// time-resolved sampling function
void t_sampling_Ex(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_Ey(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_Ez(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_E(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *E_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_Hx(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_Hy(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_Hz(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point);
void t_sampling_H(GRID_FILE_DECLARATIVES *g_dec, T_SAMPLING *t_reader, float *H_reader, float current_time, SPATIAL_INDEX current_point);


// making function
void grid_maker_uniform(SETTINGS); // making function for uniform grids



// 3D FDTD update equation function for Ex
void ExUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function for Ey
void EyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function for Ez
void EzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function for Hx
void HxUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function for Hy
void HyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function for Hz
void HzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, SPATIAL_INDEX base_coordinate);



// test sine source for Ex field
void internal_source_input(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, float *E_reader, float wavelength, float delta_t, float current_t_step, SPATIAL_INDEX base_coordinate);

// This is just directional plane wave. This is not the Ex or Ey or Hx wave.
float TFSF_source_value(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, float wavelength, float delta_t, float current_t_step, SPATIAL_INDEX_C accurate_coordinate);



// 3D FDTD update equation function of Ex for auxiliary field PML
void auxPML_ExUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *D_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function of Ey for auxiliary field PML
void auxPML_EyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *D_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function of Ez for auxiliary field PML
void auxPML_EzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *D_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function of Hx for auxiliary field PML
void auxPML_HxUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *B_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function of Hy for auxiliary field PML
void auxPML_HyUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *B_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate);

// 3D FDTD update equation function of Hz for auxiliary field PML
void auxPML_HzUpdate(SETTINGS *s_temp, GRID_FILE_DECLARATIVES *g_dec, char *g_reader, float *E_reader, float *H_reader, float *B_reader, float *nm_reader, int n_sampling_mat_data, float wavelength, float delta_t, EDGE_6_BBBBBB edge_distinguish, SPATIAL_INDEX base_coordinate);



