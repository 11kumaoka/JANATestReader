#include <JANA/JEventProcessor.h>
#include <JANA/JEvent.h>

#include <edm4hep/SimTrackerHitCollection.h>
#include <podio/Frame.h>
#include <podio/ROOTWriter.h>

#include <memory>

class JEventProcessorKuma : public JEventProcessor {

public:
    void Init() override {
        writer = std::make_unique<podio::ROOTWriter>("output.root");
    }

    void Process(const std::shared_ptr<const JEvent>& event) override {

        auto* simhits = event->GetSingle<edm4hep::SimTrackerHitCollection>("SimTrackerHits");
        if (simhits == nullptr) {
            std::cerr << "[Kuma] No SimTrackerHits found in event!\n";
            return;
        }

        auto out_hits = std::make_unique<edm4hep::SimTrackerHitCollection>();

        for (const auto& h : *simhits) {
            auto cellID     = h.getCellID();
            auto eDep       = h.getEDep();
            auto time       = h.getTime();
            auto pathLength = h.getPathLength();
            auto quality    = h.getQuality();
            auto pos        = h.getPosition();
            auto mom        = h.getMomentum();

            out_hits->create(
                cellID,
                eDep,
                time,
                pathLength,
                quality,
                pos,
                mom
            );
        }

        podio::Frame frame;
        frame.put(std::move(out_hits), "SimTrackerHits");

        writer->writeFrame(frame, "events");
    }

    void Finish() override {
        writer->finish();
    }

private:
    std::unique_ptr<podio::ROOTWriter> writer;
};