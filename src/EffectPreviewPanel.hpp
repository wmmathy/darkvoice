#pragma once
#include "PluginProcessor.hpp"
#include <juce_gui_basics/juce_gui_basics.h>

class EffectPreviewPanel final : public juce::Component, private juce::Timer {
  public:
    EffectPreviewPanel(DarkVoiceProcessor &, const darkvoice::PresetBank &, const juce::String &);
    ~EffectPreviewPanel() override;
    void resized() override;
    void paint(juce::Graphics &) override;

  private:
    void timerCallback() override;
    void selectionChanged();
    void listenTo(bool first);
    bool comparing() const {
        return mode_.getSelectedId() == 3;
    }
    darkvoice::EffectPreviewService &service_;
    DarkVoiceProcessor &processor_;
    std::vector<darkvoice::Preset> presets_;
    juce::ComboBox mode_, preset_, other_, effect_, voice_, source_;
    juce::TextButton listenA_{"Listen A"}, listenB_{"Listen B"};
    juce::TextButton previous_{"Previous"}, next_{"Next"};
    juce::TextButton play_{"Play"}, stop_{"Stop"}, credits_{"Recording credits"};
    juce::ToggleButton processed_{"Processed (off = Dry)"};
    juce::Slider level_;
    juce::Label title_, help_, status_, levelLabel_{"", "Preview level"};
    juce::TextEditor notices_;
    double progress_ = 0;
    juce::ProgressBar progressBar_{progress_};
};
