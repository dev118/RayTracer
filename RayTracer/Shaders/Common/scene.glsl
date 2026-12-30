
struct Sphere
{
    vec4 centerRadius;
    vec4 colorEmission;
    vec4 material;
};


layout(std430, binding = 1) readonly buffer SphereBuffer
{
    Sphere spheres[];
};

uniform uint sphereCount;


struct BVHNode
{
    vec4 boundsMin;
    vec4 boundsMax;
    ivec4 metadata;
};

layout(std430, binding = 2) readonly buffer BVHBuffer
{
    BVHNode nodes[];
};

uniform uint nodeCount;


struct Camera
{
    vec4 position;
    vec4 forward;
    vec4 right;
    vec4 up;

    float focalLength;
    float viewportHeight;
    vec2 padding;
};

layout(std140, binding = 3) uniform CameraBuffer
{
    Camera camera;
};
