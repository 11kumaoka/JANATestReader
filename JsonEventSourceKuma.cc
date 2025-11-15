#include <JANA/JEventSource.h>
#include <JANA/JEvent.h>

#include <edm4hep/SimTrackerHitCollection.h>
#include <nlohmann/json.hpp>

#include <fstream>
#include <memory>

using json = nlohmann::json;

class JsonEventSourceKuma : public JEventSource {

public:
    JsonEventSourceKuma(std::string source_name, JApplication* app)
        : JEventSource(source_name, app)
    {
        input.open(source_name);
        if (!input.is_open()) {
            throw std::runtime_error("Cannot open JSON file: " + source_name);
        }
    }

    ~JsonEventSourceKuma() override {
        if (input.is_open()) input.close();
    }

    static std::string GetDescription() { return "JsonEventSourceKuma"; }

    void Open() override {}

    void GetEvent(std::shared_ptr<JEvent> event) override {

        std::string line;
        if (!std::getline(input, line)) {
            throw JEventSource::RETURN_STATUS::kNO_MORE_EVENTS;
        }

        json j = json::parse(line);

        auto simhits = std::make_unique<edm4hep::SimTrackerHitCollection>();

        for (auto& h : j["SimTrackerHits"]) {

            edm4hep::Vector3d pos(h["position"][0], h["position"][1], h["position"][2]);
            edm4hep::Vector3f mom(h["momentum"][0], h["momentum"][1], h["momentum"][2]);

            simhits->create(
                h["cellID"],
                h["eDep"],
                h["time"],
                h["pathLength"],
                h["quality"],
                pos,
                mom
            );
        }

        event->Insert(simhits.release(), "SimTrackerHits");
    }

private:
    std::ifstream input;
};