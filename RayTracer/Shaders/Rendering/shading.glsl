const float PI = 3.14159265359;
const float RAY_EPSILON = 0.001;

// Directional light
const vec3 DIRECTIONAL_LIGHT_DIRECTION =
    normalize(vec3(-0.5, -1.0, -0.3));

const vec3 DIRECTIONAL_LIGHT_COLOR =
    vec3(1.0, 0.95, 0.85);

const float DIRECTIONAL_LIGHT_INTENSITY = 50;

// Environment light
vec3 EnvironmentColor(vec3 rayDirection)
{
    vec3 unitDirection = normalize(rayDirection);

    float a = 0.5 * (unitDirection.y + 1.0);

    vec3 white = vec3(1.0, 1.0, 1.0);
    vec3 skyBlue = vec3(0.5, 0.7, 1.0);

    return mix(white, skyBlue, a);
}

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

vec3 RandomDiffuseDirection(vec3 normal, inout uint state)
{
    float r1 = 2.0 * PI * RandomFloat(state);
    float r2 = RandomFloat(state);

    float sinTheta = sqrt(r2);
    float cosTheta = sqrt(1.0 - r2);

    vec3 axis = abs(normal.y) < 0.999
        ? vec3(0.0, 1.0, 0.0)
        : vec3(1.0, 0.0, 0.0);

    vec3 tangent = normalize(cross(axis, normal));
    vec3 bitangent = cross(normal, tangent);

    return normalize(
        tangent * cos(r1) * sinTheta +
        bitangent * sin(r1) * sinTheta +
        normal * cosTheta
    );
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

    vec3 sphereCenter =
        spheres[hitSphereIndex].centerRadius.xyz;

    vec3 normal = normalize(hitPoint - sphereCenter);

    vec3 sphereColor =
        spheres[hitSphereIndex].colorEmission.rgb;

    float emission =
        spheres[hitSphereIndex].colorEmission.a;

    float roughness = clamp(
        spheres[hitSphereIndex].material.x,
        0.0,
        1.0
    );

    float metallic = clamp(
        spheres[hitSphereIndex].material.y,
        0.0,
        1.0
    );

    // Emissive sphere.
    if (emission > 1.0)
    {
        stop = true;
        return throughput * sphereColor * emission;
    }

    // Choose between diffuse and specular reflection.
    float specularProbability = mix(0.04, 1.0, metallic);

    if (RandomFloat(rngState) < specularProbability)
    {
        // Specular reflection.
        vec3 reflectionDirection = normalize(
            reflect(rayDirection, normal)
        );

        rayDirection = RandomReflectionDirection(
            reflectionDirection,
            roughness,
            rngState
        );

        // Metals tint their reflected light with their base colour.
        throughput *= mix(vec3(1.0), sphereColor, metallic);
    }
    else
    {
        // Diffuse reflection.
        rayDirection = RandomDiffuseDirection(normal, rngState);

        throughput *= sphereColor;
    }

    rayOrigin = hitPoint + normal * RAY_EPSILON;

    return vec3(0.0);
}