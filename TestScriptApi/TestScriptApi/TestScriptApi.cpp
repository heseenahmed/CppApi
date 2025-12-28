#include <iostream>
#include <string>
#include "httplib.h"
#include "json.hpp"

using json = nlohmann::json;

// 1) Your business function (do aything you want)
json DoWork(const json& input)
{
    // Example: expect {"a": 5, "b": 7}
    int a = input.value("a", 0);
    int b = input.value("b", 0);

    int sum = a + b;

    // Return any JSON you like
    return json{
        {"operation", "sum"},
        {"a", a},
        {"b", b},
        {"result", sum}
    };
}

int main()
{
    httplib::Server app;

    // Health check
    app.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        json out = { {"ok", true}, {"message", "API is running"} };
        res.set_content(out.dump(2), "application/json");
        });

    // Minimal API endpoint: POST /run
    app.Post("/run", [](const httplib::Request& req, httplib::Response& res) {
        try {
            json input;

            // Parse JSON body
            if (req.body.empty()) {
                input = json::object();
            }
            else {
                input = json::parse(req.body);
            }

            // Call your function
            json data = DoWork(input);

            // Wrap response
            json out = {
                {"ok", true},
                {"data", data}
            };

            res.status = 200;
            res.set_content(out.dump(2), "application/json");
        }
        catch (const std::exception& ex) {
            json err = {
                {"ok", false},
                {"error", ex.what()}
            };
            res.status = 400;
            res.set_content(err.dump(2), "application/json");
        }
        });

    std::cout << "Listening on http://localhost:8080\n";
    app.listen("0.0.0.0", 8080);
    return 0;
}
