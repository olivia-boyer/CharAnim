#ifndef SPLICE_H_
#define SPLICE_H_

#include "atk/toolkit.h"
#include "atkui/framework.h"
#include "skeleton_drawer.h"
#include <algorithm>
#include <string>

using namespace atk;
using namespace atkui;
using namespace glm;

class ASplice : public atkui::Framework
{
public:
    ASplice() : atkui::Framework(atkui::Perspective) {}
   virtual ~ASplice() {}

   void setup();
   Motion spliceUpperBody(const Motion& lower, const Motion& upper, float alpha);
   void scene();

   void keyUp(int key, int mods);

   
};