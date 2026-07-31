#pragma once
#include <direct.h>

#define LENGTH_filename 50
#define column_for_xaxis 1
#define LENGTH_DATA_COLUMN 500
#define Thickness_of_PML_pure_index 10
#define Thickness_of_PML_c_index 20
#define PML_grading_order 3
#define PML_reflection_factor 0.000001
#define Non_calculation_edge 1 // choose value always more than one
#define DERECTORY_materials "materials"
#define MATERIAL_SETTING "material_settings.dat"
#define MATERIAL_CONSTANT_RECONST "material_reconst.dat"
#define SETTINGS_FILE "settings.dat"
#define GRID_FILE "grid.dat"
#define LAYER_SETTING_FILE "layer_settings.dat"

// general data type
typedef struct tuple_2_ff {
	float x1;
	float x2;
} TUPLE_2_FF;

typedef struct tuple_2_ffE {
	TUPLE_2_FF data;
	char tester; // error tester. if error occur, EOF will be returned
} TUPLE_2_FFE;

typedef struct tuple_3_fff {
	float x1;
	float x2;
	float x3;
} TUPLE_3_FFF;

typedef struct tuple_4_ffffe {
	float x1;
	float x2;
	float x3;
	float x4;
	char tester; // error tester. if error occur, EOF will be returned
} TUPLE_4_FFFFE;

typedef struct tuple_4_ifif {
	int i1;
	float f1;
	int i2;
	float f2;
} TUPLE_4_IFIF;




// i is pure i. -> 1, 1+1/2, 2, 2+1/2
// ic is calculation i -> 1, 2, 3, 4
// i == (ic+1)/2
// ic == 2i-1

typedef struct spatial_index_c {
	int ic;
	int jc;
	int kc;
} SPATIAL_INDEX_C;

typedef struct spatial_index {
	float i;
	float j;
	float k;
} SPATIAL_INDEX;

typedef struct grid_file_declaratives {
	char grid_type;
	SPATIAL_INDEX_C grid_size_c;
	float g_saparation_i[150];
	float g_saparation_j[150];
	float g_saparation_k[150];

} GRID_FILE_DECLARATIVES;


typedef struct edge_6_BBBBBB {
	char big_ic;
	char small_ic;
	char big_jc;
	char small_jc;
	char big_kc;
	char small_kc;
} EDGE_6_BBBBBB;

// program setting structure
typedef struct cartesian {
	float x;
	float y;
	float z;
} CARTESIAN;

// struct variable for time resolved sampling
typedef struct t_sampling {
	float time;
	CARTESIAN coor;
	float value;
} T_SAMPLING;



typedef struct gridset {
	char g_type;
	float a;
	float b;
	float c;
} GRIDSET;

typedef struct settings {
	float c0;
	float u0;
	float e0;

	float scalew;
	float wv_range_1;
	float wv_range_2;
	float wv_interval;
	float wv_1;
	float wv_2;
	float wv_3;

	float scales;
	CARTESIAN f_size_1;
	CARTESIAN f_size_2;
	GRIDSET grid_setting;

	int source_type;
	SPATIAL_INDEX internal_sc_range_1;
	SPATIAL_INDEX internal_sc_range_2;
	int inter_wave_polarization;

	SPATIAL_INDEX TF_range_1;
	SPATIAL_INDEX TF_range_2;
	SPATIAL_INDEX SF_range_1;
	SPATIAL_INDEX SF_range_2;

	int TF_SF_i_wave_polarization;
	int TF_SF_i_wave_propa_direction;

	int sample_method;
	int t_steps;
	SPATIAL_INDEX sampling_plane_1;
	SPATIAL_INDEX sampling_plane_2;

} SETTINGS;

typedef struct layer_settings {
	char o_type; // layer type (0 = ambient, 1 = ellipsoid, 2 = elliptic cylinder, 3 = faceted cylinder, 4 = rectangular parallelepiped)
	char f_type; // figure type (negative = 0, positive = 1)
	char mat; // material number
	float a;
	float b;
	float c;
	float prty[6][2]; // additional properties
	CARTESIAN offset;
	char memo[30]; // layer memo
} LAYER_SETTINGS;


SETTINGS initialize_settings(void);
SETTINGS setting_loader(void);
void setting_saver(SETTINGS);
void print_setting_struct(SETTINGS);

LAYER_SETTINGS layer_loader(char);
int count_layers(void);
void print_layer_info(void);

// proto type function of each feature of data processing
void print_source_type(void);

// proto type function of each feature of data processing
void print_sampling_method(void);

// access to file in directory
FILE *fopen_directory(const char directory[], const char file[], const char mode[]);



