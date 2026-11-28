#version 460 core

// Ray Closest Hit Shader - Cyberpunk Atmosphere
// Handles interactions with geometry and computes ray-traced reflections  

#include "ray_tracing_common.h"

// Simple procedural material for surfaces (e.g., buildings)
vec3 getSurfaceColor(vec3 hitPos, vec3 normal) {
    // Base building color based on position
    float noise = snoise(hitPos * 0.1); 
    vec3 baseColor = mix(vec3(0.8, 0.7, 0.2), vec3(0.6, 0.6, 0.8), noise);
    
    // Add some color variation based on normal for lighting
    float lightFactor = clamp(dot(normal, normalize(vec3(-1.0, 1.0, -1.0))), 0.0, 1.0);  
    return baseColor * (lightFactor + 0.3);
}

// Compute ray-traced reflection based on surface properties
vec3 computeReflection(vec3 incidentDir, vec3 normal) {
    // Simple mirror reflection 
    return reflect(incidentDir, normal);
}

// Ray tracing closest hit shader entry point  
void main() { 
    // Get the intersection position and normal from ray tracing pipeline
    vec3 worldPos = gl_ObjectToWorld * vec4(gl_HitTEXT, 1.0); 
    vec3 normal = normalize(gl_WorldRayDirection);
    
    // For simplicity in this example we're using a procedural color  
    vec3 surfaceColor = getSurfaceColor(worldPos, normal);
    
    // Apply basic lighting from emissive sources
    float lightIntensity = snoise(worldPos * 0.2) * 0.5 + 0.5;
    vec3 litColor = surfaceColor * (lightIntensity + 0.2); 
    
    // Add some neon glow to building surfaces that are facing the sun
    vec3 sunDir = normalize(vec3(-1.0, 1.0, -1.0));
    float dotProd = max(dot(normal, sunDir), 0.0);
    
    if (dotProd > 0.8) {
        // Add neon glow to lit surfaces 
        litColor += vec3(0.0, 1.0, 1.0) * (dotProd * 2.0); // Cyan glow
    }
    
    // Output color for ray-traced rendering pipeline
    gl_FragColor = vec4(litColor, 1.0);
}