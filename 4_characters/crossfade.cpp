#include "atk/toolkit.h"
#include "atkui/framework.h"
#include "skeleton_drawer.h"
#include <stdio.h>
#include <string.h>

using namespace atk;
using namespace atkui;
using namespace glm;

class ACrossfadeViewer : public atkui::Framework
{
public:
  ACrossfadeViewer() : atkui::Framework(atkui::Perspective) {}
  virtual ~ACrossfadeViewer() {}

  void loadMotion1(const std::string &filename)
  {
    BVHReader reader;
    reader.load(filename, skeleton_, motion1_);
  }

  void loadMotion2(const std::string &filename)
  {
    BVHReader reader;
    reader.load(filename, skeleton_, motion2_);
  }
  Motion reorient(const Motion& motion, const vec3& pos, float heading)
  {
    Motion result;
    result.setFramerate(motion.getFramerate());

    Pose pose = motion.getKey(0);
    vec3 p0 = pose.rootPos;
    //starting orientation in frame 0
    quat q0 = pose.jointRots[0];

    //the direction in space
    vec3 forward = q0 * vec3(0, 0, 1);

    //Extract the heading
    double initialHeading = atan2(forward.x, forward.z);
    //Compute the delta rotation
    double deltaHeading = heading - initialHeading;
    quat deltaRot = glm::angleAxis((float)deltaHeading, vec3(0, 1, 0));
      
    //Transform every frame in the motion
    for (int i = 0; i < motion.getNumKeys(); i++) {
      Pose pose = motion.getKey(i);

      pose.rootPos = deltaRot * (pose.rootPos - p0) + pos;

      pose.jointRots[0] = deltaRot * pose.jointRots[0];
         
      result.appendKey(pose);
    }
    return result;
  }

  void crossfade(int numBlendFrames)
  {
    assert(motion1_.getNumKeys() > 0);
    assert(motion2_.getNumKeys() > 0);
    assert(numBlendFrames > 0);
    assert(numBlendFrames <= motion1_.getNumKeys());
    assert(numBlendFrames <= motion2_.getNumKeys());

    int start1 = motion1_.getNumKeys() - numBlendFrames;
    int start2 = 0;

    blend_.clear();
    blend_.setFramerate(motion1_.getFramerate());

    //Align motion2 to motion1's pose at start 1
    Pose fPose = motion1_.getKey(start1);
    vec3 fDir = fPose.jointRots[0] * vec3(0, 0, 1);
    float fHeading = atan2(fDir.x, fDir.z);

    Motion alignedMotion2 = reorient(motion2_, fPose.rootPos, fHeading);

    //Append frames from motion 1 before transitioning
    for (int i = 0; i < start1; i++) {
      blend_.appendKey(motion1_.getKey(i));
    }

    //Crossfade between motion 1 and aligned motion2
    for (int i = 0; i < numBlendFrames; i++) {
      float alpha = (float)i / (float)numBlendFrames;
      Pose p1 = motion1_.getKey(start1 + i);
      Pose p2 = alignedMotion2.getKey(start2 + i);
      Pose blended = Pose::Lerp(p1, p2, alpha);
      blend_.appendKey(blended);
    }

    //Append frames from motion 2 after the transition
    for (int i = start2 + numBlendFrames; i < alignedMotion2.getNumKeys(); i++) {
      blend_.appendKey(alignedMotion2.getKey(i));
    }
  }

  void save(const std::string &filename)
  {
    BVHWriter writer;
    writer.save(filename, skeleton_, blend_);
  }

  void scene()
  {
    blend_.update(skeleton_, elapsedTime());
    drawer_.draw(skeleton_, *this);
  }

private:
  Skeleton skeleton_;
  SkeletonDrawer drawer_;
  Motion motion1_;
  Motion motion2_;
  Motion blend_;
};

std::string PruneName(const std::string &name)
{
  int idx1 = name.find_last_of("/");
  int idx2 = name.find_last_of(".");
  return name.substr(idx1 + 1, idx2 - idx1 - 1);
}

int main(int argc, char **argv)
{
  std::string motion1 = "../motions/Beta/walking.bvh";
  std::string motion2 = "../motions/Beta/jump.bvh";
  int numFrames = 10;

  try
  {
    for (int i = 0; i < argc; i++)
    {
      if (strncmp(argv[i], "-m1", 3) == 0)
        motion1 = argv[i + 1];
      else if (strncmp(argv[i], "-m2", 3) == 0)
        motion2 = argv[i + 1];
      else if (strncmp(argv[i], "-nframes", 7) == 0)
        numFrames = std::stoi(argv[i + 1]);
    }
  }
  catch (const std::exception &e)
  {
    std::cout << "usage: crossfade -m1 <path> -m2 <path> -nframes <num frames>\n";
  }

  ACrossfadeViewer viewer;
  viewer.loadMotion1(motion1);
  viewer.loadMotion2(motion2);
  viewer.crossfade(numFrames);

  std::string saveName = "blend-" + PruneName(motion1) + PruneName(motion2);
  saveName += "-" + std::to_string(numFrames) + ".bvh";
  viewer.save(saveName);

  viewer.run();
  return 0;
}