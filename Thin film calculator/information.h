#pragma once

//structure visualization
void print_structure(void);

//MACRO SETTING visualization
void print_current_MACRO_SETTING(void);

// print material settings from material file
void print_material_settings(void);

// print layer information (linked list)
void layer_print(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], int ambient, int substrate, LINKED_LIST *p_init);

// print general layers
void layer_print_gerneral(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], LINKED_LIST *p_init, const char *description);

// print thickness settings, pages means current page (15 layers per page), upper_bar : 1 = print upper bar only, 0 = print layer info only, return value 0 = fail to print, 1 = found ambient layer, 2 = normal situation
int print_thickness_setting(float thickness_set[MAXIMUM_NUMBER_OF_LAYERS], MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], OPTICAL_STRUCTURE *o_structure, int pages, int upper_bar, float unit, const char *unit_char);