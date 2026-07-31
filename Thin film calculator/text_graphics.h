#pragma once
#define Y_SPLIT_TEXT_GRAPH 140

// print text point
void print_text_point(const char *ch, float x_current, float y_min, float y_max, float y_current);

// print axis
void print_text_axis_lower(const char *ch, float y_min, float y_max, float n_split, const char *y_axis_comment);

// print axis without number
void print_text_axis_upper(const char *ch, float n_split, const char *x_axis_comment);

// mode function for float type
float text_graph_mode_float(float a, float b);