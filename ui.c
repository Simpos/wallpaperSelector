#include "ui.h"

static void draw_img_obj(ImageObj *img, int y, Config *cfg) {
  if (img->hovered) {
    DrawRectangle(0, y, cfg->WINDOW_W, cfg->IMG_H , GetColor(cfg->BG_HOVER_COLOR));
  }
  
  float scale = (float)cfg->IMG_W / (float)img->texture.width; 
  
  Vector2 position = { 0.0f, (float)y };
  DrawTextureEx(img->texture, position, 0.0f, scale, WHITE);
  
  DrawText(img->file_path, cfg->IMG_W + cfg->TEXT_X_OFFSET, y + cfg->IMG_H / 2 - 5, cfg->FONT_SIZE, GetColor(cfg->FG_COLOR));
}

void draw_img_list(ImageObjList img_list, View *v, Config *cfg) {
  for (size_t i = v->begin; i < v->end; ++i) {
    draw_img_obj(&img_list.list[i], (i - v->begin) * cfg->IMG_H, cfg);
  }
}

void update_current_element(ImageObjList *img, int *current_index, int new_index) {
  img->list[*current_index].hovered = false;
  *current_index = new_index;
  img->list[*current_index].hovered = true;
}


