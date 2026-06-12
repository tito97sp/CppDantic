#include <meta>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

#include "cppdantic.h"

const std::string vehicle_configuration_json = R"({
    "make": "SuperCar",
    "model": "X1",
    "engine": {
        "horsepower": 700,
        "temperature": 105.2,
        "turbo_engaged": true
    }
})";

class EngineComponent : public CPPDantic<EngineComponent>
{
  public:
    int   horsepower    = 450;
    float temperature   = 90.5f;
    bool  turbo_engaged = false;

    void start_engine ()
    {
        std::cout << "Engine started\n";
    }

    void stop_engine ()
    {
        std::cout << "Engine stopped\n";
    }
};

class VehicleComponent : public CPPDantic<VehicleComponent>
{
  public:
    std::string     make  = "Generic";
    std::string     model = "Component";
    EngineComponent engine;

    std::string get_full_name () const
    {
        return make + "::" + model;
    }
};

int main ()
{
    std::cout << "\033[34m===================================\033[0m\n";
    std::cout << "\033[34m==== CPPDantic Minimal Example ====\033[0m\n";
    std::cout << "\033[34m===================================\033[0m\n\n";

    // Create base model and inspect its internals
    VehicleComponent vehicle;

    std::cout << "\033[34m--- VehicleComponent Internals ---\033[0m\n";
    vehicle.inspect_internals();

    // Deserialize JSON data into the vehicle object
    vehicle.from_json(vehicle_configuration_json);

    // Serialize the vehicle back to JSON and print it
    std::string vehicle_json;
    vehicle.to_json(vehicle_json);
    std::cout << "\n\033[34m--- Serialized Vehicle JSON ---\033[0m\n" << vehicle_json << "\n\n";

    // Serialize the vehicle to JSON Schema and print it
    std::string vehicle_schema;
    vehicle.to_json_schema(vehicle_schema);
    std::cout << "\033[34m--- Generated Vehicle JSON Schema ---\033[0m\n" << vehicle_schema << "\n\n";

    // Print the state of the vehicle after deserialization
    std::cout << "\033[34m--- Vehicle Object Post-Deserialization ---\033[0m\n";
    std::cout << " - Horsepower: " << vehicle.engine.horsepower << '\n';
    std::cout << " - Temperature: " << vehicle.engine.temperature << '\n';
    std::cout << " - Turbo Engaged: " << std::boolalpha << vehicle.engine.turbo_engaged << '\n';
    std::cout << " - Vehicle Make: " << vehicle.make << '\n';
    std::cout << " - Vehicle Model: " << vehicle.model << '\n';
    std::cout << " - Vehicle Full Name: " << vehicle.get_full_name() << '\n';
}
