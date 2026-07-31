#pragma once


typedef struct float_complex {
	float re;
	float im;
} FLOAT_COMPLEX;

// This will not used for making matrix field. this is for matrix accessiblity enhancement without using pointer
// For example, "void *fc_matrix", defined as 2*2 matrix, will be accessible using "FCMATRIX_22 *ptr = (FCMATRIX_22 *)((int*)fc_matrix + 2)"
typedef struct fcmatrix_22 {
	FLOAT_COMPLEX a;
	FLOAT_COMPLEX b;
	FLOAT_COMPLEX c;
	FLOAT_COMPLEX d;
}FCMATRIX_22;




//------------------------------BASIC OPERATION FOR COMPLEX NUMBER---------------------------

// make complex number a + bi
FLOAT_COMPLEX fc_gen(float re, float im);

// add complex number x1 + x2
FLOAT_COMPLEX fc_sum(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2);

// subtract complex number x1 - x2
FLOAT_COMPLEX fc_sub(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2);

// product complex number = x1 * x2
FLOAT_COMPLEX fc_product(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2);

// divide complex number = x1/x2
FLOAT_COMPLEX fc_divide(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2);

// determine modulus of complex number
float fc_modulus(FLOAT_COMPLEX x);

// determine principal argument (angle range : -Pi ~ Pi)
float fc_principal_argument(FLOAT_COMPLEX x, float accuracy);

// transform general angle into princpal range (-Pi ~ Pi)
float principal_range_radian(float angle);

// square root = sqrt(x), result_mode -> 1 : first and fourth quadrant, 2: second and third quadrant
FLOAT_COMPLEX fc_sqrt(FLOAT_COMPLEX x, int result_mode);

// exp(x)
FLOAT_COMPLEX fc_exp(FLOAT_COMPLEX x);


//------------------------------MATRIX OPERATION FOR COMPLEX NUMBER---------------------------

// ----------------------------------------------MATRIX FIELD GENERATION

// float complex number matrix generator
void *fc_matrix_generation(int rows, int columns);

// float complex number matrix value input
void fcm_value_input(void *fc_matrix, int rows, int columns, FLOAT_COMPLEX value);

// float complex number matrix loader
FLOAT_COMPLEX fcm_value_loader(void *fc_matrix, int rows, int columns);

// matrix loader 2by2
FCMATRIX_22 *fcm_loader_22(void *fc_matrix);

// total rows load
int fcm_total_row_loader(void *fc_matrix);

// total columns load
int fcm_total_column_loader(void *fc_matrix);

// determine the starting position of matrix data
FLOAT_COMPLEX *fcm_starting_ptr(void *fc_matrix);

// delete_matrix
void fc_matrix_delete(void *fc_matrix);





// ----------------------------------------------BASIC OPERATION

// float complex number matrix sum (*fc_matrix1 + *fc_matrix2)
void fcm_sum(void *fc_matrix1, void *fc_matrix2, void *fc_result, int rows_init, int columns_init);

// float complex number matrix subtract (*fc_matrix1 - *fc_matrix2)
void fcm_sub(void *fc_matrix1, void *fc_matrix2, void *fc_result, int rows_init, int columns_init);

// float complex number matrix product
int fcm_product(void *fc_matrix1, void *fc_matrix2, void *fc_result);

// float complex number matrix product (2by2 matrix)
FCMATRIX_22 fcm_product_22(FCMATRIX_22 *fc_matrix1, FCMATRIX_22 *fc_matrix2);