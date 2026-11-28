// Common definitions and utility functions for ray tracing shaders

#ifndef RAY_TRACING_COMMON_H
#define RAY_TRACING_COMMON_H

// Simple noise function (simplified version)
float snoise(vec3 v) {
    return fract(sin(dot(v, vec3(12.9898, 78.233, 45.164))) * 43758.5453);
}

#endif // RAY_TRACING_COMMON_H