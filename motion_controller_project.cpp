#include "atk/toolkit.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include "skeleton_drawer.h"
#include "atkmath/quaternion.h"
#include "atkui/framework.h"

using namespace glm;
using namespace atk;
using namespace atkui;

using atkmath::Quaternion;
using glm::vec3;

class MotionController : public atkui::Framework
{
public:
    MotionController() : atkui::Framework(atkui::Perspective) {}

    Skeleton _skeleton;
    Motion _motion;
    Motion _motion1;
    Motion _motion2;
    Motion _motion3;
    Motion _motion4;
    Motion _motion5;
    Motion _motion6;
    Motion _motion7;
    Motion _motion8;
    Motion _motion9;
    Motion _motion10;
    Motion _motion11;
    Motion _motion12;
    Motion _motion13;
    Motion _motion14;
    Motion _motion15;
    Motion _motion16;
    Motion _motion17;
    Motion _motion18;
    Motion _motion19;
    Motion _motion20;   
    Motion _motion21;
    Motion _motion22;
    Motion _motion23;
    Motion _motion24; 
    Motion _idle;

    Skeleton *skeleton = nullptr;

    Motion activeMotion; // variable to copy when the crossfade finishes to prevent overwriting

    // Active playback state
    Motion *currentMotion = nullptr;
    float currentTime = 0.0f;

    // Crossfade state
    Motion reorientedNextMotion;
    Motion *nextMotion = nullptr;
    float nextTime = 0.0f;
    float fadeDuration = 0.0f;
    float fadeElapsed = 0.0f;
    bool isCrossfading = false;

    // Upper-body splice state
    Motion *upperBodyMotion = nullptr;
    float upperBodyTime = 0.0f;
    float upperBodyAlpha = 0.0f;
    float upperBodyTargetAlpha = 0.0f;
    float upperBodyFadeSpeed = 4.0f;
    int spliceRootJointId = -1; // e.g., skeleton->getByName("Beta:Spline1")->getID()

    // Procedural layer flags
    bool zombieArmsEnabled = false;

    void setup()
    {
        BVHReader reader;
        reader.load("../motions/Linh/Linh0.bvh", _skeleton, _idle);
        reader.load("../motions/Linh/Linh1.bvh", _skeleton, _motion);
        reader.load("../motions/Linh/Linh2.bvh", _skeleton, _motion1);
        reader.load("../motions/Linh/Linh3.bvh", _skeleton, _motion2);
        reader.load("../motions/Linh/Linh4.bvh", _skeleton, _motion3);
        reader.load("../motions/Linh/Linh5.bvh", _skeleton, _motion4);
        reader.load("../motions/Linh/Linh6.bvh", _skeleton, _motion5);
        reader.load("../motions/Linh/Linh7.bvh", _skeleton, _motion6);
        reader.load("../motions/Linh/Linh8.bvh", _skeleton, _motion7);
        reader.load("../motions/Linh/Linh9.bvh", _skeleton, _motion8);
        reader.load("../motions/Linh/Linh10.bvh", _skeleton, _motion9);
        reader.load("../motions/Linh/Linh11.bvh", _skeleton, _motion10);
        reader.load("../motions/Linh/Linh12.bvh", _skeleton, _motion11);
        reader.load("../motions/Linh/Linh13.bvh", _skeleton, _motion12);
        reader.load("../motions/Linh/Linh14.bvh", _skeleton, _motion13);
        reader.load("../motions/Linh/Linh15.bvh", _skeleton, _motion14);
        reader.load("../motions/Linh/Linh16.bvh", _skeleton, _motion15);
        reader.load("../motions/Linh/Linh17.bvh", _skeleton, _motion16);
        reader.load("../motions/Linh/Linh18.bvh", _skeleton, _motion17);
        reader.load("../motions/Linh/Linh19.bvh", _skeleton, _motion18);        
        reader.load("../motions/Linh/Linh20.bvh", _skeleton, _motion19);
        reader.load("../motions/Linh/Linh21.bvh", _skeleton, _motion20);
        reader.load("../motions/Linh/Linh22.bvh", _skeleton, _motion21);
        reader.load("../motions/Linh/Linh23.bvh", _skeleton, _motion22);
        reader.load("../motions/Linh/Linh24.bvh", _skeleton, _motion23);
        reader.load("../motions/Linh/Linh25.bvh", _skeleton, _motion24); 

        for (int i = 0; i < _idle.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _idle.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_idle.getKey(i).rootPos);
            _idle.editKey(i, pose);
        }

