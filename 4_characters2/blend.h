#ifndef BLEND_H_
#define BLEND_H_

#include "atk/toolkit.h"
#include "atkui/framework.h"
#include "skeleton_drawer.h"
#include <algorithm>
#include <string>

using namespace atk;
using namespace atkui;
using namespace glm;

class ABlend : public atkui::Framework
{
public:
    ABlend() : atkui::Framework(atkui::Perspective) {}
    virtual ~ABlend();

    void setup();
    Motion blend(const Motion& m1, const Motion& m2, double alpha);
    void scene();
    void drawMotion(const Motion& m, const vec3& offset);
    void keyUp(int key, int mods);

protected:
    Skeleton _skeleton;
    Motion _blend;
    Motion _motion1;
    Motion _motion2;
    double _alpha;
};

#endif