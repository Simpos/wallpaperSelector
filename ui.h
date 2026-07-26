#ifndef UI_H
#define UI_H

#include "configParser.h"
#include "image_manager.h"


typedef struct {
  size_t begin;
  size_t end;
  size_t current_index_view;
} View;


void draw_img_list(ImageObjList img_list, View *v, Config *cfg);
void update_current_element(ImageObjList *img, int *current_index, int new_index);

#endif

