#pragma once

#define WAVELENGTH_SEPARATION 10.0e-9f
#define _UNIT 1e-9f
#define SEPARATION_ORIGIN 0.0f
#define MAXIMUM_NUMBER_OF_MATERIALS 30
#define MAXIMUM_NUMBER_OF_LAYERS 300
#define MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING 3000
#define MATERIAL_NUMBER_DIGITS 3
#define REFLECTED_WAVE_PENETRATION_INTENSITY 1e-6
#define TRANSMITTED_WAVE_PENETRATION_INTENSITY 1e-6
#define MAXIMUM_NUMBER_OF_RESULTS 30

#define SETTINGS_FILE_NAME "settings.dat"
#define MATERIAL_FILE_NAME "material.dat"
#define STRUCTURE_FILE_NAME "structure.dat"
#define WEIGHT_FUNCTION_FILE_NAME "weight_function.csv"

typedef struct settings {

} SETTINGS;

typedef struct material_data_info {
	char activation;
	float range_1;
	float range_2;
	int n_sampling;
	char comment[30];
} MATERIAL_DATA_INFO;

typedef struct lnkp {
	float lambda;
	float n;
	float k;
	int prog;
} LNKP;

typedef struct optical_structure {
	int m_layers;
	int cn_layers;
	int ambient;
	int substrate;
	int layer[MAXIMUM_NUMBER_OF_LAYERS];
} OPTICAL_STRUCTURE;



