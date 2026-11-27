#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>

namespace AuraCat {

class WeatherController {
public:
    WeatherController(vk::Device device);
    ~WeatherController();

    // Initialize weather system 
    bool initialize();
    
    // Update weather parameters over time
    void updateWeather(float deltaTime);
    
    // Apply weather effects to materials (roughness, albedo, normal maps)
    void applyWeatherEffects(float rainIntensity, float windSpeed);

private:
    vk::Device device;
    
    // Weather state variables
    float currentRainIntensity = 0.0f;
    float currentWindSpeed = 0.0f;
    float currentHumidity = 50.0f;
    
    // Material property modifiers based on weather conditions  
    std::vector<float> roughnessModifiers;   // Modifiers for surface roughness
    std::vector<float> albedoModifiers;      // Modifiers for base color 
    std::vector<float> normalStrengthModifiers;// Strength of normals
    
    // Time-based parameters
    float timeOfDay = 0.0f;
};

} // namespace AuraCat