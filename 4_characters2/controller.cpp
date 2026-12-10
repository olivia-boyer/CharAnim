#include "atkui/framework.h"
#include "atk/toolkit.h"
#include "skeleton_drawer.h"
#include <iostream>
#include <cmath>

using namespace glm;
using namespace std;
using namespace atk;

class WASDSimple : public atkui::Framework
{
public:
  WASDSimple() : atkui::Framework(atkui::Perspective) {}

  virtual void setup()
  {
    BVHReader reader;
    reader.load("../motions/Beta/walking.bvh", _skeleton, _walk);
    _drawer.showAxes = true;
    _heading = 0.0f;
    _pos = vec3(0.0f);
    _speed = 120.0f;
  }

  virtual void scene()
  {
    update();
    _drawer.draw(_skeleton, *this);

    // draw heading
    vec3 p = _skeleton.getRoot()->getGlobalTranslation();
    p[1] = 10; // set height close above the floor

    setColor(vec3(0, 1, 1));
    push();
    translate(p);
    rotate(_heading, vec3(0, 1, 0));
    translate(vec3(0,0,25));
    scale(vec3(10, 10, 50));
    drawCylinder(vec3(0), 1.0f);
    pop();
  }

  virtual void update()
  {
    _walk.update(_skeleton, elapsedTime());

    //Compute forward direction from heading
    vec3 forward(sin(_heading), 0.0f, cos(_heading));

    // Pin root X/Z from the BVH and update with the tracked position
    _pos += forward * _speed * dt();

    Joint* root = _skeleton.getRoot();
    vec3 rootPos = root->getLocalTranslation();
    rootPos.x = _pos.x;
    rootPos.z = _pos.z;
    root->setLocalTranslation(rootPos);

    // Turn the body to match the heading
    quat headingRot = angleAxis(_heading, vec3(0.0f, 1.0f, 0.0f));
    root->setLocalRotation(headingRot * root->getLocalRotation());

    // Recompute global transforms so the head position is updated
    _skeleton.fk();
    // Override the default amera to follow behind the character's head
    Joint* head = _skeleton.getByName("Beta:Head");
    vec3 headPos = (head != nullptr) ? head->getGlobalTranslation() : root->getGlobalTranslation();

    vec3 globalPos = headPos - forward * 250.0f + vec3(0.0f, 50.0f, 0.0f);
    vec3 globalLookPos = headPos + forward * 100.0f;
    lookAt(globalPos, globalLookPos, vec3(0, 1, 0));

    // update heading when key is down
    if (keyIsDown('D')) _heading -= 0.05;
    if (keyIsDown('A')) _heading += 0.05;
  }

protected:
  float _heading;
  vec3 _pos;
  float _speed;
  Motion _walk;
  Skeleton _skeleton;
  atkui::SkeletonDrawer _drawer;
};

int main(int argc, char **argv)
{
  WASDSimple viewer;
  viewer.run();
}
