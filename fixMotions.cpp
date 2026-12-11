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

class fixMotions
{


public:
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
};
    int main(int argc, char **argv)
    {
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

        for (int i = 0; i < _motion24.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion24.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion24.getKey(i).rootPos);
            _motion24.editKey(i, pose);
        }

        for (int i = 0; i < _motion23.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion23.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion23.getKey(i).rootPos);
            _motion23.editKey(i, pose);
        }

        for (int i = 0; i < _motion22.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion22.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion22.getKey(i).rootPos);
            _motion22.editKey(i, pose);
        }

        for (int i = 0; i < _motion21.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion21.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion21.getKey(i).rootPos);
            _motion21.editKey(i, pose);
        }

        for (int i = 0; i < _motion20.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion20.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion20.getKey(i).rootPos);
            _motion20.editKey(i, pose);
        }

        for (int i = 0; i < _motion19.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion19.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion19.getKey(i).rootPos);
            _motion19.editKey(i, pose);
        }

        for (int i = 0; i < _motion18.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion18.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion18.getKey(i).rootPos);
            _motion18.editKey(i, pose);
        }

        for (int i = 0; i < _motion17.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion17.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion17.getKey(i).rootPos);
            _motion17.editKey(i, pose);
        }

        for (int i = 0; i < _motion16.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion16.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion16.getKey(i).rootPos);
            _motion16.editKey(i, pose);
        }

        for (int i = 0; i < _motion15.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion15.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion15.getKey(i).rootPos);
            _motion15.editKey(i, pose);
        }

        for (int i = 0; i < _motion14.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion14.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion14.getKey(i).rootPos);
            _motion14.editKey(i, pose);
        }

        for (int i = 0; i < _motion13.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion13.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion13.getKey(i).rootPos);
            _motion13.editKey(i, pose);
        }

        for (int i = 0; i < _motion12.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion12.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion12.getKey(i).rootPos);
            _motion12.editKey(i, pose);
        }

        for (int i = 0; i < _motion11.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion11.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion11.getKey(i).rootPos);
            _motion11.editKey(i, pose);
        }

        for (int i = 0; i < _motion10.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion10.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion10.getKey(i).rootPos);
            _motion10.editKey(i, pose);
        }

        for (int i = 0; i < _motion9.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion9.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion9.getKey(i).rootPos);
            _motion9.editKey(i, pose);
        }

        for (int i = 0; i < _motion8.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion8.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion8.getKey(i).rootPos);
            _motion8.editKey(i, pose);
        }

        for (int i = 0; i < _motion7.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion7.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion7.getKey(i).rootPos);
            _motion7.editKey(i, pose);
        }

        for (int i = 0; i < _motion6.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion6.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion6.getKey(i).rootPos);
            _motion6.editKey(i, pose);
        }

        for (int i = 0; i < _motion5.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion5.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion5.getKey(i).rootPos);
            _motion5.editKey(i, pose);
        }

        for (int i = 0; i < _motion4.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion4.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion4.getKey(i).rootPos);
            _motion4.editKey(i, pose);
        }

        for (int i = 0; i < _motion3.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion3.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion3.getKey(i).rootPos);
            _motion3.editKey(i, pose);
        }

        for (int i = 0; i < _motion2.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion2.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion2.getKey(i).rootPos);
            _motion2.editKey(i, pose);
        }

        for (int i = 0; i < _motion1.getNumKeys(); i++)
        {

            Transform trans;
            trans.setR(quat(-0.7071, 0.7071, 0, 0));
            Pose pose = _motion1.getKey(i);
            pose.jointRots[0] = trans.r() * pose.jointRots[0]; //*= quat(-0.7071,0.7071, 0,0);
            pose.rootPos = trans.transformPoint(_motion1.getKey(i).rootPos);
            _motion1.editKey(i, pose);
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

        BVHWriter writer;
        writer.save("../motions/Linh/Linh0.bvh", _skeleton, _idle);
        writer.save("../motions/Linh/Linh1.bvh", _skeleton, _motion);
        writer.save("../motions/Linh/Linh2.bvh", _skeleton, _motion1);
        writer.save("../motions/Linh/Linh3.bvh", _skeleton, _motion2);
        writer.save("../motions/Linh/Linh4.bvh", _skeleton, _motion3);
        writer.save("../motions/Linh/Linh5.bvh", _skeleton, _motion4);
        writer.save("../motions/Linh/Linh6.bvh", _skeleton, _motion5);
        writer.save("../motions/Linh/Linh7.bvh", _skeleton, _motion6);
        writer.save("../motions/Linh/Linh8.bvh", _skeleton, _motion7);
        writer.save("../motions/Linh/Linh9.bvh", _skeleton, _motion8);
        writer.save("../motions/Linh/Linh10.bvh", _skeleton, _motion9);
        writer.save("../motions/Linh/Linh11.bvh", _skeleton, _motion10);
        writer.save("../motions/Linh/Linh12.bvh", _skeleton, _motion11);
        writer.save("../motions/Linh/Linh13.bvh", _skeleton, _motion12);
        writer.save("../motions/Linh/Linh14.bvh", _skeleton, _motion13);
        writer.save("../motions/Linh/Linh15.bvh", _skeleton, _motion14);
        writer.save("../motions/Linh/Linh16.bvh", _skeleton, _motion15);
        writer.save("../motions/Linh/Linh17.bvh", _skeleton, _motion16);
        writer.save("../motions/Linh/Linh18.bvh", _skeleton, _motion17);
        writer.save("../motions/Linh/Linh19.bvh", _skeleton, _motion18);
        writer.save("../motions/Linh/Linh20.bvh", _skeleton, _motion19);
        writer.save("../motions/Linh/Linh21.bvh", _skeleton, _motion20);
        writer.save("../motions/Linh/Linh22.bvh", _skeleton, _motion21);
        writer.save("../motions/Linh/Linh23.bvh", _skeleton, _motion22);
        writer.save("../motions/Linh/Linh24.bvh", _skeleton, _motion23);
        writer.save("../motions/Linh/Linh25.bvh", _skeleton, _motion24);
    }
