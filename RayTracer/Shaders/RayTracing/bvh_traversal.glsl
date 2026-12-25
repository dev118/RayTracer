
bool TraceBVH(
    vec3 rayOrigin,
    vec3 rayDirection,
    out int hitSphereIndex,
    out float closestT
)
{
    hitSphereIndex = -1;
    closestT = 1e30;

    if (nodeCount == 0 || sphereCount == 0)
        return false;

    const int STACK_SIZE = 64;

    int stack[STACK_SIZE];
    int stackPointer = 0;

    stack[stackPointer++] = 0;

    while (stackPointer > 0)
    {
        int nodeIndex = stack[--stackPointer];

        if (nodeIndex < 0 || uint(nodeIndex) >= nodeCount)
            continue;

        BVHNode node = nodes[nodeIndex];

        float tNear;

        bool hitBox = IntersectAABB(
            rayOrigin,
            rayDirection,
            node.boundsMin.xyz,
            node.boundsMax.xyz,
            tNear
        );

        if (!hitBox || tNear > closestT)
            continue;

        if (node.metadata.y > 0)
        {
            int sphereIndex = node.metadata.x;

            if (sphereIndex < 0 || uint(sphereIndex) >= sphereCount)
                continue;

            float t;

            bool hitSphere = IntersectSphere(
                rayOrigin,
                rayDirection,
                spheres[sphereIndex].centerRadius.xyz,
                spheres[sphereIndex].centerRadius.w,
                t
            );

            if (hitSphere && t < closestT)
            {
                closestT = t;
                hitSphereIndex = sphereIndex;
            }
        }
        else
        {
            int leftChild = nodeIndex * 2 + 1;
            int rightChild = nodeIndex * 2 + 2;

            float leftNear = 1e30;
            float rightNear = 1e30;

            bool hitLeft = false;
            bool hitRight = false;

            if (uint(leftChild) < nodeCount)
            {
                hitLeft = IntersectAABB(
                    rayOrigin,
                    rayDirection,
                    nodes[leftChild].boundsMin.xyz,
                    nodes[leftChild].boundsMax.xyz,
                    leftNear
                );
            }

            if (uint(rightChild) < nodeCount)
            {
                hitRight = IntersectAABB(
                    rayOrigin,
                    rayDirection,
                    nodes[rightChild].boundsMin.xyz,
                    nodes[rightChild].boundsMax.xyz,
                    rightNear
                );
            }

            if (hitLeft && hitRight)
            {
                if (leftNear < rightNear)
                {
                    stack[stackPointer++] = rightChild;
                    stack[stackPointer++] = leftChild;
                }
                else
                {
                    stack[stackPointer++] = leftChild;
                    stack[stackPointer++] = rightChild;
                }
            }
            else if (hitLeft)
            {
                stack[stackPointer++] = leftChild;
            }
            else if (hitRight)
            {
                stack[stackPointer++] = rightChild;
            }
        }
    }

    return hitSphereIndex >= 0;
}
