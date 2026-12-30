const float PI = 3.14159265359;








const float RAY_EPSILON = 0.001;

uint Hash(uint x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;

    return x;
}

float RandomFloat(inout uint state)
{
    state = Hash(state);

    return float(state) / 4294967296.0;
}

vec3 RandomInUnitSphere(inout uint state)
{
    vec3 p;

    do
    {
        p = vec3(
            RandomFloat(state) * 2.0 - 1.0,
            RandomFloat(state) * 2.0 - 1.0,
            RandomFloat(state) * 2.0 - 1.0
        );
    }
    while (dot(p, p) >= 1.0);

    return p;
}

vec3 RandomReflectionDirection(
    vec3 reflectionDirection,
    float roughness,
    inout uint state
)
{
    // Build a coordinate system around the reflection direction.
    vec3 axis = abs(reflectionDirection.y) < 0.999
        ? vec3(0.0, 1.0, 0.0)
        : vec3(1.0, 0.0, 0.0);

    vec3 tangent = normalize(cross(axis, reflectionDirection));
    vec3 bitangent = cross(reflectionDirection, tangent);

    // Random position inside a cone.
    float angle = 2.0 * PI * RandomFloat(state);

    float maxAngle = roughness * PI * 0.5;
    float cosTheta = mix(1.0, cos(maxAngle), RandomFloat(state));

    float sinTheta = sqrt(max(0.0, 1.0 - cosTheta * cosTheta));

    vec3 randomDirection =
        tangent * (cos(angle) * sinTheta) +
        bitangent * (sin(angle) * sinTheta) +
        reflectionDirection * cosTheta;

    return normalize(randomDirection);
}

vec3 ShadeHit(
    int hitSphereIndex,
    inout vec3 rayOrigin,
    inout vec3 rayDirection,
    inout vec3 throughput,
    float closestT,
    inout uint rngState,
    out bool stop
)
{
    stop = false;

    vec3 hitPoint = rayOrigin + closestT * rayDirection;

    vec3 sphereCenter = spheres[hitSphereIndex].centerRadius.xyz;

    vec3 normal = normalize(hitPoint - sphereCenter);

    vec3 sphereColor =
        spheres[hitSphereIndex].colorEmission.rgb;

    float emission =
        spheres[hitSphereIndex].colorEmission.a;

    // Emissive sphere: contribute light and terminate.
    if (emission > 1.0)
    {
        stop = true;
        return throughput * sphereColor * emission;
    }

    // Apply the surface colour to the remaining throughput.
    throughput *= sphereColor;

    // Calculate perfect mirror reflection.
    // Calculate perfect mirror reflection.
vec3 reflectionDirection = normalize(
    reflect(rayDirection, normal)
);

float roughness = clamp(
    spheres[hitSphereIndex].material.x,
    0.0,
    1.0
);

//float roughness = 1.0;

rayDirection = RandomReflectionDirection(
    reflectionDirection,
    roughness,
    rngState
);

rayOrigin = hitPoint + normal * RAY_EPSILON;

    return vec3(0.0);
}