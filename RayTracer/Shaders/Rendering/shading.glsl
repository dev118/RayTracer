
vec3 ShadeHit(
    int hitSphereIndex,
    vec3 rayOrigin,
    vec3 rayDirection,
    float closestT
)
{
    vec3 hitPoint = rayOrigin + closestT * rayDirection;

    vec3 sphereCenter = spheres[hitSphereIndex].centerRadius.xyz;

    float sphereRadius = spheres[hitSphereIndex].centerRadius.w;

    vec3 normal = normalize(hitPoint - sphereCenter);

    vec3 lightDirection = normalize(vec3(-1.0, 1.0, 2.0));

    float diffuse = max(dot(normal, lightDirection), 0.0);

    vec3 sphereColor =
        spheres[hitSphereIndex].colorEmission.rgb;

    float emission =
        spheres[hitSphereIndex].colorEmission.a;

    return sphereColor * (0.15 + 0.85 * diffuse)
         + sphereColor * emission;
}
