#ifndef RENDER_H
#define RENDER_H

#include <stdint.h>

#include "utils.h"
#include "models.h"
#include "colors.h"

typedef struct {
  Vec3 pos_vertex;
} Camera;

// void render_scene(Model model);
void render_instance(Model model, uint8_t buf[]);
void put_pixel(int x, int y, Color color, uint8_t buf[]);
void draw_line(Pnt2 p0, Pnt2 p1, Color color, uint8_t buf[]);
void draw_framed_triangle(Pnt2 p0, Pnt2 p1, Pnt2 p2, Color color, uint8_t buf[]);

#endif