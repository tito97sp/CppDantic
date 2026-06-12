#include <meta>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;

template <typename Derived> class CPPDantic
{
  public:
    void from_json (const std::string &json_data)
    {
        json j = json::parse(json_data);

        constexpr auto type = ^^Derived;
        constexpr auto ctx  = std::meta::access_context::unchecked();

        constexpr static auto members = std::define_static_array(std::meta::members_of(type, ctx));

        auto * self = static_cast<Derived *>(this);

        template for (constexpr auto member : members)
        {
            if constexpr (std::meta::is_nonstatic_data_member(member)) {
                constexpr auto name = std::meta::identifier_of(member);

                if (j.contains(name)) {
                    using MemberType = [:std::meta::type_of(member):];

                    auto &field = self->[:member:];

                    // If MemberType is a Derived from CPPDantic, we can recursively call from_json on it
                    if constexpr (std::derived_from<MemberType, CPPDantic<MemberType>>) {
                        std::cout << "Recursively deserializing nested object for field: " << name << "\n";
                        std::string nested_json = j[name].dump();
                        field.from_json(nested_json);
                    }
                    else {
                        std::cout << "Deserializing field: " << name << " with value: " << j[name] << "\n";
                        field = j[name].get<MemberType>();
                    }
                }
            }
        }
    }

    void to_json (std::string &json_data) const
    {
        json j;

        constexpr auto type = ^^Derived;
        constexpr auto ctx  = std::meta::access_context::unchecked();

        constexpr static auto members = std::define_static_array(std::meta::members_of(type, ctx));

        const auto * self = static_cast<const Derived *>(this);

        template for (constexpr auto member : members)
        {
            if constexpr (std::meta::is_nonstatic_data_member(member)) {
                constexpr auto name = std::meta::identifier_of(member);
                using MemberType    = [:std::meta::type_of(member):];

                // If MemberType is a Derived from CPPDantic, recursively serialize it
                if constexpr (std::derived_from<MemberType, CPPDantic<MemberType>>) {
                    std::string nested_json;
                    self->[:member:].to_json(nested_json);
                    j[name] = json::parse(nested_json);
                }
                else {
                    j[name] = self->[:member:];
                }
            }
        }

        json_data = j.dump();
    }

    void to_json_schema (std::string &schema_data) const
    {
        json schema;
        schema["type"] = "object";
        json properties;

        constexpr auto type = ^^Derived;
        constexpr auto ctx  = std::meta::access_context::unchecked();

        constexpr static auto members = std::define_static_array(std::meta::members_of(type, ctx));

        const auto * self = static_cast<const Derived *>(this);

        template for (constexpr auto member : members)
        {
            if constexpr (std::meta::is_nonstatic_data_member(member)) {
                constexpr auto name = std::meta::identifier_of(member);
                using MemberType    = [:std::meta::type_of(member):];

                if constexpr (std::derived_from<MemberType, CPPDantic<MemberType>>) {
                    std::string nested_schema;
                    self->[:member:].to_json_schema(nested_schema);
                    properties[name] = json::parse(nested_schema);
                }
                else {
                    properties[name] = {
                        {"type", "string"}
                    }; // Simplified type representation
                }
            }
        }

        schema["properties"] = properties;
        schema_data          = schema.dump();
    }

    void inspect_internals () const
    {
        constexpr auto type = ^^Derived;
        constexpr auto ctx  = std::meta::access_context::unchecked();

        constexpr static auto members = std::define_static_array(std::meta::members_of(type, ctx));

        template for (constexpr auto m : members)
        {
            if constexpr (std::meta::is_nonstatic_data_member(m)) {
                std::cout << "[Field]  " << std::meta::identifier_of(m)
                          << " (Type: " << std::meta::display_string_of(std::meta::type_of(m)) << ")\n";
            }
            else if constexpr (std::meta::is_function(m)) {
                if constexpr (std::meta::has_identifier(m)) {
                    std::cout << "[Method] " << std::meta::identifier_of(m) << "()\n";
                }
            }
        }
    }
};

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
    // Create base model and inspect its internals
    VehicleComponent vehicle;
    vehicle.engine.inspect_internals();

    // Deserialize JSON data into the vehicle object
    vehicle.from_json(R"({
        "horsepower": 700,
        "temperature": 105.2,
        "turbo_engaged": true,
        "vehicle_info": {
            "make": "SuperCar",
            "model": "X1"
        }
    })");

    // Serialize the vehicle back to JSON and print it
    std::string vehicle_json;
    vehicle.to_json(vehicle_json);
    std::cout << "\nSerialized Vehicle JSON:\n" << vehicle_json << "\n\n";

    // Serialize the vehicle to JSON Schema and print it
    std::string vehicle_schema;
    vehicle.to_json_schema(vehicle_schema);
    std::cout << "Generated JSON Schema:\n" << vehicle_schema << "\n\n";

    // Print the state of the vehicle after deserialization
    std::cout << "--- Engine State After JSON Deserialization ---\n";
    std::cout << "Horsepower: " << vehicle.engine.horsepower << '\n';
    std::cout << "Temperature: " << vehicle.engine.temperature << '\n';
    std::cout << "Turbo Engaged: " << std::boolalpha << vehicle.engine.turbo_engaged << '\n';
    std::cout << "Vehicle Make: " << vehicle.make << '\n';
    std::cout << "Vehicle Model: " << vehicle.model << '\n';
    std::cout << "Vehicle Full Name: " << vehicle.get_full_name() << '\n';
}
