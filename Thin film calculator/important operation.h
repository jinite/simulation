#pragma once

#define TE_Polarization 1
#define TM_Polarization 2







// load csv file with a1_file_name
int csv_data_loader(LNKP A1_data_list[], char *a1_file_name);

// linear interpolation. input : a2_csv_raw_data/ output : a2_csv_sampled_data
int data_list_linear_interpolation(LNKP A1_csv_raw_data[], LNKP A1_csv_sampled_data[]);

// mode function for float type
float mode_float(float a, float b);

// re-align data list quick sorting (ascending order)
void quick_sorting(LNKP d_list[]);

// save material data set
void save_material(int n_sampling, char comment[], LNKP A1_csv_sampled_data[], int material_number);

// load material data set (defined by malloc)
int load_material(int material_number, LNKP **A1_csv_sampled_data);

// n+ki to n-ki
int transform_nk(LNKP **A1_csv_sampled_data);


// delete material data set (malloc->free)
void delete_all_loaded_material(LNKP *A1_csv_sampled_data[]);


// load material information into array
int load_material_info(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS]);

// load structure information
int load_layer_structure(OPTICAL_STRUCTURE *o_structure);

// save structure information
int save_layer_structure(OPTICAL_STRUCTURE *o_structure);

// wavelength indexer, separation origin == 0
int wavelength_indexer(float current_wavelength);

// wavelength decoder
float wavelength_decoder(int current_index);

// generate full interface matrix (wave transfer matrix)
void *generate_full_interface_matrix_M(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], OPTICAL_STRUCTURE o_structure, LNKP *ptr_A1_csv_sampled_data[MAXIMUM_NUMBER_OF_MATERIALS], float inc_angle_radian_in_ambient, int TE_TM_mode);

// generate full propagation matrix (wave transfer matrix)
void *generate_full_propagation_matrix_M(void *full_interface_info_M, float thickness_set[MAXIMUM_NUMBER_OF_LAYERS]);

// thickness initialize with file
void thickness_initialize(float thickness_set[MAXIMUM_NUMBER_OF_LAYERS]);

// thickness initialize with file
void thickness_save(float thickness_set[MAXIMUM_NUMBER_OF_LAYERS]);

// weight function load from the csv file using header of interface data set : 0 failed, 1 success
int weight_function_load(void *wv_interface_M, void **weight_function);

// auto-setter of thickness combination in accordance with loop_counter
int thickness_auto_setter(int layer_index[MAXIMUM_NUMBER_OF_LAYERS], float minimum_thickness[MAXIMUM_NUMBER_OF_LAYERS], int n_m_repeat[MAXIMUM_NUMBER_OF_LAYERS], float increment[MAXIMUM_NUMBER_OF_LAYERS], float thickness_set[MAXIMUM_NUMBER_OF_LAYERS], int n_var_th, unsigned long long int loop_counter);

// save results in CSV
void save_results(OPTICAL_STRUCTURE *o_structure, MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], void *result_list[MAXIMUM_NUMBER_OF_RESULTS]);


//-----------------------------------------------------inline functions--------------------------------------------
