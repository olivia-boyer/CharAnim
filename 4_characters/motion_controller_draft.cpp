#include "atk/toolkit.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include "atkmath/quaternion.h"
#include "reorient.h"

using namespace atk;
using glm::vec3;
using atkmath::Quaternion;

class MotionController {
public:
    Skeleton* skeleton = nullptr;
    AReorient reorienter;

    // Active playback state
    Motion* currentMotion = nullptr;
    float currentTime = 0.0f;

    // Crossfade state
    Motion reorientedNextMotion; // Owns the reoriented copy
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
    int spliceRootJointId = -1; // e.g., skeleton->getByName("Beta:Spine1")->getID()

    // Procedural layer flags
    bool zombieArmsEnabled = false;

    void play(Motion* motion) {
        currentMotion = motion;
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
        Pose currentPose = currentMotion->getValue(currentTime);
        vec3 fwd = currentPose.jointRots[0] * vec3(0, 0, 1);
        float heading = atan2(fwd.x, fwd.z);

        // Store the reoriented Motion by value and point nextMotion to it
        reorientedNextMotion = reorienter.reorient(*targetMotion, currentPose.rootPos, heading);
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
        currentTime = fmod(currentTime + dt, currentMotion->getDuration());
        Pose finalPose = currentMotion->getValue(currentTime);

        // 2. Per-frame Crossfade using Pose::Lerp
        if (isCrossfading && nextMotion) {
            nextTime = fmod(nextTime + dt, nextMotion->getDuration());
            fadeElapsed += dt;

            float alpha = std::min(fadeElapsed / fadeDuration, 1.0f);
            Pose nextPose = nextMotion->getValue(nextTime);

            finalPose = Pose::Lerp(finalPose, nextPose, alpha);

            if (alpha >= 1.0f) {
                currentMotion = nextMotion;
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
        // TODO: paste your zombie-arms joint rotation overrides here
    }

    void applyPoseToSkeleton(const Pose& pose, Skeleton* skel) {
        skel->getRoot()->setLocalTranslation(pose.rootPos);
        for (int i = 0; i < skel->getNumJoints(); ++i) {
            skel->getByID(i)->setLocalRotation(pose.jointRots[i]);
        }
    }
};

int main(int argc, char** argv) {
    MotionController viewer;
    viewer.run();
    return 0;
}
