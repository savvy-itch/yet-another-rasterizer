#include "models.h"
#include "utils.h"

// Vec3 vertices[VERTICES_AMOUNT] = {
//   (Vec3){1, 1, 1},
//   (Vec3){-1, 1, 1},
//   (Vec3){-1, -1, 1},
//   (Vec3){1, -1, 1},
//   (Vec3){1, 1, -1},
//   (Vec3){-1, 1, -1},
//   (Vec3){-1, -1, -1},
//   (Vec3){1, -1, -1}
// };
Vec3 vertices[VERTICES_AMOUNT] = {
  (Vec3){0.00010058284, 50.000027, 25.000099},
  (Vec3){14.433857, 50.000027, 9.8720193e-05},
  (Vec3){14.433857, 50.000027, 50.000103},
  (Vec3){28.867613, 2.6077032e-05, 25.000099},
  (Vec3){28.867613, 100.00002, 25.000099},
  (Vec3){43.301369, 50.000027, 9.8720193e-05},
  (Vec3){43.301369, 50.000027, 50.000103},
  (Vec3){57.735126, 50.000027, 25.000099}
};

// Triangle triangles[TRIANGLES_AMOUNT] = {
//   (Triangle){
//     .indices = {0,1,2}
//   },
//   (Triangle){
//     .indices = {0,2,3}
//   },
//   (Triangle){
//     .indices = {4,0,3}
//   },
//   (Triangle){
//     .indices = {4,3,7}
//   },
//   (Triangle){
//     .indices = {5,4,7}
//   },
//   (Triangle){
//     .indices = {5,7,6}
//   },
//   (Triangle){
//     .indices = {1,5,6}
//   },
//   (Triangle){
//     .indices = {1,6,2}
//   },
//   (Triangle){
//     .indices = {1,0,5}
//   },
//   (Triangle){
//     .indices = {5,0,4}
//   },
//   (Triangle){
//     .indices = {2,6,7}
//   },
//   (Triangle){
//     .indices = {2,7,3}
//   }
// };
Triangle triangles[TRIANGLES_AMOUNT] = {
  (Triangle){
    .indices = {4,5,1}
  },
  (Triangle){
    .indices = {4,7,5}
  },
  (Triangle){
    .indices = {4,1,0}
  },
  (Triangle){
    .indices = {4,0,2}
  },
  (Triangle){
    .indices = {4,2,6}
  },
  (Triangle){
    .indices = {4,6,7}
  },
  (Triangle){
    .indices = {1,5,3}
  },
  (Triangle){
    .indices = {5,7,3}
  },
  (Triangle){
    .indices = {0,1,3}
  },
  (Triangle){
    .indices = {2,0,3}
  },
  (Triangle){
    .indices = {6,2,3}
  },
  (Triangle){
    .indices = {7,6,3}
  }
};

Model create_model(Vec3 pos_vertex, 
                   Vec3 *vertices,
                   int v_len,
                   Triangle *triangles, 
                   int t_len
                  )
{
  Model m = {
    .pos_vertex = pos_vertex,
    .vertices = vertices,
    .v_len = v_len,
    .triangles = triangles,
    .t_len = t_len
  };
  return m;
}
