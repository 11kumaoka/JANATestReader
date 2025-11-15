#include <JANA/JEventSourceGeneratorT.h>
#include "JsonEventSourceKuma.cc"
#include "JEventProcessorKuma.cc"

class JsonEventSourceGeneratorKuma :
    public JEventSourceGeneratorT<JsonEventSourceKuma> {

public:
    std::string GetType() const override {
        return "JsonReader";
    }
};

extern "C" {
    void InitPlugin(JApplication* app) {
        InitJANAPlugin(app);
        app->Add(new JsonEventSourceGeneratorKuma());
        app->Add(new JEventProcessorKuma());
    }
}