          for (int i = 0; i < _motion.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion.getKey(i).rootPos);
            _motion.editKey(i, pose);
        }

            skeleton = &_skeleton;
            Joint *spline = skeleton->getByName("Beta:Spine1");
            if (spline)
                spliceRootJointId = spline->getID();

            play(&_idle);
        }

        void scene()
        {
            update(dt());
            SkeletonDrawer drawer;
            drawer.draw(_skeleton, *this);
        }

        void keyUp(int key, int mods)
        {
            if (key == '1')
                crossfadeTo(&_motion, 0.5f);
            if (key == '2')
                crossfadeTo(&_idle, 0.5f);
            if (key == 'z' || key == 'Z')
                zombieArmsEnabled = !zombieArmsEnabled;
        }

        void play(Motion * motion)
        {
            currentMotion = motion;
            currentTime = 0.0f;
            isCrossfading = false;
        }

        // Reorient & Crossfade
        void crossfadeTo(Motion * targetMotion, float duration)
        {
            if (!currentMotion || !targetMotion || duration <= 0.0f)
            {
                play(targetMotion);
                return;
            }

            // Extract current root position and Y-axis heading (radians)
            Pose currentPose = currentMotion->getValue(currentTime);
            vec3 fwd = currentPose.jointRots[0] * vec3(0, 0, 1);
            float heading = atan2(fwd.x, fwd.z);

            // Store the reoriented Motion by value and point nextMotion to it
            reorientedNextMotion = reorient(*targetMotion, currentPose.rootPos, heading);
            nextMotion = &reorientedNextMotion;

            nextTime = 0.0f;
            fadeDuration = duration;
            fadeElapsed = 0.0f;
            isCrossfading = true;
        }

        void setUpperBodyMotion(Motion * motion, int spineJointId, float fadeDuration = 0.25f)
        {
            upperBodyMotion = motion;
            spliceRootJointId = spineJointId;
            upperBodyTime = 0.0f;
            upperBodyTargetAlpha = 1.0f;
            upperBodyFadeSpeed = (fadeDuration > 0.0f) ? (1.0f / fadeDuration) : 100.0f;
        }

        void clearUpperBodyMotion(float fadeDuration = 0.25f)
        {
            upperBodyTargetAlpha = 0.0f;
            upperBodyFadeSpeed = (fadeDuration > 0.0f) ? (1.0f / fadeDuration) : 100.0f;
        }

        // Update per frame
        void update(float dt)
        {
            if (!currentMotion || !skeleton)
                return;

            // 1. Sample base pose
            currentTime = fmod(currentTime + dt, currentMotion->getDuration());
            Pose finalPose = currentMotion->getValue(currentTime);

            if (keyIsDown('A')) currentMotion = &_idle;
            if (keyIsDown('B')) currentMotion = &_motion;
            if (keyIsDown('C')) currentMotion = &_motion1;
            if (keyIsDown('D')) currentMotion = &_motion2;
            if (keyIsDown('E')) currentMotion = &_motion3;
            if (keyIsDown('F')) currentMotion = &_motion4;
            if (keyIsDown('G')) currentMotion = &_motion5;
            if (keyIsDown('H')) currentMotion = &_motion6;
            if (keyIsDown('I')) currentMotion = &_motion7;
            if (keyIsDown('J')) currentMotion = &_motion8;
            if (keyIsDown('K')) currentMotion = &_motion9;
            if (keyIsDown('L')) currentMotion = &_motion10;
            if (keyIsDown('M')) currentMotion = &_motion11;
            if (keyIsDown('N')) currentMotion = &_motion12;
            if (keyIsDown('O')) currentMotion = &_motion13;
            if (keyIsDown('P')) currentMotion = &_motion14;
            if (keyIsDown('Q')) currentMotion = &_motion15;
            if (keyIsDown('R')) currentMotion = &_motion16;
            if (keyIsDown('S')) currentMotion = &_motion17;
            if (keyIsDown('T')) currentMotion = &_motion18;
            if (keyIsDown('U')) currentMotion = &_motion19;
            if (keyIsDown('V')) currentMotion = &_motion20;
            if (keyIsDown('W')) currentMotion = &_motion21;
            if (keyIsDown('X')) currentMotion = &_motion22;
            if (keyIsDown('Y')) currentMotion = &_motion23;
            if (keyIsDown('Z')) currentMotion = &_motion24;              

            // 2. Per-frame Crossfade using Pose::Lerp
            if (isCrossfading && nextMotion)
            {
                nextTime = fmod(nextTime + dt, nextMotion->getDuration());
                fadeElapsed += dt;

                float alpha = std::min(fadeElapsed / fadeDuration, 1.0f);
                Pose nextPose = nextMotion->getValue(nextTime);

                finalPose = Pose::Lerp(finalPose, nextPose, alpha);

                if (alpha >= 1.0f)
                {
                    activeMotion = *nextMotion;
                    currentMotion = &activeMotion;
                    currentTime = nextTime;
                    nextMotion = nullptr;
                    isCrossfading = false;
                }
            }

            // 3. Per-frame Upper-Body Splice
            if (upperBodyMotion && spliceRootJointId != -1)
            {
                if (upperBodyAlpha < upperBodyTargetAlpha)
                {
                    upperBodyAlpha = std::min(upperBodyAlpha + upperBodyFadeSpeed * dt, upperBodyTargetAlpha);
                }
                else if (upperBodyAlpha > upperBodyTargetAlpha)
                {
                    upperBodyAlpha = std::max(upperBodyAlpha - upperBodyFadeSpeed * dt, upperBodyTargetAlpha);
                }

                if (upperBodyAlpha > 0.0f)
                {
                    upperBodyTime = fmod(upperBodyTime + dt, upperBodyMotion->getDuration());
                    Pose upperPose = upperBodyMotion->getValue(upperBodyTime);
                    finalPose = spliceUpperBodyPose(finalPose, upperPose, spliceRootJointId, upperBodyAlpha);
                }
                else if (upperBodyTargetAlpha == 0.0f)
                {
                    upperBodyMotion = nullptr;
                }
            }

            // 4. Procedural overrides
            if (zombieArmsEnabled)
            {
                applyZombieArms(finalPose);
            }

            // 5. Apply to skeleton and run FK once
            applyPoseToSkeleton(finalPose, skeleton);
            skeleton->fk();
        }

    private:
        // Recursively slerps a joint and all of its descendants
        void spliceSubtree(Joint * joint, Pose & outPose, const Pose &upperPose, float alpha)
        {
            int id = joint->getID();
            outPose.jointRots[id] = glm::slerp(outPose.jointRots[id], upperPose.jointRots[id], alpha);
            for (int i = 0; i < joint->getNumChildren(); ++i)
            {
                spliceSubtree(joint->getChildAt(i), outPose, upperPose, alpha);
            }
        }

        Pose spliceUpperBodyPose(const Pose &lower, const Pose &upper, int rootJointId, float alpha)
        {
            Pose result = lower;
            Joint *startJoint = skeleton->getByID(rootJointId);
            if (startJoint)
            {
                spliceSubtree(startJoint, result, upper, alpha);
            }
            return result;
        }

        void applyZombieArms(Pose & pose)
        {
        }

        void applyPoseToSkeleton(const Pose &pose, Skeleton *skel)
        {
            skel->getRoot()->setLocalTranslation(pose.rootPos);
            for (int i = 0; i < skel->getNumJoints(); ++i)
            {
                skel->getByID(i)->setLocalRotation(pose.jointRots[i]);
            }
        }

        Motion reorient(const Motion &motion, const vec3 &pos, float heading)
        {
            Motion result;
            result.setFramerate(motion.getFramerate());

            if (motion.getNumKeys() == 0)
                return result;

            Pose firstPose = motion.getKey(0);
            vec3 startPos = firstPose.rootPos;
            // Keep Y height from the clip; align X and Z to the target position
            vec3 offset(pos.x - startPos.x, 0.0f, pos.z - startPos.z);

            vec3 startFwd = firstPose.jointRots[0] * vec3(0, 0, 1);
            float startHeading = atan2(startFwd.x, startFwd.z);
            float deltaHeading = heading - startHeading;
            glm::quat rotY = glm::angleAxis(deltaHeading, vec3(0, 1, 0));

            for (int i = 0; i < motion.getNumKeys(); ++i)
            {
                Pose pose = motion.getKey(i);
                vec3 relPos = pose.rootPos - startPos;
                pose.rootPos = vec3(pos.x, startPos.y, pos.z) + (rotY * relPos);
                pose.jointRots[0] = rotY * pose.jointRots[0];
                result.appendKey(pose);
            }
            return result;
        }
    };

    int main(int argc, char **argv)
    {
        MotionController viewer;
        viewer.run();
        return 0;
    }
