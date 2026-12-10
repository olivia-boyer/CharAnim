#ifndef REORIENT_H_
#define REORIENT_H_

#include "atk/toolkit.h"
#include "atkui/framework.h"
#include "skeleton_drawer.h"
#include <algorithm>
#include <cmath>
#include <string>

using namespace glm;
using namespace atk;
using namespace atkui;

class AReorient : public atkui::Framework
{
public:
   AReorient() : atkui::Framework(atkui::Perspective) {}
   virtual ~AReorient() {}

   void setup();
   Motion reorient(const Motion& motion, const vec3& pos, float heading);
   void update();
   void scene();
   void keyUp(int key, int mods);

   Skeleton _skeleton;
   Motion _motion;
   Motion _reoriented;
   vec3 _offset;
   float _heading;
   float _time;
};

#endif