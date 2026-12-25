
vec3 GenerateRayDirection(vec2 uv, vec2 resolution)
{
    float aspectRatio = resolution.x / resolution.y;

    vec2 screenPosition = uv * 2.0 - 1.0;

    float viewportWidth = camera.viewportHeight * aspectRatio;

    float pixelX = screenPosition.x * viewportWidth * 0.5;
    float pixelY = screenPosition.y * camera.viewportHeight * 0.5;

    return normalize(
        camera.forward.xyz * camera.focalLength +
        camera.right.xyz * pixelX +
        camera.up.xyz * pixelY
    );
}
