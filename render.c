#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "render.h"
#include "colors.h"

void render_instance(Model model, uint8_t buf[])
{

  translate_vertices(model.vertices, model.v_len);

  Pnt2 projected[model.v_len];
  for (int i = 0, j = 0; i < model.v_len; i++) {
    Pnt2 projected_v = viewport_to_canvas(vertices[i]);
    printf("(%f, %f)\n", projected_v.x, projected_v.y);
    projected[j++] = projected_v;
  }

  for (int i = 0; i < model.t_len; i++) {
    Pnt2 p0 = projected[model.triangles[i].indices[0]];
    Pnt2 p1 = projected[model.triangles[i].indices[1]];
    Pnt2 p2 = projected[model.triangles[i].indices[2]];
    draw_framed_triangle(p0, p1, p2, cyan, buf);
  }
}

void translate_vertices(Vec3 vs[], int vs_len)
{
  for (int i = 0; i < vs_len; i++) {
    vs[i].y -= 100;
    vs[i].z += 200;
  }
}

// void render_triangle(Triangle t, Pnt2 p0, Pnt2 p1, Pnt2 p2, uint8_t buf[])
// {
//   draw_framed_triangle(viewport_to_canvas(p0.x, p0.y),
//                        viewport_to_canvas(p1.x, p1.y),
//                        viewport_to_canvas(p2.x, p2.y),
//                        cyan,
//                        buf);
// }

void draw_framed_triangle(Pnt2 p0, Pnt2 p1, Pnt2 p2, Color color, uint8_t buf[])
{
  draw_line(p0, p1, color, buf);
  draw_line(p1, p2, color, buf);
  draw_line(p2, p0, color, buf);
}

void draw_line(Pnt2 p0, Pnt2 p1, Color color, uint8_t buf[])
{
  if (fabs(p1.x - p0.x) > fabs(p1.y - p0.y)) {
    // line is horizontal-ish
    // make sure x0 < x1
    if (p0.x > p1.x) {
      swap_points(&p0, &p1);
    }

    float *ys = interpolate(p0.x, p0.y, p1.x, p1.y);
    if (!ys) return;
    for (int x = p0.x; x <= p1.x; x++) {
      put_pixel(x, ys[(int) (x - p0.x)], color, buf);
    }
    free(ys);
  } else {
    // line is vertical-ish
    // make sure y0 < y1
    if (p0.y > p1.y) {
      swap_points(&p0, &p1);
    }

    float *xs = interpolate(p0.y, p0.x, p1.y, p1.x);
    if (!xs) return;
    for (int y = p0.y; y <= p1.y; y++) {
      put_pixel(xs[(int) (y - p0.y)], y, color, buf);
    }
    free(xs);
  }
}

void put_pixel(int x, int y, Color color, uint8_t buf[])
{
  x = WIN_WIDTH / 2 + x;
  y = WIN_HEIGHT / 2 - y - 1;

  if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT) {
    return;
  }

  int offset = 4 * (x + WIN_WIDTH * y);
  buf[offset++] = color.r;
  buf[offset++] = color.g;
  buf[offset++] = color.b;
  buf[offset] = 255;
}