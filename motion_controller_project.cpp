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

using glm::vec3;
using atkmath::Quaternion;

class MotionController : public atkui::Framework{
public:
    MotionController() : atkui::Framework(atkui::Perspective) {}
    
    Skeleton _skeleton;
    Pose lastPose;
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
    
    Skeleton* skeleton = nullptr;

    Motion activeMotion; // variable to copy when the crossfade finishes to prevent overwriting

    // Active playback state
    Motion* currentMotion = nullptr;
    float currentTime = 0.0f;

    // Crossfade state
    Motion reorientedNextMotion; 
    Motion* nextMotion = nullptr;
    float nextTime = 0.0f;
    float fadeDuration = 0.0f;
    float fadeElapsed = 0.0f;
    bool isCrossfading = false;

    // Upper-body splice state
    Motion* upperBodyMotion = nullptr;
    float upperBodyTime = 0.0f;
    float upperBodyAlpha = 0.0f;
    float upperBodyTargetAlpha = 0.0f;
    float upperBodyFadeSpeed = 4.0f;
    int spliceRootJointId = -1; 

    // Procedural layer flags
    bool zombieArmsEnabled = false;

    void setup() {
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

        skeleton = &_skeleton;
        Joint* spline = skeleton->getByName("Beta:Spine1");
        if (spline) spliceRootJointId = spline->getID();

        play(&_idle);
    }

    void scene() {
        update(dt());

        if (_skeleton.getRoot()) {
            vec3 rootPos = _skeleton.getRoot()->getGlobalTranslation();
            vec3 eye = rootPos + vec3(0.0f, 150.0f, 250.0f);
            vec3 target = rootPos + vec3(0.0f, 50.0f, 0.0f);
            lookAt(eye, target);
        }
        SkeletonDrawer drawer;
        drawer.draw(_skeleton, *this);
    }

    void resetRoot() {
        if (!currentMotion) return;

        activeMotion = reorient(*currentMotion, vec3(0, 0, 0), 0.0f);
        currentMotion = &activeMotion;
        currentTime = 0.0f;
        isCrossfading = false;
    }

    void keyUp(int key, int mods) {
        if (key == '2') crossfadeTo(&_idle, 0.5f);
        if (key == 'z' || key == 'Z') zombieArmsEnabled = !zombieArmsEnabled;
        if (key == '0') {
            resetRoot();
            return;
        }
        if (key == 'A') crossfadeTo(&_idle, 0.5f);
        if (key == 'B') crossfadeTo(&_motion, 0.5f);
        if (key == 'C') crossfadeTo(&_motion1, 0.5f);
        if (key == 'D') crossfadeTo(&_motion2, 0.5f);
        if (key == 'E') crossfadeTo(&_motion3, 0.5f);
        if (key == 'F') crossfadeTo(&_motion4, 0.5f);
        if (key == 'G') crossfadeTo(&_motion5, 0.5f);
        if (key == 'H') crossfadeTo(&_motion6, 0.5f);
        if (key == 'I') crossfadeTo(&_motion7, 0.5f);
        if (key == 'J') crossfadeTo(&_motion8, 0.5f);
        if (key == 'K') crossfadeTo(&_motion9, 0.5f);
        if (key == 'L') crossfadeTo(&_motion10, 0.5f);
        if (key == 'M') crossfadeTo(&_motion11, 0.5f);
        if (key == 'N') crossfadeTo(&_motion12, 0.5f);
        if (key == 'O') crossfadeTo(&_motion13, 0.5f);
        if (key == 'P') crossfadeTo(&_motion14, 0.5f);
        if (key == 'Q') crossfadeTo(&_motion15, 0.5f);
        if (key == 'R') crossfadeTo(&_motion16, 0.5f);
        if (key == 'S') crossfadeTo(&_motion17, 0.5f);
        if (key == 'T') crossfadeTo(&_motion18, 0.5f);
        if (key == 'U') crossfadeTo(&_motion19, 0.5f);
        if (key == 'V') crossfadeTo(&_motion20, 0.5f);
        if (key == 'W') crossfadeTo(&_motion21, 0.5f);
        if (key == 'X') crossfadeTo(&_motion22, 0.5f);
        if (key == 'Y') crossfadeTo(&_motion23, 0.5f);
        if (key == 'Z') crossfadeTo(&_motion24, 0.5f);
    }
    
    void play(Motion* targetMotion) {
        if (!targetMotion) return;

        if (currentMotion) {
            Pose endPose = isCrossfading ? lastPose : currentMotion->getValue(currentTime);
            vec3 fwd = endPose.jointRots[0] * vec3(0, 0, 1);
            float heading = atan2(fwd.x, fwd.z);

            activeMotion = reorient(*targetMotion, endPose.rootPos, heading);
        }
        else {
            activeMotion = *targetMotion;
        }

        currentMotion = &activeMotion;
        currentTime = 0.0f;
        isCrossfading = false;
    }

