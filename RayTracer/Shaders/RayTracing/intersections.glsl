
bool IntersectAABB(
    vec3 rayOrigin,
    vec3 rayDirection,
    vec3 boxMin,
    vec3 boxMax,
    out float tNear
)
{
    float tEnter = -1e30;
    float tExit = 1e30;

    for (int axis = 0; axis < 3; axis++)
    {
        float origin = rayOrigin[axis];
        float direction = rayDirection[axis];

        if (abs(direction) < 1e-8)
        {
            if (origin < boxMin[axis] || origin > boxMax[axis])
                return false;

            continue;
        }

        float t0 = (boxMin[axis] - origin) / direction;
        float t1 = (boxMax[axis] - origin) / direction;

        if (t0 > t1)
        {
            float temp = t0;
            t0 = t1;
            t1 = temp;
        }

        tEnter = max(tEnter, t0);
        tExit = min(tExit, t1);

        if (tEnter > tExit)
            return false;
    }

    tNear = tEnter;

    return tExit >= 0.0;
}


bool IntersectSphere(
    vec3 rayOrigin,
    vec3 rayDirection,
    vec3 center,
    float radius,
    out float t
)
{
    vec3 oc = rayOrigin - center;

    float a = dot(rayDirection, rayDirection);
    float b = 2.0 * dot(oc, rayDirection);
    float c = dot(oc, oc) - radius * radius;

    float discriminant = b * b - 4.0 * a * c;

    if (discriminant < 0.0)
        return false;

    float sqrtDiscriminant = sqrt(discriminant);

    float t0 = (-b - sqrtDiscriminant) / (2.0 * a);
    float t1 = (-b + sqrtDiscriminant) / (2.0 * a);

    if (t0 > 0.0)
        t = t0;
    else if (t1 > 0.0)
        t = t1;
    else
        return false;

    return true;
}
