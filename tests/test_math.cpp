#include <iostream>
#include "Vec3.h"
#include "Mat4.h"
#include <assert.h>

void testVec3()
{
	Vec3 zero;
	assert(zero.x == 0.0f);
	assert(zero.y == 0.0f);
	assert(zero.z == 0.0f);
	Vec3 sum = Vec3(1, 2, 3) + Vec3(4, 5, 6);
	assert(sum.x == 5.0f);
	assert(sum.y == 7.0f);
	assert(sum.z == 9.0f);
	Vec3 diff = Vec3(3, 5, 9) - Vec3(1, 2, 3);
	assert(diff.x == 2.0f);
	assert(diff.y == 3.0f);
	assert(diff.z == 6.0f);
	Vec3 right = Vec3(3, 2, 0) * 2;
	assert(right.x == 6.0f);
	assert(right.y == 4.0f);
	assert(right.z == 0.0f);
	Vec3 left = 2 * Vec3(3, 2, 0);
	assert(left.x == 6.0f);
	assert(left.y == 4.0f);
	assert(left.z == 0.0f);
	float length1 = Vec3(2, 3, 6).length();
	float length2 = Vec3(1, 2, 2).length();
	assert(length1 == 7);
	assert(length2 == 3);
	float dot1 = dot(Vec3(1, 2, 2), Vec3(2, -2, 1));
	float dot2 = dot(Vec3(3, 4, 0), Vec3(3, 4, 0));
	assert(dot1 == 0.0f);
	assert(dot2 == 25.0f);
	Vec3 cross1 = cross(Vec3(1, 0, 0), Vec3(0, 1, 0));
	Vec3 a = Vec3(1, 2, 3);
	Vec3 b = Vec3(4, 5, 6);
	Vec3 cross2 = cross(a, b);
	assert(cross1.x == 0.0f);
	assert(cross1.y == 0.0f);
	assert(cross1.z == 1.0f);
	assert(cross2.x == -3.0f);
	assert(cross2.y == 6.0f);
	assert(cross2.z == -3.0f);
	assert(dot(cross2, a) == 0.0f);
	assert(dot(cross2, b) == 0.0f);
	Vec3 cross3 = cross(Vec3(1, 2, 3), Vec3(2, 4, 6));
	assert(cross3.x == 0.0f);
	assert(cross3.y == 0.0f);
	assert(cross3.z == 0.0f);
	float normalize1Len = normalize(Vec3(1, 1, 1)).length();
	Vec3 normalize2 = normalize(Vec3(-6, 8, 0));
	Vec3 normalize3 = normalize(Vec3(0, 0, 0));
	assert(nearlyEqual(normalize1Len, 1.0f));
	assert(nearlyEqual(normalize2.x, -0.6f));
	assert(nearlyEqual(normalize2.y, 0.8f));
	assert(nearlyEqual(normalize2.z, 0.0f));
	assert(normalize3.x == 0.0f);
	assert(normalize3.y == 0.0f);
	assert(normalize3.z == 0.0f);
	Vec3 normalA = normalize(a);
	Vec3 normalB = normalize(b);
	Vec3 crossAB = cross(normalA, normalB);
	assert(nearlyEqual(dot(crossAB, normalA), 0.0f));
	assert(nearlyEqual(dot(crossAB, normalB), 0.0f));

	float yaw = 0.0f;
	float pitch = 0.0f;
	Vec3 lookForward = directionFromAngles(yaw, pitch);
	assert(nearlyEqual(lookForward, Vec3(0.0f, 0.0f, -1.0f)));
	yaw = PI / 2.0f;
	lookForward = directionFromAngles(yaw, pitch);
	assert(nearlyEqual(lookForward, Vec3(1.0f, 0.0f, 0.0f)));
	yaw = 0.0f;
	pitch = PI / 6.0f;
	lookForward = directionFromAngles(yaw, pitch);
	assert(nearlyEqual(lookForward, Vec3(0.0f, 0.5f, -0.866025f)));
}