    // Reorient & Crossfade
    void crossfadeTo(Motion* targetMotion, float duration) {
        if (!currentMotion || !targetMotion || duration <= 0.0f) {
            play(targetMotion);
            return;
        }

        // Extract current root position and Y-axis heading (radians)
        Pose currentPose = isCrossfading? lastPose : currentMotion->getValue(currentTime);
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

    void setUpperBodyMotion(Motion* motion, int spineJointId, float fadeDuration = 0.25f) {
        upperBodyMotion = motion;
        spliceRootJointId = spineJointId;
        upperBodyTime = 0.0f;
        upperBodyTargetAlpha = 1.0f;
        upperBodyFadeSpeed = (fadeDuration > 0.0f) ? (1.0f / fadeDuration) : 100.0f;
    }

    void clearUpperBodyMotion(float fadeDuration = 0.25f) {
        upperBodyTargetAlpha = 0.0f;
        upperBodyFadeSpeed = (fadeDuration > 0.0f) ? (1.0f / fadeDuration) : 100.0f;
    }

    // Update per frame
    void update(float dt) {
        if (!currentMotion || !skeleton) return;

        // 1. Sample base pose
        currentTime += dt;
        if (currentTime >= currentMotion->getDuration()) {
            Pose endPose = currentMotion->getValue(currentMotion->getDuration());
            vec3 fwd = endPose.jointRots[0] * vec3(0, 0, 1);
            float heading = atan2(fwd.x, fwd.z);

            activeMotion = reorient(*currentMotion, endPose.rootPos, heading);
            currentMotion = &activeMotion;
            currentTime = fmod(currentTime, currentMotion->getDuration());
        }
        Pose finalPose = currentMotion->getValue(currentTime);
  

        // 2. Per-frame Crossfade using Pose::Lerp
        if (isCrossfading && nextMotion) {
            nextTime = fmod(nextTime + dt, nextMotion->getDuration());
            fadeElapsed += dt;

            float alpha = std::min(fadeElapsed / fadeDuration, 1.0f);
            Pose nextPose = nextMotion->getValue(nextTime);

            finalPose = Pose::Lerp(finalPose, nextPose, alpha);

            if (alpha >= 1.0f) {
                activeMotion = *nextMotion;
                currentMotion = &activeMotion;
                currentTime = nextTime;
                nextMotion = nullptr;
                isCrossfading = false;
            }
        }

        // 3. Per-frame Upper-Body Splice
        if (upperBodyMotion && spliceRootJointId != -1) {
            if (upperBodyAlpha < upperBodyTargetAlpha) {
                upperBodyAlpha = std::min(upperBodyAlpha + upperBodyFadeSpeed * dt, upperBodyTargetAlpha);
            } else if (upperBodyAlpha > upperBodyTargetAlpha) {
                upperBodyAlpha = std::max(upperBodyAlpha - upperBodyFadeSpeed * dt, upperBodyTargetAlpha);
            }

            if (upperBodyAlpha > 0.0f) {
                upperBodyTime = fmod(upperBodyTime + dt, upperBodyMotion->getDuration());
                Pose upperPose = upperBodyMotion->getValue(upperBodyTime);
                finalPose = spliceUpperBodyPose(finalPose, upperPose, spliceRootJointId, upperBodyAlpha);
            } else if (upperBodyTargetAlpha == 0.0f) {
                upperBodyMotion = nullptr;
            }
        }

        // 4. Procedural overrides
        if (zombieArmsEnabled) {
            applyZombieArms(finalPose);
        }

        // 5. Apply to skeleton and run FK once
        lastPose = finalPose;
        applyPoseToSkeleton(finalPose, skeleton);
        skeleton->fk();
    }

private:
    // Recursively slerps a joint and all of its descendants
    void spliceSubtree(Joint* joint, Pose& outPose, const Pose& upperPose, float alpha) {
        int id = joint->getID();
        outPose.jointRots[id] = glm::slerp(outPose.jointRots[id], upperPose.jointRots[id], alpha);
        for (int i = 0; i < joint->getNumChildren(); ++i) {
            spliceSubtree(joint->getChildAt(i), outPose, upperPose, alpha);
        }
    }

    Pose spliceUpperBodyPose(const Pose& lower, const Pose& upper, int rootJointId, float alpha) {
        Pose result = lower;
        Joint* startJoint = skeleton->getByID(rootJointId);
        if (startJoint) {
            spliceSubtree(startJoint, result, upper, alpha);
        }
        return result;
    }

    void applyZombieArms(Pose& pose) {
    }

    void applyPoseToSkeleton(const Pose& pose, Skeleton* skel) {
        skel->getRoot()->setLocalTranslation(pose.rootPos);
        for (int i = 0; i < skel->getNumJoints(); ++i) {
            skel->getByID(i)->setLocalRotation(pose.jointRots[i]);
        }
    }

    Motion reorient(const Motion& motion, const vec3& pos, float heading) {
        Motion result;
        result.setFramerate(motion.getFramerate());

        if (motion.getNumKeys() == 0) return result;

        Pose firstPose = motion.getKey(0);
        vec3 startPos = firstPose.rootPos;

        vec3 startFwd = firstPose.jointRots[0] * vec3(0, 0, 1);
        float startHeading = atan2(startFwd.x, startFwd.z);
        float deltaHeading = heading - startHeading;
        glm::quat rotY = glm::angleAxis(deltaHeading, vec3(0, 1, 0));

        for (int i = 0; i < motion.getNumKeys(); ++i) {
            Pose pose = motion.getKey(i);
            vec3 relPos = pose.rootPos - startPos;
            pose.rootPos = vec3(pos.x, startPos.y, pos.z) + (rotY * relPos);
            pose.jointRots[0] = rotY * pose.jointRots[0];
            result.appendKey(pose);
        }
        return result;
    }
};

int main(int argc, char** argv) {
    MotionController viewer;
    viewer.run();
    return 0;
}