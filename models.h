#ifndef MODELS_H
#define MODELS_H

#include "utils.h"

extern Vec3 vertices[VERTICES_AMOUNT];
extern Triangle triangles[TRIANGLES_AMOUNT];

typedef struct {
  Vec3 pos_vertex;
  Vec3 *vertices;
  int v_len;
  Triangle *triangles;
  int t_len;
} Model;

Model create_model(Vec3 pos_vertex, 
                   Vec3 *vertices,
                   int v_len,
                   Triangle *triangles, 
                   int t_len
                  );

#endif
