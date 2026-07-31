#pragma once


// i means side of original incident light, and t means side of final transmitted light
typedef struct r_and_t {
	FLOAT_COMPLEX r_it;
	FLOAT_COMPLEX r_ti;
	FLOAT_COMPLEX t_it;
	FLOAT_COMPLEX t_ti;
} R_AND_T;

// Snell's law (result is not angle but sine)
FLOAT_COMPLEX transmitted_sine(FLOAT_COMPLEX inc_sine, FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk);


// transform sine into cosine, result_mode -> 1 : first and fourth quadrant, 2: second and third quadrant
FLOAT_COMPLEX fc_angle_sine2cosine(FLOAT_COMPLEX sine_value, int result_mode);


// Fresnel's equation : TE polarization, r
FLOAT_COMPLEX TE_wave_r(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value);


// Fresnel's equation : TM polarization, r
FLOAT_COMPLEX TM_wave_r(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value);


// Fresnel's equation : TE polarization, t
FLOAT_COMPLEX TE_wave_t(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value);


// Fresnel's equation : TM polarization, t
FLOAT_COMPLEX TM_wave_t(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value);




// 2by2 matrix only permitted, wave transfer matrix -> scattering matrix
// wvf2sct_S() is completely the same function with sct2wvf_M(). The difference is only function name.
int wvf2sct_S(void *fc_matrix_M_in, void *fc_matrix_S_out);

// 2by2 matrix only permitted, scattering matrix -> wave transfer matrix
// wvf2sct_S() is completely the same function with sct2wvf_M(). The difference is only function name.
int sct2wvf_M(void *fc_matrix_S_in, void *fc_matrix_M_out);

// 2by2 matrix only permitted, scattering matrix -> wave transfer matrix or wave transfer matrix -> scattering matrix
void SM_transform_22(FCMATRIX_22 *fc_matrix_in, FCMATRIX_22 *fc_matrix_out);

// wave propagation wave transfer matrix in homogeneous medium (unit a is equvalent to unit b)
int wv_propa_M(FLOAT_COMPLEX fc_nk, FLOAT_COMPLEX cosine_value, float thickness_unit_a, float wavelength_unit_b, void *fc_matrix_M_out);

// interface phenomena wave scattering matrix
int interface_M(R_AND_T *interface_info, void *fc_matrix_M_out);


// effective refractive index (guest_fraction 0 ~ 1) (approximation_type 1 Br, 2 MG, 3 LL) (nk define -> input and result value is n-ki)
int effective_nk(FLOAT_COMPLEX *host_nk, FLOAT_COMPLEX *guest_nk, float guest_fraction, int approximation_type, FLOAT_COMPLEX *result_nk);
