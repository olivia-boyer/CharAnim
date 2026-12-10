#include "atk/toolkit.h"
#include <iostream>
#include "atkmath/quaternion.h"
#include "blend.h"
#include "reorient.h"
#include "splice.h"
using namespace atk;
using glm::vec3;
using atkmath::Quaternion;

class MotionController {
public:
    Skeleton* skeleton;

    // Active playback state
    Motion* currentMotion = nullptr;
    float currentTime = 0.0f;

    // Crossfade state
    Motion* nextMotion = nullptr;
    float nextTime = 0.0f;
    float fadeDuration = 0.0f;
    float fadeElapsed = 0.0f;
    bool isCrossfading = false;

    // Upper-body splice
    Motion* upperBodyMotion = nullptr;
    float upperBodyTime = 0.0f;
    int spliceRootJointId = -1; // e.g., Spine1

    // Procedural layer flags
    bool zombieArmsEnabled = false;

    // Root tracking
    vec3 rootPos = {0, 0, 0};
    Quaternion rootRot = Quaternion::Identity;

    void play(Motion* motion) {
        currentMotion = motion;
        currentTime = 0.0f;
        isCrossfading = false;
    }

    // Reorient & Crossfade
    void crossfadeTo(Motion* targetMotion, float duration) {
        if (!currentMotion || duration <= 0.0f) {
            play(targetMotion);
            return;
        }

        // Align the incoming motion's starting root to current root
        Pose currentPose = currentMotion->getValue(currentTime);
        AReorient::reorient(targetMotion, currentPose.rootPos, currentPose.jointRots[0]);

        nextMotion = targetMotion;
        nextTime = 0.0f;
        fadeDuration = duration;
        fadeElapsed = 0.0f;
        isCrossfading = true;
    }

    void setUpperBodyMotion(Motion* motion, int spineJointId) {
        upperBodyMotion = motion;
        upperBodyTime = 0.0f;
        spliceRootJointId = spineJointId;
    }

    // Update per frame
    void update(float dt) {
        if (!currentMotion || !skeleton) return;

        // Advance time and sample base pose
        currentTime = fmod(currentTime + dt, currentMotion->getDuration());
        Pose finalPose = currentMotion->getValue(currentTime);

        // Crossfade
        if (isCrossfading && nextMotion) {
            nextTime = fmod(nextTime + dt, nextMotion->getDuration());
            fadeElapsed += dt;

            float alpha = std::min(fadeElapsed / fadeDuration, 1.0f);
            Pose nextPose = nextMotion->getValue(nextTime);

            finalPose = ABlend::blend(finalPose, nextPose, alpha);

            if (alpha >= 1.0f) {
                currentMotion = nextMotion;
                currentTime = nextTime;
                nextMotion = nullptr;
                isCrossfading = false;
            }
        }

        // Upper-Body Splice
        if (upperBodyMotion && spliceRootJointId != -1) {
            upperBodyTime = fmod(upperBodyTime + dt, upperBodyMotion->getDuration());
            Pose upperPose = upperBodyMotion->getValue(upperBodyTime);
            finalPose = ASplice::spliceUpperBody(finalPose, upperPose, skeleton, spliceRootJointId);
        }

        // Apply zombie arms
        if (zombieArmsEnabled) {
            applyZombieArms(finalPose, skeleton);
        }

        applyPoseToSkeleton(finalPose, skeleton);
        skeleton->fk();
    }

private:
    void applyPoseToSkeleton(const Pose& pose, Skeleton* skel) {
        skel->getRoot()->setLocalTranslation(pose.rootPos);
        for (int i = 0; i < skel->getNumJoints(); ++i) {
            skel->getByID(i)->setLocalRotation(pose.jointRots[i]);
        }
    }
};