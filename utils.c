#include <stdlib.h>
#include <stdio.h>

#include "utils.h"

void swap_points(Pnt2 *p0, Pnt2 *p1) {
  Pnt2 tmp = { x: p0->x, y: p0->y };
  p0->x = p1->x;
  p0->y = p1->y;
  p1->x = tmp.x;
  p1->y = tmp.y;
}

float *interpolate(int i0, float d0, int i1, float d1) {
  float *values;
  if (i0 == i1) {
    values = malloc(sizeof(float));
    if (!values) {
      printf("Failed to allocate memory\n");
      return NULL;
    }
    values[0] = d0;
    return values;
  }
  
  values = malloc(sizeof(float) * (i1 - i0 + 1));
  if (!values) {
    printf("Failed to allocate memory\n");
    return NULL;
  }

  float a = (d1 - d0) / (i1 - i0);
  float d = d0;
  for (int i = i0, j = 0; i <= i1; i++, j++) {
    values[j] = d;
    d += a;
  }
  return values;
}

Pnt2 viewport_to_canvas(Vec3 vertex)
{
  return (Pnt2) { 
    (vertex.x * PROJECTION_PLANE_Z / vertex.z) * WIN_WIDTH / VIEWPORT_SIZE, 
    (vertex.y * PROJECTION_PLANE_Z / vertex.z) * WIN_HEIGHT / VIEWPORT_SIZE };
}

// Triangle create_triangle(const int *indices)
// {
//   Triangle t = {
//     .indices = indices
//   };
//   return t;
// }
