#version 450 core

// Procedural PBR Material Generator for Wet Surfaces (Cyberpunk)
// Generates Albedo, Normal, Roughness and Height maps procedurally 

#define PI 3.1415926535897932384626433832795

// Perlin noise for surface details
float perlinNoise(vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);

    // Four corners of the cell
    float a = dot(vec2(0, 0), vec2(f.x, f.y));
    float b = dot(vec2(1, 0), vec2(f.x - 1.0, f.y));
    float c = dot(vec2(0, 1), vec2(f.x, f.y - 1.0));
    float d = dot(vec2(1, 1), vec2(f.x - 1.0, f.y - 1.0));

    // Smooth interpolation
    vec2 u = f * f * (3.0 - 2.0 * f);

    return mix(a, b, u.x) + 
           (c - a) * u.y * (1.0 - u.x) +
           (d - b) * u.x * u.y;
}

// Generate procedural surface textures
vec4 generateAlbedo(vec2 uv, float waterLevel) {
    // Base asphalt color  
    vec3 baseColor = vec3(0.25, 0.25, 0.25);
    
    // Add some texture variation with noise
    float noise1 = perlinNoise(uv * 2.0); 
    float noise2 = perlinNoise(uv * 8.0);
    
    // Mix in some texture details - scratches and dirt
    vec3 detailColor = mix(vec3(0.1), vec3(0.3), noise1 * 0.5 + 0.5);
    baseColor += detailColor * (noise2 * 0.2);
    
    // Wet areas with different color properties 
    float wetness = smoothstep(0.7, 0.9, noise1); 
    if (wetness > 0.3) {
        // Make wet spots more reflective
        baseColor *= vec3(0.85, 0.9, 0.95); // Slightly blue tint for water reflections
    }
    
    return vec4(baseColor, 1.0);
}

// Generate procedural normal map 
vec3 generateNormal(vec2 uv) {
    // Derivative-based normals from noise
    float eps = 0.01;
    float height1 = perlinNoise(uv + vec2(-eps, 0));
    float height2 = perlinNoise(uv + vec2(eps, 0));  
    float height3 = perlinNoise(uv + vec2(0, -eps));
    float height4 = perlinNoise(uv + vec2(0, eps));
    
    // Create normal from height gradients
    vec3 normal = normalize(vec3(height2 - height1, height4 - height3, 1.0));
    
    return (normal * 0.5) + 0.5; // Remap to [0,1] range for texture storage  
}

// Generate roughness map based on surface characteristics 
float generateRoughness(vec2 uv) {
    // Base roughness - asphalt is relatively smooth
    float base = 0.7;
    
    // Add some variation with noise patterns 
    float detail = perlinNoise(uv * 4.0);
    float variation = detail * 0.3;
    
    // Wet areas should be smoother (lower roughness)
    float wetness = smoothstep(0.5, 0.9, perlinNoise(uv * 2.0));
    float wetRoughness = mix(base, 0.1, wetness); // Very smooth when wet
    
    return max(wetRoughness - variation, 0.0);
}

// Generate height map for displacement
float generateHeight(vec2 uv) {
    // Base surface elevation 
    float base = perlinNoise(uv * 0.5) * 0.1;
    
    // Add some details like small bumps and scratches  
    float detail = perlinNoise(uv * 8.0);
    return base + detail * 0.02; // Small displacement
}

// Generate wetness mask for water puddles 
float generateWetMask(vec2 uv) {
    // Create a pattern of puddles using noise
    float noise = perlinNoise(uv * 3.0);  
    return smoothstep(0.7, 0.9, noise);
}

// Main entry point - this would be called in compute shader dispatch
void main() {
    vec2 uv = gl_GlobalInvocationID.xy / 1024.0; // Normalize UV coordinates
    
    // Generate all PBR maps at once  
    vec4 albedo = generateAlbedo(uv, 0.5); 
    vec3 normal = generateNormal(uv);
    float roughness = generateRoughness(uv);
    float height = generateHeight(uv);
    
    // Dynamic wetness effect - water puddles that change over time
    float wetMask = generateWetMask(uv);
    
    // Adjust properties for wet areas 
    if (wetMask > 0.5) {
        albedo.rgb *= vec3(0.8, 0.9, 1.0); // Slightly blue tint in water
        roughness = mix(roughness, 0.0, 0.7); // Very smooth when wet  
    }
    
    // Output results (in a real system these would be written to textures)
}