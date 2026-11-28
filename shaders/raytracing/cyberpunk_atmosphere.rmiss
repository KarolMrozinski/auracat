#version 460 core

// Ray Miss Shader - Cyberpunk Atmosphere
// Handles rays that don't hit any geometry (sky, atmosphere)

#include "ray_tracing_common.h"

// Sky color computation based on sun position  
vec3 computeSkyColor(vec3 rayDir) {
    vec3 sunDir = normalize(vec3(-1.0, 1.0, -1.0)); 
    float sunAngle = dot(rayDir, sunDir);
    
    // Base sky color (darker at horizon)
    vec3 baseSky = mix(vec3(0.2, 0.3, 0.6), vec3(0.1, 0.1, 0.2), max(sunAngle, 0.0));
    
    // Add some glow from the sun
    if (sunAngle > 0.9) {
        baseSky += vec3(1.0, 0.8, 0.4) * (sunAngle - 0.9) * 5.0;
    }
    
    return baseSky;
}

// Add procedural glow effects to the sky
vec3 addProceduralGlow(vec3 rayDir, vec3 color) {
    // Add some atmospheric glow based on height and direction
    float height = abs(rayDir.y);
    float glowIntensity = smoothstep(0.8, 1.0, height); 
    
    // Simple neon-like glow from sky  
    return color + vec3(0.0, 0.5, 0.7) * glowIntensity;
}

// Ray miss shader entry point
void main() {
    // Get ray direction 
    vec3 rayDir = gl_RayDirection; 
    
    // Compute base sky color
    vec3 skyColor = computeSkyColor(rayDir);
    
    // Add procedural effects  
    vec3 finalColor = addProceduralGlow(rayDir, skyColor); 
    
    // Output to framebuffer for background rendering
    gl_FragColor = vec4(finalColor, 1.0);
}