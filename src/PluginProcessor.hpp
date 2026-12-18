#pragma once
#include "DryPitchAnalyzer.hpp"
#include "EffectPreviewService.hpp"
#include "PresetBank.hpp"
#include <array>
#include <atomic>
#include <darkvoice/AudioEngine.hpp>
#include <darkvoice/ParameterSchema.hpp>
#include <darkvoice/QualityMode.hpp>
#include <juce_audio_processors/juce_audio_processors.h>
#include <optional>

class DarkVoiceProcessor final : public juce::AudioProcessor {
  public:
    explicit DarkVoiceProcessor(bool mastering = false);
    const juce::String getName() const override;
    darkvoice::EffectPreviewService &effectPreview() noexcept {
        return preview_;
    }
    void prepareToPlay(double sampleRate, int maximumExpectedSamplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout &) const override;
    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;
    void processBlockBypassed(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;
    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override {
        return true;
    }
    double getTailLengthSeconds() const override {
        if (raw_[41] && raw_[41]->load(std::memory_order_relaxed) > 0)
            return 240.0;
        if (raw_[54] && raw_[54]->load(std::memory_order_relaxed) > 0)
            return 60.0;
        return 40.0;
    }

    bool acceptsMidi() const override {
        return false;
    }
    bool producesMidi() const override {
        return false;
    }
    bool isMidiEffect() const override {
        return false;
    }
    int getNumPrograms() override {
        return 1;
    }
    int getCurrentProgram() override {
        return 0;
    }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override {
        return "Default";
    }
    void changeProgramName(int, const juce::String &) override {}
    void getStateInformation(juce::MemoryBlock &) override;
    void setStateInformation(const void *, int) override;
    bool isMastering() const noexcept {
        return mastering_;
    }
    float inputPeak() const noexcept {
        return inputPeak_.load(std::memory_order_relaxed);
    }
    float outputPeak() const noexcept {
        return outputPeak_.load(std::memory_order_relaxed);
    }
    bool requestQualityMode(darkvoice::QualityMode mode) noexcept;
    darkvoice::QualityMode requestedQualityMode() const noexcept {
        return static_cast<darkvoice::QualityMode>(
            requestedQuality_.load(std::memory_order_relaxed));
    }
    std::optional<darkvoice::QualityMode> activeQualityMode() const noexcept {
        const int mode = activeQuality_.load(std::memory_order_relaxed);
        return mode < 0 ? std::nullopt : std::optional{static_cast<darkvoice::QualityMode>(mode)};
    }
    darkvoice::PresetValues snapshotPresetValues() const;
    darkvoice::EngineParameters previewSound(const darkvoice::PresetValues &) const;
    bool applyPreset(const darkvoice::PresetValues &);
    float dryPitchHz() const noexcept {
        return dryAnalysis_.frequencyHz();
    }
    float dryPitchConfidence() const noexcept {
        return dryAnalysis_.confidence();
    }
    float hostTempoBpm() const noexcept {
        return hostTempoBpm_.load(std::memory_order_relaxed);
    }
    juce::AudioProcessorValueTreeState parameters;

  private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameters();
    void updateHostTempo() noexcept;
    void processAudio(juce::AudioBuffer<float> &, bool forceBypass);
    darkvoice::EngineParameters snapshot() const noexcept;
    darkvoice::AudioEngine engine_;
    darkvoice::EffectPreviewService preview_;
    bool hostRecording_ = false;
    darkvoice::DryPitchAnalyzer dryAnalysis_;
    std::array<std::atomic<float> *, darkvoice::parameterSchema.size()> raw_{};
    std::atomic<int> requestedQuality_{0}, activeQuality_{-1};
    std::atomic<float> hostTempoBpm_{0};
    std::atomic<float> inputPeak_{0}, outputPeak_{0};
    std::size_t maximumFrames_ = 0;
    bool prepared_ = false;
    bool mastering_ = false;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DarkVoiceProcessor)
};