void testMat4()
{
	Mat4 zeroMat4;
	for (int i = 0; i < 16; i++)
	{
		assert(zeroMat4.m[i] == 0.0f);
	}
	Mat4 identityM4 = Mat4::identity();
	for (int col = 0; col < 4; col++)
	{
		for (int row = 0; row < 4; row++)
		{
			if (col == row)
			{
				assert(identityM4.m[col * 4 + row] == 1.0f);
			}
			else
			{
				assert(identityM4.m[col * 4 + row] == 0.0f);
			}
		}
	}
	Mat4 matMultiA = Mat4::identity();
	matMultiA.m[0] = 2.0f;
	Mat4 matMultiB = Mat4::identity();
	matMultiB.m[0] = 0.0f;
	matMultiB.m[1] = 1.0f;
	matMultiB.m[4] = -1.0f;
	matMultiB.m[5] = 0.0f;
	Mat4 ab = matMultiA * matMultiB;
	Mat4 ba = matMultiB * matMultiA;
	assert(ab.m[0] == 0.0f);
	assert(ab.m[1] == 1.0f);
	assert(ab.m[4] == -2.0f);
	assert(ab.m[5] == 0.0f);
	assert(ba.m[0] == 0.0f);
	assert(ba.m[1] == 2.0f);
	assert(ba.m[4] == -1.0f);
	assert(ba.m[5] == 0.0f);
	Mat4 g;
	for (int i = 0; i < 16; i++)
	{
		g.m[i] = (float)i + 1.0f;
	}
	Mat4 gIdn = g * identityM4;
	for (int i = 0; i < 16; i++)
	{
		assert(gIdn.m[i] == (float)i + 1.0f);
	}
	Mat4 idnG = identityM4 * g;
	for (int i = 0; i < 16; i++)
	{
		assert(idnG.m[i] == (float)i + 1.0f);
	}
	Mat4 g2 = g * g;
	assert(g2.m[0] == 90.0f);
	assert(g2.m[5] == 228.0f);
	Mat4 transMat4 = Mat4::translate(Vec3(1, 2, 3));
	assert(transMat4.m[12] == 1.0f);
	assert(transMat4.m[13] == 2.0f);
	assert(transMat4.m[14] == 3.0f);
	Vec3 transVec3 = transformPoint(transMat4, Vec3(4, 5, 6));
	assert(transVec3.x == 5.0f);
	assert(transVec3.y == 7.0f);
	assert(transVec3.z == 9.0f);
	Vec3 idenTransVec3 = transformPoint(Mat4::identity(), Vec3(4, 5, 6));
	assert(idenTransVec3.x == 4.0f);
	assert(idenTransVec3.y == 5.0f);
	assert(idenTransVec3.z == 6.0f);
	Vec3 scaleVec3 = transformPoint(Mat4::scale(Vec3(2, 3, 4)), Vec3(1, 1, 1));
	assert(scaleVec3.x == 2.0f);
	assert(scaleVec3.y == 3.0f);
	assert(scaleVec3.z == 4.0f);
	Mat4 translateMat4 = Mat4::translate(Vec3(1, 0, 0));
	Mat4 scaleMat4 = Mat4::scale(Vec3(2, 2, 2));
	Vec3 tsVec3 = transformPoint(translateMat4 * scaleMat4, Vec3(1, 1, 1));
	assert(tsVec3.x == 3.0f);
	assert(tsVec3.y == 2.0f);
	assert(tsVec3.z == 2.0f);
	Vec3 stVec3 = transformPoint(scaleMat4 * translateMat4, Vec3(1, 1, 1));
	assert(stVec3.x == 4.0f);
	assert(stVec3.y == 2.0f);
	assert(stVec3.z == 2.0f);
	assert((translateMat4 * scaleMat4).m[12] == 1.0f);
	assert((scaleMat4 * translateMat4).m[12] == 2.0f);
	Vec3 rot90X = transformPoint(Mat4::rotateZ(PI / 2), Vec3(1, 0, 0));
	assert(nearlyEqual(rot90X.x, 0.0f));
	assert(nearlyEqual(rot90X.y, 1.0f));
	assert(nearlyEqual(rot90X.z, 0.0f));
	Vec3 rot90Y = transformPoint(Mat4::rotateZ(PI / 2), Vec3(0, 1, 0));
	assert(nearlyEqual(rot90Y.x, -1.0f));
	assert(nearlyEqual(rot90Y.y, 0.0f));
	assert(nearlyEqual(rot90Y.z, 0.0f));
	Vec3 rot90Z = transformPoint(Mat4::rotateZ(PI / 2), Vec3(0, 0, 1));
	assert(nearlyEqual(rot90Z.x, 0.0f));
	assert(nearlyEqual(rot90Z.y, 0.0f));
	assert(nearlyEqual(rot90Z.z, 1.0f));
	Vec3 rot60X = transformPoint(Mat4::rotateZ(PI / 3), Vec3(1, 0, 0));
	assert(nearlyEqual(rot60X.x, 0.5f));
	assert(nearlyEqual(rot60X.y, 0.8660254f));
	assert(nearlyEqual(rot60X.z, 0.0f));
	Mat4 translateMat = Mat4::translate(Vec3(0.5f, 0.0f, 0.0f));
	Mat4 rotateMat4 = Mat4::rotateZ(PI / 2);
	Mat4 transRot = translateMat * rotateMat4;
	Mat4 rotTrans = rotateMat4 * translateMat;
	Vec3 transRotVec = transformPoint(transRot, Vec3(0.0f, 0.0f, 0.0f));
	assert(nearlyEqual(transRotVec.x, 0.5f));
	assert(nearlyEqual(transRotVec.y, 0.0f));
	assert(nearlyEqual(transRotVec.z, 0.0f));
	Vec3 rotTransVec = transformPoint(rotTrans, Vec3(0.0f, 0.0f, 0.0f));
	assert(nearlyEqual(rotTransVec.x, 0.0f));
	assert(nearlyEqual(rotTransVec.y, 0.5f));
	assert(nearlyEqual(rotTransVec.z, 0.0f));
	Mat4 projectMat4 = Mat4::identity();
	projectMat4.m[11] = -1.0f;
	projectMat4.m[15] = 0.0f;
	Vec3 nearVec = projectPoint(projectMat4, Vec3(2.0f, 4.0f, -2.0f));
	assert(nearVec.x == 1.0f);
	assert(nearVec.y == 2.0f);
	assert(nearVec.z == -1.0f);
	Vec3 farVec = projectPoint(projectMat4, Vec3(2.0f, 4.0f, -4.0f));
	assert(farVec.x == 0.5f);
	assert(farVec.y == 1.0f);
	assert(farVec.z == -1.0f);
	Mat4 transProjMat4 = Mat4::translate(Vec3(1.0f, 2.0f, 3.0f));
	Vec3 procPointVec3 = projectPoint(transProjMat4, Vec3(4.0f, 5.0f, 6.0f));
	Vec3 transPointVec3 = transformPoint(transProjMat4, Vec3(4.0f, 5.0f, 6.0f));
	assert(procPointVec3.x == transPointVec3.x);
	assert(procPointVec3.y == transPointVec3.y);
	assert(procPointVec3.z == transPointVec3.z);
	Mat4 perMat4 = Mat4::perspective(PI / 2.0f, 1.0f, 1.0f, 3.0f);
	assert(nearlyEqual(projectPoint(perMat4,Vec3(0.0f, 0.0f, -1.0f)), Vec3(0.0f, 0.0f, -1.0f)));
	assert(nearlyEqual(projectPoint(perMat4, Vec3(0.0f, 0.0f, -3.0f)), Vec3(0.0f, 0.0f, 1.0f)));
	assert(nearlyEqual(projectPoint(perMat4, Vec3(1.0f, 1.0f, -2.0f)), Vec3(0.5f, 0.5f, 0.5f)));
	Mat4 perMat4_2 = Mat4::perspective(PI / 2.0f, 2.0f, 1.0f, 3.0f);
	assert(nearlyEqual(projectPoint(perMat4_2, Vec3(2.0f, 1.0f, -1.0f)), Vec3(1.0f, 1.0f, -1.0f)));
	Mat4 rotateYMat4 = Mat4::rotateY(PI / 2);
	Vec3 transRotVec_X = projectPoint(rotateYMat4, Vec3(1.0f, 0.0f, 0.0f));
	Vec3 transRotVec_Y = projectPoint(rotateYMat4, Vec3(0.0f, 0.0f, 1.0f));
	Vec3 transRotVec_Z = projectPoint(rotateYMat4, Vec3(0.0f, 1.0f, 0.0f));
	assert(nearlyEqual(transRotVec_X, Vec3(0.0f, 0.0f, -1.0f)));
	assert(nearlyEqual(transRotVec_Y, Vec3(1.0f, 0.0f, 0.0f)));
	assert(nearlyEqual(transRotVec_Z, Vec3(0.0f, 1.0f, 0.0f)));
	Mat4 rotateXMat4 = Mat4::rotateX(PI / 2);
	transRotVec_Y = projectPoint(rotateXMat4, Vec3(0.0f, 1.0f, 0.0f));
	transRotVec_Z = projectPoint(rotateXMat4, Vec3(0.0f, 0.0f, 1.0f));
	assert(nearlyEqual(transRotVec_Y, Vec3(0.0f, 0.0f, 1.0f)));
	assert(nearlyEqual(transRotVec_Z, Vec3(0.0f, -1.0f, 0.0f)));
	Mat4 transposeMat4 = Mat4::rotateY(0.7f);
	transposeMat4 = transposeMat4 * transpose(transposeMat4);
	for (int i = 0; i < 16; i++)
	{
		assert(nearlyEqual(transposeMat4.m[i], identityM4.m[i]));
	}
	Mat4 lookTestA = lookAt(Vec3(0.0f, 0.0f, 5.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	Vec3 lookVecA = transformPoint(lookTestA, Vec3(0.0f, 0.0f, 0.0f));
	assert(nearlyEqual(lookVecA, Vec3(0.0f, 0.0f, -5.0f)));
	Mat4 lookTestB = lookAt(Vec3(5.0f, 0.0f, 0.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	Vec3 lookVecB = transformPoint(lookTestB, Vec3(0.0f, 0.0f, -1.0f));
	assert(nearlyEqual(lookVecB, Vec3(1.0f, 0.0f, -5.0f)));



}

int main()
{
	testVec3();
	testMat4();
	std::cout << "all tests passed" << std::endl;

	return 0;
}