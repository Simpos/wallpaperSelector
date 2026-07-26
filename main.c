#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "image_manager.h"
#include "ui.h"

#include "da_header.h"

#define CONFIG_PARSER_IMPLEMENTATION
#include "configParser.h"


int init_config(Config *cfg,const char* file_path){
  init_default_config(cfg);
  ConfigMapping *cfg_map = NULL;
  da_push(cfg_map,((ConfigMapping){"window-width",  TYPE_INT,    &(cfg->WINDOW_W)}));
  da_push(cfg_map,((ConfigMapping){"window-height", TYPE_INT,    &(cfg->WINDOW_H)}));
  da_push(cfg_map,((ConfigMapping){"window-title",  TYPE_STRING, &(cfg->W_TITLE)}));
  da_push(cfg_map,((ConfigMapping){"background-color",  TYPE_LONG_INT, &(cfg->BG_COLOR)}));
  da_push(cfg_map,((ConfigMapping){"foreground-color",  TYPE_LONG_INT, &(cfg->FG_COLOR)}));
  da_push(cfg_map,((ConfigMapping){"background-hover-color",  TYPE_LONG_INT, &(cfg->BG_HOVER_COLOR)}));
  da_push(cfg_map,((ConfigMapping){"view-count",  TYPE_INT, &(cfg->VIEW_COUNT)}));
  da_push(cfg_map,((ConfigMapping){"ratio-img",  TYPE_FLOAT, &(cfg->RATIO_IMG_WIDTH)}));
  da_push(cfg_map,((ConfigMapping){"font-size",  TYPE_INT, &(cfg->FONT_SIZE)}));
  da_push(cfg_map,((ConfigMapping){"text-x-offset",  TYPE_INT, &(cfg->TEXT_X_OFFSET)}));
  da_push(cfg_map,((ConfigMapping){"folder-path",  TYPE_STRING, &(cfg->IMG_FOLDER)}));
  da_push(cfg_map,((ConfigMapping){NULL, 0, NULL}));

  if(cfg_map == NULL){
    fprintf(stderr, "Memory allocation error during init_config\n");
    calculate_img_size(cfg); 
    return -1;
  }

  if(!read_file(file_path,cfg,cfg_map)){
    fprintf(stderr, "Couldn't load the config file at path %s, using default config\n",file_path);
  }

  calculate_img_size(cfg); 
  da_free(cfg_map);
  return 0;
}

int init_img(int argc, char **argv, Config *cfg, ImageObjList *img_list){
  const char* folder_name;
  if (argc == 1) {
    folder_name = cfg->IMG_FOLDER;
  } else {
    folder_name = argv[1];
  }
  if(!folder_name){
    pprint(cfg,stderr,"Error memory allocation went wrong for the folder\n");
    exit(1);
  }
  img_list->list = (ImageObj*)malloc(sizeof(ImageObj) * cfg->MAX_NUMBER_IMG);
  img_list->capacity = cfg->MAX_NUMBER_IMG;
  fetch_file(folder_name, img_list,cfg->IMG_W,cfg->IMG_H);
  return 0;
}

int init_raylib(Config *cfg){
  SetTraceLogLevel(LOG_NONE);
  SetConfigFlags(FLAG_WINDOW_TRANSPARENT);
  InitWindow(cfg->WINDOW_W, cfg->WINDOW_H, "Wallpaper Selector");
  return 0;
}

int main(int argc, char *argv[]) {
 
  const char *file_path = "/home/sim/code/wallpaperSelector/config";

  Config cfg = {0};
  int current_index = 0;
  ImageObjList img_list = {0};

  init_config(&cfg,file_path);
  init_raylib(&cfg);
  init_img(argc,argv,&cfg,&img_list);
  
  View v = {0};
  v.begin = 0;
  v.end = 0;


  if (img_list.current > cfg.VIEW_COUNT) {
    v.end = cfg.VIEW_COUNT;
  } else {
    v.end = img_list.current;
  }

  
  if (img_list.current == 0) {
      printf("Aucune image trouvée dans le dossier : %s\n", cfg.IMG_FOLDER);
      free(img_list.list);
      CloseWindow();
      return 1;
  }
  
  update_current_element(&img_list, &current_index, 0);


  double next_scroll_time = 0.0;
  const double SCROLL_DELAY = 0.4; // 400ms avant que le défilement continu commence
  const double SCROLL_RATE = 0.08; // 80ms entre chaque saut d'image pendant le maintien

  while (!WindowShouldClose()) {
    BeginDrawing();
      ClearBackground(GetColor(cfg.BG_COLOR));
      draw_img_list(img_list, &v, &cfg);
    EndDrawing();

    bool move_down = false;
    bool move_up = false;

    if (IsKeyPressed(KEY_DOWN)) {
      move_down = true; // Réaction immédiate à la première pression
      next_scroll_time = GetTime() + SCROLL_DELAY; // On lance le chrono pour le maintien
    } 
    else if (IsKeyDown(KEY_DOWN)) {
      if (GetTime() >= next_scroll_time) {
        move_down = true; // La touche est maintenue, le délai est passé
        next_scroll_time = GetTime() + SCROLL_RATE; // On réinitialise pour le prochain "tic"
      }
    }

    if (IsKeyPressed(KEY_UP)) {
      move_up = true;
      next_scroll_time = GetTime() + SCROLL_DELAY;
    } 
    else if (IsKeyDown(KEY_UP)) {
      if (GetTime() >= next_scroll_time) {
        move_up = true;
        next_scroll_time = GetTime() + SCROLL_RATE;
      }
    }

    if (move_down) {
      size_t next_index = current_index + 1;

      if (next_index >= img_list.current) {
        next_index = 0;
        v.begin = 0;
        v.end = (img_list.current > cfg.VIEW_COUNT) ? cfg.VIEW_COUNT : img_list.current;
      } 
      else if (next_index >= v.end) {
        v.begin++;
        v.end++;
      }
      update_current_element(&img_list, &current_index, next_index);
    }

    if (move_up) {
      int prev_index = current_index - 1;

      if (prev_index < 0) {
        prev_index = img_list.current - 1;
        v.end = img_list.current;
        v.begin = (img_list.current > cfg.VIEW_COUNT) ? img_list.current - cfg.VIEW_COUNT : 0;
      } 
      else if (prev_index < (int)v.begin) {
        v.begin--;
        v.end--;
      }
      update_current_element(&img_list, &current_index, prev_index);
    }

    if (IsKeyPressed(KEY_ENTER)) {
      printf("%s\n", img_list.list[current_index].file_path);
      break; 
    }
  }

  CloseWindow();
  unload_img_list(img_list);
  free(img_list.list);
  free(cfg.IMG_FOLDER);

  return 0;
}
