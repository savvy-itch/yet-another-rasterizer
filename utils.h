#ifndef UTILS_H
#define UTILS_H

#define TRIANGLES_AMOUNT 12
#define VERTICES_AMOUNT 8
#define WIN_WIDTH 600
#define WIN_HEIGHT 600
#define VIEWPORT_SIZE 1
#define PROJECTION_PLANE_Z 1

// typedef struct {
//   float x, y, z;
// } Vertex;

typedef struct {
  float x, y;
} Pnt2;

typedef struct {
  float x, y, z;
} Vec3;

typedef struct {
  float x, y, z, w;
} Vec4;

typedef struct {
  int indices[3];
} Triangle;

void swap_points(Pnt2 *p0, Pnt2 *p1);
float *interpolate(int i0, float d0, int i1, float d1);
Pnt2 viewport_to_canvas(Vec3 vertex);
void translate_vertices(Vec3 vs[], int vs_len);
// Triangle create_triangle(const int *indices);

#endif
