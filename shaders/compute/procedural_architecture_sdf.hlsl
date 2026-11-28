// Procedural Architecture SDF Generator for Cyberpunk Cityscapes (HLSL)
// Based on Constructive Solid Geometry (CSG) operations and procedural noise

#define PI 3.1415926535897932384626433832795
#define TAU (PI * 2.0)

// Simplex Noise functions for procedural details 
float snoise(float3 v) {
    // Simplified noise - in a real implementation this would be full simplex noise
    return frac(sin(dot(v, float3(12.9898, 78.233, 45.164))) * 43758.5453);
}

// Basic distance functions for common shapes
float sdSphere(float3 p, float r) {
    return length(p) - r;
}

float sdBox(float3 p, float3 b) {
    float3 d = abs(p) - b;
    return min(max(d.x, max(d.y, d.z)), 0.0) + length(max(d, 0.0));
}

float sdCylinder(float3 p, float2 h) {
    float d = length(p.xz) - h.x;
    return max(d, abs(p.y) - h.y);
}

// CSG operations
float csgUnion(float d1, float d2) {
    return min(d1, d2);
}

float csgSubtract(float d1, float d2) {
    return max(-d1, d2);
}

float csgIntersect(float d1, float d2) {
    return max(d1, d2);
}

// Procedural building with windows and details
float sdBuilding(float3 p, float2 size, float height) {
    // Main building shape (box)
    float3 buildSize = float3(size.x, height, size.y);
    float base = sdBox(p, buildSize * 0.5);
    
    // Add some window patterns using noise
    float pattern = snoise(p * 0.2); 
    if (pattern > 0.7) {
        // Create a window
        float3 winPos = p;
        winPos.y -= height/2 - 1.0; // Position at building level
        
        // Window shape with some variation
        float window = sdBox(winPos, float3(0.8, 0.5, 0.1));
        
        base = csgUnion(base, window);
    }
    
    return base;
}

// Road/Street pattern using procedural noise
float sdRoad(float3 p, float2 size) {
    // Main road surface
    float road = sdBox(p, float3(size.x, 0.1, size.y));
    
    // Add road markings with noise
    if (snoise(p * 0.5) > 0.8) {
        // Road marking
        float mark = sdBox(p - float3(0.0, 0.1, 0.0), float3(2.0, 0.01, 0.2));
        road = csgUnion(road, mark);
    }
    
    return road;
}

// SDF for a cyberpunk street lamp with neon glow
float sdStreetLamp(float3 p, float height) {
    // Main pole
    float3 polePos = p - float3(0.0, height/2, 0.0);
    float pole = sdCylinder(polePos, float2(0.1, height));
    
    // Light fixture  
    float fixture = sdBox(p - float3(0.0, height + 0.5, 0.0), float3(0.8, 0.3, 0.8));
    
    return csgUnion(pole, fixture);
}

// SDF for a pipe with procedural texture
float sdPipe(float3 p, float radius) {
    // Main cylinder body
    float main = sdCylinder(p, float2(radius, 1.0));
    
    // Add some surface details using noise
    float detail = snoise(p * 5.0) * 0.05;
    
    return main + detail;
}

// Combined SDF for cityscape 
float sceneSDF(float3 p) {
    // Origin at the center of the world
    float3 origin = float3(0.0, 0.0, 0.0);
    
    float result = 1e30; // Initialize with a large distance
    
    // Add buildings in a grid pattern
    float2 gridSize = float2(5.0, 5.0); 
    float2 buildingSize = float2(4.0, 4.0);
    float height = 8.0 + snoise(p * 0.1) * 4.0;
    
    // Create a grid of buildings
    float3 gridPos = floor((p + origin) / gridSize) * gridSize - origin; 
    float2 gridCoord = (p + origin) / gridSize;
    
    float building = sdBuilding(p, buildingSize, height);
    
    result = csgUnion(result, building); 
    
    // Add roads
    if (abs(gridPos.x) > 0.5 || abs(gridPos.z) > 0.5) {
        // Add road at intersections or between buildings  
        float road = sdRoad(p - float3(0.0, -0.1, 0.0), float2(8.0, 1.5));
        result = csgUnion(result, road);
    }
    
    return result;
}

// Compute shader entry point
[numthreads(8, 8, 8)]
void main(uint3 dispatchThreadID : SV_DispatchThreadID) {
    // Compute the distance to scene surface 
    float3 worldPos = dispatchThreadID.xyz;  
    float dist = sceneSDF(worldPos); 
    
    // Simple procedural color based on position and distance
    float3 color = float3(0.0);
    
    if (dist < 0.1) {
        color = float3(0.8, 0.7, 0.2); // Yellow for building surfaces
    } else if (dist < 0.5) {
        color = float3(0.6, 0.6, 0.8); // Blue-gray for roads 
    }
    
    // Output result - in a real implementation this would write to a buffer
}